#include	"includes.h"

//////////////////////////////////////////////////////////////////////
// EE_Check.cpp
// This code performs the following in the order it is displayed:
//		- Read EEPROM and save results in array to re-program later
//		- EEPROM Check
//			- Break In
//			- Write all zeros
//			- Checker board
//				-Marigning (to be written)
//			- Inverse Checker board
//		- Set all register data bits to 0 while letting SECDED bits self-generate
//			- blockmode does NOT generate SECDED correctly
//		- EEPROM Burn - Burns data and trim data
//
// NOTES:
//		- The EEPROM has two sections, EEPROM0 & EEPROM1
//			- EEPROM0 (0x3000) contains 8 registers which are mainly used for device meta data and trim 
//			- EEPROM1 (0x1300) contains 32 registers which are used for device configuration by the customer
//		- Each register has 32 data bits + 7 SECDED bits (6 ECC + 1 parity), 
//			- This requires specific test modes to read/write the SECDED bits. 
//				- ee#_dft_en and ee#_mr_secded_bpas allows access to SECDED bits
//				- Requires two reads of same address
//					- First read: SECDED bits [6:0]
//					- Second read: DATA bits [32:0]


#define NUM_EEPROM_ERASE_CYCLES	6

// Test Function: EE_Check
ETS_PRGFLOW_FUNC EE_Check( int DSIndex, LPCTSTR TestLabel )
{
	CPP_TT_LOGGING(1, 1, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

	test_block = EE_CHECK; 
	
	SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] ); 
    

	RESULTS_STR HVPULSE_DAC_OUT[NUM_SITES];

	int	ee_burn_wait_block = 10000,	//usec		
		ee_burn_wait = 10000,	//usec			 
		site, i, reg_idx,
		EE0_Start_Addr = 0x3000,
		EE1_Start_Addr = 0x1300,
		EE0 = 0,
		EE1 = 1,
		CAS_Mismatch_Error[NUM_SITES] = {0,0,0,0},
		ECC_Reg_Error[NUM_SITES] = {0,0,0,0};
		//getContentFunctionsSize = sizeof(getContentFunctions) / sizeof(getContentFunctions[0]);

	unsigned long	ms_write_data[NUM_SITES],
					content; 
	unsigned int	result;

	int	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_50KHZ)); 
	dpinperiod( dss_divider );	//RLEV: All bits do not get read back from EEPROM when running > 100kHz. 	
	
	//Is this needed during non-trim pass?
	tmMap.init();		//no powerdown from previous test block, contents of tmMap are still correct
	//userMap.reset();	//This loads the userMap registers from the requested CAS

	cbitclose(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_17_Connect_25K_Resistor_to_1ROSC,
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN,
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	//Connect 22uF cap to VBB
				CBIT_49_Connect_VREF_and_VREG_to_GND );
	//gprclosem(	GPM6_Connect_VREG_AND_VREF_K); 
	gprclosek(	GPK7_Connect_SPU_to_VBB1);
	lwait(2 MSEC); 

	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	sp100set(VBB1_SPU_GP, SP_FV, 12, SP_30V, SP_1A ); //typically power up VBB on the part to 12V 
	lwait(20 MSEC);

	serial.write(0x84, 0xFEED); //Enter testmode
	serial.write(0x84, 0xDACE); 
	serial.run();
	lwait(1 MSEC);

	if(temperature == ROOM || temperature == HOT)
	{
		lwait(5 MSEC);
		serial.write(0x84, 0xFEED); //Enter testmode
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(1 MSEC);
	}

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);		

	tmMap.system_ctrl.b.cpu_en = 0;      // disable CPU
	serial.write(tmMap.system_ctrl);
	serial.run(); 
	
	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);		

	//DSIndex = 771; //resets the DSIndex back to beginning of EE_Check
	//SetTestNumber( TestNmbr[DSIndex] );
	//SetSubTestNumber( SubTestNmbr[DSIndex] ); 

	lwait(30 MSEC);

// For a trim pass, write the trim_bits back to the shadow registers since they were lost during power-cycle after trim_sim.cpp 
//if( TrimLockOut == false ) 
if( GetUserSwitch( Force_Trim ))
{
	serial.write(ms_trim_cfg0);
	serial.write(ms_trim_cfg1);
	serial.run();
	if(0) //read back trim values
	{
		serial.read(tmMap.trim_cfg0);
		serial.run();
		serial.dequeue(temp_read_result);

		serial.read(tmMap.trim_cfg1);
		serial.run();
		serial.dequeue(temp_read_result);
	}	
}



//	
//	         _              __ __ __  __  __      
//	 _ _  _ (_. _     _ _  |_ |_ |__)|__)/  \|\/| 
//	(_(_)| )| |(_)|_|| (-  |__|__|   | \ \__/|  | 
//	           _/                                 
//	    
	tmMap.system_ctrl.b.cpu_en = 0;      // disable CPU
	serial.write(tmMap.system_ctrl);
	serial.run(); 
	lwait(500);

	//Set up EE config register with correct programming settings
	//Both EEPROMS can be enabled for reading, but due to single charge pump only one can be enabled while writing. 
	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;					//enable EEPROM 0 by disabling EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;					//enable EEPROM 1 by disabling EE1 standby
	tmMap.dig_cfg.b.ee_cp_dac_max_cnt_subtrhnd = 0;		//Set Max EE charge pump voltage (is derived from VBB)
	tmMap.dig_cfg.b.ee_cp_hv_fall_step_dur = 52;		//Set fall time to 52 clock cycles
	tmMap.dig_cfg.b.ee_cp_hv_rise_step_dur = 257;		//Set rise time to 257 clock cycles
	tmMap.dig_cfg.b.ee_bit_distrb_bpas = 1;				//disable bit disturbance check
	tmMap.dig_cfg.b.ee_skip_sfsm_rom_bist = 0;			//ROM FIX 1
	tmMap.dig_cfg.b.ee_tie_rom_ce_high = 0;				//ROM FIX 2	
	
	tmMap.clkm_ctrl.b.app_clk_sel = 1;					//choose PLL clock, not RCO, as the EEPROM timing is based off the higher PLL clk.
	
	//Set according to the EEPROM spec
	tmMap.ee_timing.b.ee_activation_dur = 3;			//Was 1, changed to 3 (255 clk cycles) for EEPROM debug
	tmMap.ee_timing.b.ee_cp_hv_high_dur = 0;			//This needs to stay at 0, otherwise HV pulse will be too long for the EEPROM cells
	tmMap.ee_timing.b.ee_deactivation_dur = 1;		
	tmMap.ee_timing.b.ee_disch_dur =  3;				//Changed to 3 to add more time between erase and program CP pulses
	tmMap.ee_timing.b.ee_read_op_dur_code = 3;			//Was 1, changed to 3 (1us) for EEPROM debug

	serial.write(tmMap.ee_timing);
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.write(tmMap.clkm_ctrl);    
	serial.write(tmMap.dig_cfg);	//These settings are entered to the ms_dig_cfg trim structure in the EEPROM BURN section below
	serial.run();
	lwait(1 MSEC);    


//    _____  ______          _____     ______ ______ _____  _____   ____  __  __     _      _____    __      ________ 
//   |  __ \|  ____|   /\   |  __ \   |  ____|  ____|  __ \|  __ \ / __ \|  \/  |   | |    / ____|  /\ \    / /  ____|
//   | |__) | |__     /  \  | |  | |  | |__  | |__  | |__) | |__) | |  | | \  / |  / __)  | (___   /  \ \  / /| |__   
//   |  _  /|  __|   / /\ \ | |  | |  |  __| |  __| |  ___/|  _  /| |  | | |\/| |  \__ \   \___ \ / /\ \ \/ / |  __|  
//   | | \ \| |____ / ____ \| |__| |  | |____| |____| |    | | \ \| |__| | |  | |  (   /   ____) / ____ \  /  | |____ 
//   |_|  \_\______/_/    \_\_____/   |______|______|_|    |_|  \_\\____/|_|  |_|   |_|   |_____/_/    \_\/   |______|
//                                                                                                                    
//                                                                                
//Read back EEPROM contents, sort out data depending on selected test flow. Store results in part_data[].register_data and part_data[].ECC_data;

//if( TrimLockOut == true )
if( !GetUserSwitch( Force_Trim ))
{
	//Enable entire EEPROM word access  
	tmMap.dft_ee_cfg.b.ee0_dft_en = 1;				//Enable DFT functions EE0
	tmMap.dft_ee_cfg.b.ee1_dft_en = 1;				//Enable DFT functions EE1
	tmMap.dft_ee_cfg.b.ee0_mr_secded_bpas = 1;		//Enable entire word read/write	access on EE0  
	tmMap.dft_ee_cfg.b.ee1_mr_secded_bpas = 1;		//Enable entire word read/write	access on EE1 
	serial.write(tmMap.dft_ee_cfg); 
	serial.run();
	lwait(1 MSEC);  

	Read_All_EEPROM_WORD(); //read entire word (DATA+SECDED) with two reads per address

	//Log register data
	for( i = 0; i < 40; i++ ) 
	{
		FOR_EACH_SITE(site)  
		{
				msLogResult(site, DSIndex+(i*2), (part_data[site].Register_data[i] >> 16) & 0xFFFF );	// log DATA MSB bits [31:16]
				msLogResult(site, DSIndex+((i*2)+1), (part_data[site].Register_data[i]) & 0xFFFF );		// log DATA LSB bits [15:0]
		}		 
	}
	DSIndex+=80; 	
	SetSubTestNumber(SubTestNmbr[DSIndex]); 

	for( i = 0; i < 40; i++ ) //Log register SECDED bits (ECC + Parity)
	{
		FOR_EACH_SITE(site)
		{
				msLogResult(site, DSIndex+i, (part_data[site].ECC_data[i]) & 0x7F );	// log the ECC and parity bits [6:0]
		}		 
	}
	DSIndex+=40;	
	SetSubTestNumber(SubTestNmbr[DSIndex]);

	//serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	//serial.run();
	//serial.dequeue(temp_read_result);	

	//if(temp_read_result[0] != 2)
	//	lwait(1 MSEC);

	//lwait(20 MSEC); //The part falls out of testmode here

	//Reset error variables
	FOR_EACH_SITE(site)
	{
		CAS_Mismatch_Error[site] = 0; //Reset CAS_Mismatch_Error[]
		ECC_Reg_Error[site] = 0;	//Reset ECC_Reg_Err[]
	}
	
	//Parse through the ECC and DATA bits to check for errors.
	//	ECC - Check measured against calculated ECC value
	//	DATA - Check EE1 measured agaisnt expected CAS value for chosen CAS
	FOR_EACH_SITE(site)
	{
		for (int reg_idx = 0; reg_idx < 40; reg_idx++) //Loop through all EEPROM registers
		{
			if(reg_idx<8)	
			{		
				//Check EE0 measured ECC against calculated	EE0 ECC
				result = secdedCalc(part_data[site].Register_data[reg_idx], reg_idx, EE0);
				ECC_Reg_Error[site] = (result != part_data[site].ECC_data[reg_idx]) ? ECC_Reg_Error[site]+=1 : ECC_Reg_Error[site]; 
			}
			else	
			{	
				//Check EE1 measured ECC against calculated	EE1 ECC
				result = secdedCalc(part_data[site].Register_data[reg_idx], reg_idx-8, EE1);
				ECC_Reg_Error[site] = (result != part_data[site].ECC_data[reg_idx]) ? ECC_Reg_Error[site]+=1 : ECC_Reg_Error[site]; 

				//Check data bits...
				content = (unsigned long)getContentFunctions[reg_idx-8](); 
				if(part_data[site].Register_data[reg_idx] != content)
					CAS_Mismatch_Error[site] = CAS_Mismatch_Error[site] + 1;
				
			}
		}
	}

	//Log results
	FOR_EACH_SITE( site )
	{
		msLogResult( site, DSIndex, CAS_Mismatch_Error[site]);	//Log num register errors for CAS DATA bits
		msLogResult( site, DSIndex+1, ECC_Reg_Error[site]);		//Log num register errors for ECC bits
	}
	DSIndex+=2;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );


	FOR_EACH_SITE(site)
	{
		if( location == PACKAGETEST ) //CHECK FLOW
		{
			//store in temp multisite unions of the register union types. Parses the data for you into the union structure
			ms_prod_track_0[site].frame.fields.content = part_data[site].Register_data[0];
			ms_prod_track_1[site].frame.fields.content = part_data[site].Register_data[1];
			ms_prod_track_2[site].frame.fields.content = part_data[site].Register_data[2];
			ms_dut_id_cfg[site].frame.fields.content = part_data[site].Register_data[3];

			ms_trim_cfg0[site].frame.fields.content = part_data[site].Register_data[4];
			ms_trim_cfg1[site].frame.fields.content = part_data[site].Register_data[5]; 
			ms_dig_cfg_trim[site].frame.fields.content = part_data[site].Register_data[6];	//default EEPROM CP Trim setting, RLEV: needed?
			
			//Add parsed register data to individual trim components within the part_data EE_Data structure
			part_data[site].RCO_trim				=	ms_trim_cfg0[site].b.rco_iosc;
			part_data[site].RINT_trim				=	ms_trim_cfg0[site].b.rco_rint;
			part_data[site].PLL_N_trim				=	ms_trim_cfg0[site].b.pll_n;
			part_data[site].IREF_trim				=	ms_trim_cfg0[site].b.iref;
			part_data[site].VBG_trim				=	ms_trim_cfg0[site].b.vbg;
			part_data[site].TSD_trim				=	ms_trim_cfg0[site].b.tsd;
			part_data[site].VREF_trim				=	ms_trim_cfg0[site].b.vref_1p8d;

			part_data[site].csa_trim				=	ms_trim_cfg1[site].b.csa;
		
			part_data[site].EEPROM_revision			=	ms_prod_track_0[site].b.eeprom_rev;
			part_data[site].probe_x_loc				=	ms_prod_track_0[site].b.x_die_loc;
			part_data[site].probe_y_loc				=	ms_prod_track_0[site].b.y_die_loc;
			part_data[site].test_insertion_count	=	ms_prod_track_0[site].b.Itest;
			part_data[site].probe_wafer_number		=	ms_prod_track_0[site].b.factory_wafer;

			part_data[site].probe_lot_number		=	ms_prod_track_1[site].b.factory_lot;
			part_data[site].CAS_num					=	ms_prod_track_1[site].b.CASID;

			part_data[site].DUT_ID					=	ms_dut_id_cfg[site].b.DUT_ID;

			part_data[site].Skip_SFSM_ROM			=	ms_dig_cfg_trim[site].b.ee_skip_sfsm_rom_bist;
			part_data[site].Tie_ROM_CE_High			=	ms_dig_cfg_trim[site].b.ee_tie_rom_ce_high;

		}

		part_data[site].test_operation_code		= 	ms_prod_track_2[site].b.Ptest;
		part_data[site].EEtest					=	ms_prod_track_2[site].b.EEtest;


	


		//JV: Need to program this to keep track of flow on devices  //CHECK FLOW
		// AMTC
		//part_data[site].previously_passed_read_ones = 1;
		//part_data[site].previously_passed_read_zeros = 1;



			msLogResult(site, DSIndex,		ms_trim_cfg0[site].b.vbg );							//VBG trim code
			msLogResult(site, DSIndex+1,	ms_trim_cfg0[site].b.iref );						//IREF trim code
			msLogResult(site, DSIndex+2,	ms_trim_cfg0[site].b.pll_n );						//PLL_N trim code
			msLogResult(site, DSIndex+3,	ms_trim_cfg0[site].b.rco_iosc );					//PLL current trim code
			msLogResult(site, DSIndex+4,	ms_trim_cfg0[site].b.rco_rint );					//RINT current trim code
			msLogResult(site, DSIndex+5,	ms_trim_cfg0[site].b.tsd );							//TSD trim code
			msLogResult(site, DSIndex+6,	ms_trim_cfg1[site].b.csa );							//CSA trim code
			msLogResult(site, DSIndex+7,	ms_dig_cfg_trim[site].b.ee_skip_sfsm_rom_bist );	//Enable(1)/Disable(0) SFSM_ROM_SKIP
			msLogResult(site, DSIndex+8,	ms_dig_cfg_trim[site].b.ee_tie_rom_ce_high );		//Enable(1)/Disable(0) Tie ROM CE High
			msLogResult(site, DSIndex+9,	ms_prod_track_0[site].b.x_die_loc );				//Die X Coordiante
			msLogResult(site, DSIndex+10,	ms_prod_track_0[site].b.y_die_loc);					//Die Y Coordiante
			msLogResult(site, DSIndex+11,	ms_prod_track_0[site].b.factory_wafer );			//Probe Wafer Number
			msLogResult(site, DSIndex+12,	ms_prod_track_1[site].b.factory_lot );				//Probe Lot Number
			msLogResult(site, DSIndex+13,	ms_prod_track_1[site].b.CASID );					//CAS number
			msLogResult(site, DSIndex+14,	ms_dut_id_cfg[site].b.DUT_ID );						//DUT ID
			msLogResult(site, DSIndex+15,	(ms_dut_id_cfg[site].b.DUT_ID)&0xFFFF );			//1st half DUT ID
			msLogResult(site, DSIndex+16,	(ms_dut_id_cfg[site].b.DUT_ID >> 16)&0xFFFF );		//2nd half DUT ID
			msLogResult(site, DSIndex+17,	ms_prod_track_0[site].b.Itest );					//Test Insertion Counter
			msLogResult(site, DSIndex+18,	ms_prod_track_2[site].b.Ptest );					//Test Operation Number			
			msLogResult(site, DSIndex+19,	ms_prod_track_2[site].b.EEtest );					//EE Test paramter, allows for multipass in probe
	}
	DSIndex += 20;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	
	//Log if Ptest = 0b0011 on CI pass. This indicates DUT has previously passed FT test pass
	FOR_EACH_SITE(site)
	{
		if(ms_prod_track_2[site].b.Ptest == 0x3)
			msLogResult(site, DSIndex, 1);	//Log a 1 to indicate DUT previously passed FT test pass
		else
			msLogResult(site, DSIndex, 0);	//Log a 0 to indicate DUT did NOT previously pass FT test pass
	}
	DSIndex++;
	DSIndex+=3; //Skip Ptest decision logging
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( MS_ALL ) );
}
else //FT trim pass, read back metadata, store in multisite structures, log results. These will get re-programmed back in during EE_Burn
{
	DSIndex += 131; //Skip EE register value logging
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	//Now read back the metadata registers and then log results programmed from probe
	serial.read(0x3000);  //EE0_REG0 (ee_rev, x_loc, y_loc, and Itest)
	serial.run();
	serial.dequeue(temp_read_result);
	FOR_EACH_SITE(site)
		ms_prod_track_0[site].frame.fields.content = temp_read_result[site];

	serial.read(0x3004);  //EE0_REG1 (wafer_num, probe_lot, and Ptest)
	serial.run();
	serial.dequeue(temp_read_result);
	FOR_EACH_SITE(site)
		ms_prod_track_1[site].frame.fields.content = temp_read_result[site];

	serial.read(0x3008);  //EE0_REG2 (etest and cas)
	serial.run();
	serial.dequeue(temp_read_result);
	FOR_EACH_SITE(site)
		ms_prod_track_2[site].frame.fields.content = temp_read_result[site];

	serial.read(0x300C);  //EE0_REG3 (DUT ID)
	serial.run();
	serial.dequeue(temp_read_result);
	FOR_EACH_SITE(site)
		ms_dut_id_cfg[site].frame.fields.content = temp_read_result[site];


	//Log STORED results from Probe testing/programming of DUT EEPROM
	FOR_EACH_SITE(site)
	{
		msLogResult(site, DSIndex,		ms_prod_track_0[site].b.x_die_loc );				//Die X Coordiante
		msLogResult(site, DSIndex+1,	ms_prod_track_0[site].b.y_die_loc);					//Die Y Coordiante
		msLogResult(site, DSIndex+2,	ms_prod_track_0[site].b.factory_wafer );			//Probe Wafer Number
		msLogResult(site, DSIndex+3,	ms_prod_track_1[site].b.factory_lot );				//Probe Lot Number
		msLogResult(site, DSIndex+4,	ms_prod_track_1[site].b.CASID );					//CAS number
		msLogResult(site, DSIndex+5,	ms_dut_id_cfg[site].b.DUT_ID );						//DUT ID
		msLogResult(site, DSIndex+6,	(ms_dut_id_cfg[site].b.DUT_ID)&0xFFFF );			//1st half DUT ID
		msLogResult(site, DSIndex+7,	(ms_dut_id_cfg[site].b.DUT_ID >> 16)&0xFFFF );		//2nd half DUT ID
		msLogResult(site, DSIndex+8,	ms_prod_track_0[site].b.Itest );					//Test Insertion Counter
		msLogResult(site, DSIndex+9,	ms_prod_track_2[site].b.Ptest );					//Test Operation Number			
		msLogResult(site, DSIndex+10,	ms_prod_track_2[site].b.EEtest );					//EE Test paramter, allows for multipass in probe
	}
	DSIndex += 11;
	DSIndex += 1; //Skip CI_Ptest_0b0011_Check at FT trim pass
	SetSubTestNumber(SubTestNmbr[DSIndex]);


	//             __      __   ___  __   __     __     __          ___  __   ___  ___ 
	//   /\  \  / /  `    |  \ |__  /__` /  ` | /__` | /  \ |\ |     |  |__) |__  |__  
	//  /~~\  \/  \__,    |__/ |___ .__/ \__, | .__/ | \__/ | \|     |  |  \ |___ |___ 
	//  
	FOR_EACH_SITE(site)
	{	
		//Log if DUT is on 1st pass out of probe
			if(ms_prod_track_2[site].b.Ptest == 0x1)
				msLogResult(site, DSIndex, 1);	//Log a 1 to indicate DUT is on 1st pass out of probe
			else
				msLogResult(site, DSIndex, 0);	//Log a 0 otherwise
		
		//Log if DUT previously failed FT pass and is on a retest pass
			if(ms_prod_track_2[site].b.Ptest == 0x9)
				msLogResult(site, DSIndex+1, 1);	//Log a 1 to indicate DUT is an FT failure retest unit
			else
				msLogResult(site, DSIndex+1, 0);	//Log a 0 otherwise
		
		//Log if DUT previously passed FT and is on a retest pass
			if(ms_prod_track_2[site].b.Ptest == 0x3)
				msLogResult(site, DSIndex+2, 1);	//Log a 1 to indicate DUT is an FT pass retest unit
			else
				msLogResult(site, DSIndex+2, 0);	//Log a 0 otherwise
	}
	DSIndex+=3;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	FOR_EACH_SITE(site)
	{
		//Update metadata to be programmed in at end of EE_Check.cpp
		ms_prod_track_0[site].b.Itest++; //Update Itest
		ms_prod_track_2[site].b.Ptest = 0x9; //Update Ptest for pre-AVC FT to b'1001 (0x9)
		//ms_prod_track_2[site].bcom.cas = CAS_NUMBER[cas-1]; //Update CAS. Use
	}


}
	

//    ______ ______ _____  _____   ____  __  __     _____ _    _ ______ _____ _  __
//   |  ____|  ____|  __ \|  __ \ / __ \|  \/  |   / ____| |  | |  ____/ ____| |/ /
//   | |__  | |__  | |__) | |__) | |  | | \  / |  | |    | |__| | |__ | |    | ' / 
//   |  __| |  __| |  ___/|  _  /| |  | | |\/| |  | |    |  __  |  __|| |    |  <  
//   | |____| |____| |    | | \ \| |__| | |  | |  | |____| |  | | |___| |____| . \ 
//   |______|______|_|    |_|  \_\\____/|_|  |_|   \_____|_|  |_|______\_____|_|\_\
//                                                                                 
//                                                                                 
//EEPROM break-in and checkerboard is not needed at FT, only Probe. So this will not be ran at FT unless requested to by the Force_EE_Break_In user switch  										                                   
//if((TrimLockOut == false || GetUserSwitch( Force_Trim_Pass )) & (GetUserSwitch(Force_EE_Break_In)))	
if( GetUserSwitch( Force_Trim ) & (GetUserSwitch(Force_EE_Break_In)))
{	
	//Measure HVPulse voltage through "cp_dac" - V(HVPULSE)*10K/125K=VDAC
	qmsset( QMSB_GP, QMS_5V, QMS_10KHZ );

	tmMap.pin_ctrl.b.nflt_pup_dis = 1;		//disable nFLT pullup 
	tmMap.pin_ctrl.b.pwm_pup_dis = 1;   	//disable PWM pullup
	tmMap.pin_ctrl.b.fg_pup_dis = 1;		//disable FG_RD pullup
	serial.write(tmMap.pin_ctrl);
	serial.run();

	tmMap.ana_test0.b.amux_en = 1;					//Enable analog mux 0 - NC0 
	tmMap.dft_ee_cfg.b.ee0_dft_en = 1;				//Enable DFT functions EE0
	tmMap.dft_ee_cfg.b.ee_dft_cp_en = 1;			//Enable charge pump control overwrite and enable input
	tmMap.dft_ee_cfg.b.ee_dft_cp_dac = 63;			//Charge pump DAC input
	tmMap.dft_ee_cfg.b.asel_eeprom = 1;				//send buffer HV CP signal to analog test bus 
	tmMap.dft_ee_cfg.b.ee0_dft_en = 1;				//Enable DFT functions EE0
	tmMap.dft_ee_cfg.b.ee1_dft_en = 1;				//Enable DFT functions EE1
	tmMap.dft_ee_cfg.b.ee0_mr_secded_bpas = 1;		//Enable entire word read/write	access on EE0  
	tmMap.dft_ee_cfg.b.ee1_mr_secded_bpas = 1;		//Enable entire word read/write	access on EE1 

	serial.write(tmMap.ana_test0);
	serial.write(tmMap.dft_ee_cfg);
	serial.run();

	cbitclose(CBIT_20_Connect_QMS_to_NC0);
	lwait(10 MSEC); //JV: Wait needed for HVPULSE DAC OUT to settle
	qmsmv( QMSB_GP, QMS_PREC, 40, 13.0 );
	groupgetresults(HVPULSE_DAC_OUT, NUM_SITES); 
	
	//FOR_EACH_SITE(site)
	//{
	//	msLogResult(site, DSIndex, HVPULSE_DAC_OUT[site].value * 12.5);  //Convert measured EE_VDAC value to EE_HVPULSE value  V(HVPULSE)= VDAC/(10K/125K)
	//}
	DSIndex++;
	SetSubTestNumber(SubTestNmbr[DSIndex]);

	cbitopen(CBIT_20_Connect_QMS_to_NC0);

	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//Clean up
	qmsset( QMSB_GP, QMS_OFF, QMS_10KHZ );
	tmMap.dft_ee_cfg.b.ee_dft_cp_en = 0;	//Disnable charge pump control overwrite and enable input
	tmMap.dft_ee_cfg.b.ee_dft_cp_dac = 0;	//Charge pump DAC input
	tmMap.dft_ee_cfg.b.asel_eeprom = 0;		//send buffer HV CP signal to analog test bus 
	tmMap.ana_test0.b.amux_en = 0;			//Disable all analog mux 
	serial.write(tmMap.dft_ee_cfg);
	serial.write(tmMap.ana_test0);
	serial.run();
	//End Measure HVPulse voltage


	bool hvpulse_out_debug = FALSE;

	if(hvpulse_out_debug) //Debug - Send HVPULSE signal to nFLT 
	{		
		tmMap.dft_ee_cfg.b.asel_eeprom = 1;	//send buffer HV CP signal to analog test bus 
		tmMap.ana_test0.b.amux_en = 1;			//Enable analog mux 0 - nFLT 
		serial.write(tmMap.dft_ee_cfg);
		serial.write(tmMap.ana_test0);
		serial.run();
	}

	//serial.write(0x84, 0xFEED); //Enter testmode
	//serial.write(0x84, 0xDACE); 
	//serial.run();
	//lwait(1 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);		

	
	tmMap.dft_ee_cfg.b.ee_dft_block_mode = 3;	//Block mode ALL
	serial.write(tmMap.dft_ee_cfg);
	serial.run();
	
	serial.read(tmMap.dft_ee_cfg);
	serial.run();
	serial.dequeue(temp_read_result);


	//    _  _  _     _                ___     
	//   |_ |_ / \   |_) ._ _   _. | __ |  ._  
	//   |_ |_ \_/   |_) | (/_ (_| |<  _|_ | | 
	//                                         
	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;					//Disable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 1;					//Enable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);
	for( i=0; i<NUM_EEPROM_ERASE_CYCLES; i++ )	
	{
			//Write all ones
			serial.write(EE0_Start_Addr, (unsigned long)0xFFFFFFFF); //First write writes to SECDED
			serial.write(EE0_Start_Addr, (unsigned long)0xFFFFFFFF); //Second write writes to DATA
			serial.run();
			lwait(ee_burn_wait_block);
		//serial.read(tmMap.ee_status);
		//serial.run();
		//serial.dequeue(temp_read_result); 
			//Write all zeros
			serial.write(EE0_Start_Addr, (unsigned long)0x0); //First write writes to SECDED
			serial.write(EE0_Start_Addr, (unsigned long)0x0); //Second write writes to DATA
			serial.run();
			lwait(ee_burn_wait_block);
	}

	//    _  _       _                ___     
	//   |_ |_ /|   |_) ._ _   _. | __ |  ._  
	//   |_ |_  |   |_) | (/_ (_| |<  _|_ | | 
	//                                                                               
	tmMap.ee0_ctrl.b.ee0_stndby_en = 1;					//Enable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;					//Disable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);
	for( i=0; i<NUM_EEPROM_ERASE_CYCLES; i++ )	
	{
			//Write all ones
			serial.write(EE1_Start_Addr, (unsigned long)0xFFFFFFFF); //First write writes to SECDED
			serial.write(EE1_Start_Addr, (unsigned long)0xFFFFFFFF); //Second write writes to DATA
			serial.run();
			lwait(ee_burn_wait_block);
		
			//Write all zeros
			serial.write(EE1_Start_Addr, (unsigned long)0x0); //First write writes to SECDED
			serial.write(EE1_Start_Addr, (unsigned long)0x0); //Second write writes to DATA
			serial.run();
			lwait(ee_burn_wait_block);
	
	}	     

     
	//Check for all zeros after break-in
	//Enable both EEPROMS for readback
	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;					//Disable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;					//Disable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);
	Read_All_EEPROM_WORD( );

	FOR_EACH_SITE( site )
	{
		result = EE_Check_Word( 00, 00, site );	//Check 0s
		msLogResult( site, DSIndex, result );	//log EEPROM_Break_In_Pass
	}
	DSIndex++;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );

		
	if(hvpulse_out_debug) //Debug - Send HVPULSE signal to nFLT 
	{		
		tmMap.dft_ee_cfg.b.asel_eeprom = 0;	//remove buffer HV CP signal from analog test bus 
		tmMap.ana_test0.b.amux_en = 0;			//Disable all analog mux
		serial.write(tmMap.dft_ee_cfg);
		serial.write(tmMap.ana_test0);
		serial.run();
	}

	
	//   __                                 
	//  /  |_  _  _  |  _  __|_  _  _  __ _|
	//  \__| |(/_(_  |<(/_ | |_)(_)(_| | (_|
	//    
	tmMap.dft_ee_cfg.b.ee_dft_block_mode = 1;	//Write Even Regs
	tmMap.ee0_ctrl.b.ee0_stndby_en = 1;			//Enable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;			//Disable EE1 standby
	serial.write( tmMap.dft_ee_cfg );
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);

	serial.write(EE1_Start_Addr, (unsigned long)0xAAAAAAAA); //First write writes to SECDED
	serial.write(EE1_Start_Addr, (unsigned long)0xAAAAAAAA); //Second write writes to DATA
	serial.run();
	lwait(ee_burn_wait_block);	
	
	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;			//Disable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 1;			//Enable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);
	serial.write(EE0_Start_Addr, (unsigned long)0xAAAAAAAA); //First write writes to SECDED
	serial.write(EE0_Start_Addr, (unsigned long)0xAAAAAAAA); //Second write writes to DATA
	serial.run();
	lwait(ee_burn_wait_block);

	tmMap.dft_ee_cfg.b.ee_dft_block_mode = 2;	//Write Odd Regs
	serial.write( tmMap.dft_ee_cfg );
	serial.run();

	serial.write(EE0_Start_Addr, (unsigned long)0x55555555); //First write writes to SECDED
	serial.write(EE0_Start_Addr, (unsigned long)0x55555555); //Second write writes to DATA
	serial.run();
	lwait(ee_burn_wait_block);

	tmMap.ee0_ctrl.b.ee0_stndby_en = 1;			//Enable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;			//Disable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);
	serial.write(EE1_Start_Addr, (unsigned long)0x55555555); //First write writes to SECDED 
	serial.write(EE1_Start_Addr, (unsigned long)0x55555555); //Second write writes to DATA
	serial.run();
	lwait(ee_burn_wait_block);

	
	//Enable both EEPROMS for readback
	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;			//Disable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;			//Disable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);

	//Setup HIGH Margning DFT
	tmMap.dft_ee_cfg.b.ee0_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee1_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee0_mr_vread = 2;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
	tmMap.dft_ee_cfg.b.ee1_mr_vread = 2;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
	serial.write( tmMap.dft_ee_cfg );
	serial.run();

	//READ ALL EEPROM AND COMPARE TO EXPECTED RESULTS WITH MARGINING
	Read_All_EEPROM_WORD( );
	FOR_EACH_SITE( site )
	{
		result = EE_Check_Word( 1, 2, site );	
		msLogResult( site, DSIndex, result );  //Log CheckerBoard Margin High
	}
	DSIndex++;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );


	//Setup LOW Margning DFT
	tmMap.dft_ee_cfg.b.ee0_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee1_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee0_mr_vread = 1;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
	tmMap.dft_ee_cfg.b.ee1_mr_vread = 1;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
	serial.write( tmMap.dft_ee_cfg );
	serial.run();

	//READ ALL EEPROM AND COMPARE TO EXPECTED RESULTS WITH MARGINING
	Read_All_EEPROM_WORD();
	FOR_EACH_SITE( site )
	{
		result = EE_Check_Word( 1, 2, site );
		msLogResult( site, DSIndex, result );	//Log CheckerBoard Margin Low
	}
	DSIndex++;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );

	//Disable Margning DFT
	tmMap.dft_ee_cfg.b.ee0_mr_en = 0;		//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee1_mr_en = 0;		//Enable Margin read mode Application mode features + features to enable marginning
	serial.write( tmMap.dft_ee_cfg );
	serial.run();

	
	//  ___                      __                                 
	//   | __     _  __ _  _    /  |_  _  _  |  _  __|_  _  _  __ _|
	//  _|_| |\_/(/_ | _> (/_   \__| |(/_(_  |<(/_ | |_)(_)(_| | (_|
	//                                                              
	//                                                                                                                                                                      
	tmMap.dft_ee_cfg.b.ee_dft_block_mode = 1;	//Write Even Regs
	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;			//Disable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 1;			//Enable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.write( tmMap.dft_ee_cfg );
	serial.run();
	lwait(1 MSEC);
	

	serial.write(EE0_Start_Addr, (unsigned long)0x55555555); //First write writes to SECDED
	serial.write(EE0_Start_Addr, (unsigned long)0x55555555); //Second write writes to DATA
	serial.run();
	lwait(ee_burn_wait_block);
	
	tmMap.ee0_ctrl.b.ee0_stndby_en = 1;					//Enable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;					//Disable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);
	serial.write(EE1_Start_Addr, (unsigned long)0x55555555); //First write writes to SECDED
	serial.write(EE1_Start_Addr, (unsigned long)0x55555555); //Second write writes to DATA
	serial.run();
	lwait(ee_burn_wait_block);	

	tmMap.dft_ee_cfg.b.ee_dft_block_mode = 2;	//Write Odd Regs
	serial.write( tmMap.dft_ee_cfg );
	serial.run();

	serial.write(EE1_Start_Addr, (unsigned long)0xAAAAAAAA); //First write writes to SECDED
	serial.write(EE1_Start_Addr, (unsigned long)0xAAAAAAAA); //Second write writes to DATA
	serial.run();
	lwait(ee_burn_wait_block);	

	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;					//Disable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 1;					//Enable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);
	serial.write(EE0_Start_Addr, (unsigned long)0xAAAAAAAA); //First write writes to SECDED
	serial.write(EE0_Start_Addr, (unsigned long)0xAAAAAAAA); //Second write writes to DATA
	serial.run();
	lwait(ee_burn_wait_block);


	//Enable both EEPROMS for readback
	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;					//Disable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;					//Disable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);

	//Setup HIGH Margning DFT
	tmMap.dft_ee_cfg.b.ee0_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee1_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee0_mr_vread = 2;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
	tmMap.dft_ee_cfg.b.ee1_mr_vread = 2;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
	serial.write( tmMap.dft_ee_cfg );
	serial.run();

	//READ ALL EEPROM AND COMPARE TO EXPECTED RESULTS WITH MARGINING
	Read_All_EEPROM_WORD( );
	FOR_EACH_SITE( site )
	{
		result = EE_Check_Word( 2, 1, site );	
		msLogResult( site, DSIndex, result );	//Log CheckerBoard Margin High
	}
	DSIndex++;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );


	//Setup LOW Margning DFT
	tmMap.dft_ee_cfg.b.ee0_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee1_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee0_mr_vread = 1;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
	tmMap.dft_ee_cfg.b.ee1_mr_vread = 1;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
	serial.write( tmMap.dft_ee_cfg );
	serial.run();

	//READ ALL EEPROM AND COMPARE TO EXPECTED RESULTS WITH MARGINING
	Read_All_EEPROM_WORD();\
	FOR_EACH_SITE( site )
	{
		result = EE_Check_Word( 2, 1, site );
		msLogResult( site, DSIndex, result );	//Log CheckerBoard Margin Low
	}
	DSIndex++;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );

	//Disable Margning DFT
	tmMap.dft_ee_cfg.b.ee0_mr_en = 0;			//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee1_mr_en = 0;			//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee_dft_block_mode = 0;	//return to normal writing mode
	serial.write( tmMap.dft_ee_cfg );
	serial.run();

	
}
else
{
	DSIndex+=6;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
}




//    _   _  __  _ ___    __  _  _  _   _  _     _  ___ ___ __       _  _  _          _       _  ___ ___       
//   |_) |_ (_  |_  |    (_  |_ /  | \ |_ | \   |_)  |   | (_     / |_ /  /    _|_   |_) /\  |_)  |   | \_/ \  
//   | \ |_ __) |_  |    __) |_ \_ |_/ |_ |_/   |_) _|_  | __)   |  |_ \_ \_    |    |  /--\ | \ _|_  |  |   | 
//                                                                \                                         /  
// The SECDED bits cannot be left as all zeros. This section writes 0 to just the data bits of each register, letting the device set the ECC according to the data and address.
// Note: SECDED generation does not work with blockmode enabled. The address must be written sequentially. TTR: Use sequential I2C or RAM program for this. 
//		Or, since the data should be zeros already, set the ECC bits manually to what they should be. No need to set trim register ECC bits since they will be set anyways. 
//		We also don't need to set the ECC of the registers that will have CAS data in them.     
//		TTR: Just program the EEPROM CAS values here instead at the end of the ATE program in EE_Program.cpp

//if(TrimLockOut == false || GetUserSwitch( Force_Trim ))
if( GetUserSwitch( Force_Trim ))
{
	tmMap.dft_ee_cfg.b.ee0_dft_en = 0;				//Disable DFT functions EE0
	tmMap.dft_ee_cfg.b.ee1_dft_en = 0;				//Disable DFT functions EE1
	tmMap.dft_ee_cfg.b.ee0_mr_secded_bpas = 0;		//Disable entire word read/write	access on EE0
	tmMap.dft_ee_cfg.b.ee1_mr_secded_bpas = 0;		//Disable entire word read/write	access on EE1
	tmMap.dft_ee_cfg.b.ee_dft_block_mode = 0;		//return to normal writing mode
	serial.write(tmMap.dft_ee_cfg);
	serial.run(); 
	lwait(2 MSEC);

	//    _  _  _      
	//   |_ |_ / \   
	//   |_ |_ \_/   
	//                                         
	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;				//Enable EEPROM 0 by disabling EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 1;				//Disable EEPROM 1 by enabling EE1 standby
	tmMap.clkm_ctrl.b.app_clk_sel = 1;				//choose PLL clock, not RCO, as the EEPROM timing is based off the higher PLL clk.       
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.write(tmMap.clkm_ctrl);
	serial.run();
	lwait(2 MSEC);

	for(reg_idx=0; reg_idx<8; reg_idx++)
	{
		serial.write(EE0_Start_Addr + reg_idx*4, (unsigned long)0x0);	//EE0 - Reg0 starts at ADDR 0x1000
		serial.run();
		lwait(ee_burn_wait);
		serial.write(EE0_Start_Addr + reg_idx*4, (unsigned long)0x0);	//EE0 - Reg0 starts at ADDR 0x1000
		serial.run();
		lwait(ee_burn_wait);
		serial.write(EE0_Start_Addr + reg_idx*4, (unsigned long)0x0);	//EE0 - Reg0 starts at ADDR 0x1000
		serial.run();
		lwait(ee_burn_wait);
	}


	//    _  _       
	//   |_ |_ /|  
	//   |_ |_  |  
	//  
	tmMap.ee0_ctrl.b.ee0_stndby_en = 1;				//Disable EEPROM 0 by enabling EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;				//Enable EEPROM 1 by disabling EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	
	for(reg_idx=0; reg_idx<32; reg_idx++)
	{
		serial.write(EE1_Start_Addr + reg_idx*4, (unsigned long)0x0);	//EE1 - Reg0 starts at ADDR 0x1300
		serial.run();
		lwait(ee_burn_wait);
		serial.write(EE1_Start_Addr + reg_idx*4, (unsigned long)0x0);	//EE1 - Reg0 starts at ADDR 0x1300
		serial.run();
		lwait(ee_burn_wait);
		serial.write(EE1_Start_Addr + reg_idx*4, (unsigned long)0x0);	//EE1 - Reg0 starts at ADDR 0x1300
		serial.run();
		lwait(ee_burn_wait);
	}

	//Enable both EEPROMS for readback
	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;				//Disable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;				//Disable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);

	Read_All_EEPROM_DATA( );		
	FOR_EACH_SITE( site )
	{
		result = EE_Check_Data( 00, 00, site );		//Check just the 32 data bits for all zeros
		msLogResult( site, DSIndex, result );		//Log EEPROM data bits all-zeros check
	}
	DSIndex++;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );

	tmMap.dft_ee_cfg.b.ee_dft_block_mode = 0;		//return to normal writing mode
	serial.write( tmMap.dft_ee_cfg );
	serial.run();
}		
else
{
	DSIndex = DSIndex + 1;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
}

	

//    ______ ______ _____  _____   ____  __  __    ____  _    _ _____  _   _ 
//   |  ____|  ____|  __ \|  __ \ / __ \|  \/  |  |  _ \| |  | |  __ \| \ | |
//   | |__  | |__  | |__) | |__) | |  | | \  / |  | |_) | |  | | |__) |  \| |
//   |  __| |  __| |  ___/|  _  /| |  | | |\/| |  |  _ <| |  | |  _  /| . ` |
//   | |____| |____| |    | | \ \| |__| | |  | |  | |_) | |__| | | \ \| |\  |
//   |______|______|_|    |_|  \_\\____/|_|  |_|  |____/ \____/|_|  \_\_| \_|
//                                                                           
//                                                                           
//if(TrimLockOut == false || GetUserSwitch( Force_Trim )) 			
if( GetUserSwitch( Force_Trim ))
{
	//enter dig_cfg settings to the ms_dig_cfg structure
	FOR_EACH_SITE(site)
	{
		ms_dig_cfg_trim[site].b.ee_cp_dac_max_cnt_subtrhnd = tmMap.dig_cfg.b.ee_cp_dac_max_cnt_subtrhnd;								
		ms_dig_cfg_trim[site].b.ee_cp_hv_fall_step_dur = tmMap.dig_cfg.b.ee_cp_hv_fall_step_dur;
		ms_dig_cfg_trim[site].b.ee_cp_hv_rise_step_dur = tmMap.dig_cfg.b.ee_cp_hv_rise_step_dur;
		ms_dig_cfg_trim[site].b.ee_skip_sfsm_rom_bist = tmMap.dig_cfg.b.ee_skip_sfsm_rom_bist;
		ms_dig_cfg_trim[site].b.ee_tie_rom_ce_high = tmMap.dig_cfg.b.ee_tie_rom_ce_high;		
	}

	//Make sure EEPROM is NOT in DFT, block, and secded_bpas modes
	tmMap.dft_ee_cfg.b.ee0_dft_en = 0;				//Disable DFT functions EE0
	tmMap.dft_ee_cfg.b.ee1_dft_en = 0;				//Disable DFT functions EE1
	tmMap.dft_ee_cfg.b.ee0_mr_secded_bpas = 0;		//Disable entire word read/write	access on EE0
	tmMap.dft_ee_cfg.b.ee1_mr_secded_bpas = 0;		//Disable entire word read/write	access on EE1
	tmMap.dft_ee_cfg.b.ee_dft_block_mode = 0;		//return to normal writing mode
	serial.write(tmMap.dft_ee_cfg);
	serial.run();


	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;				//enable EEPROM 0 by disabling EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 1;				//Disable EEPROM 1 by enabling EE1 standby
	tmMap.clkm_ctrl.b.app_clk_sel = 1;				//choose PLL clock, not RCO, as the EEPROM timing is based off the higher PLL clk.
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.write(tmMap.clkm_ctrl);
	serial.run();
	

	//	 __        __           __        __     __     ___  __          
	//	|__) |  | |__) |\ |    |__)  /\  /__` | /  `     |  |__) |  |\/| 
	//	|__) \__/ |  \ | \|    |__) /~~\ .__/ | \__,     |  |  \ |  |  | 
	//	                                                                 
	FOR_EACH_SITE(site)
		ms_write_data[site] = ms_trim_cfg0[site].frame.fields.content;
	serial.write((int)0x3010, ms_write_data);	//EE0_REG4
	serial.write((int)0x3010, ms_write_data);	//EE0_REG4
	serial.run();
	lwait(ee_burn_wait);

	
	FOR_EACH_SITE(site)
		ms_write_data[site] = ms_trim_cfg1[site].frame.fields.content;
	serial.write((int)0x3014, ms_write_data);	//EE0_REG5
	serial.write((int)0x3014, ms_write_data);	//EE0_REG5
	serial.run();
	lwait(ee_burn_wait);



	FOR_EACH_SITE(site)
		ms_write_data[site] = ms_dig_cfg_trim[site].frame.fields.content;
	serial.write((int)0x3018, ms_write_data);	//EE0_REG6
	serial.write((int)0x3018, ms_write_data);	//EE0_REG6
	serial.run();
	lwait(ee_burn_wait);

	FOR_EACH_SITE(site)
		ms_write_data[site] = 0;
	serial.write((int)0x301C, ms_write_data);	//EE0_REG7
	serial.write((int)0x301C, ms_write_data);	//EE0_REG7
	serial.run();
	lwait(ee_burn_wait);

	
	//   __        __                 ___ ___       __       ___      
	//  |__) |  | |__) |\ |     |\/| |__   |   /\  |  \  /\   |   /\  
	//  |__) \__/ |  \ | \|     |  | |___  |  /~~\ |__/ /~~\  |  /~~\ 
	//    

	//If user switch requested, this will add fake metadata
	if(GetUserSwitch(SET_FAKE_METADATA_FT))	
	{
		FOR_EACH_SITE(site) 
		{
			ms_prod_track_0[site].b.x_die_loc = 22;
			ms_prod_track_0[site].b.y_die_loc = 33;
			ms_prod_track_0[site].b.Itest = 001;
			ms_prod_track_0[site].b.factory_wafer = 4;
			ms_prod_track_1[site].b.factory_lot = 0xFFFF;
			ms_prod_track_2[site].b.Ptest = 0001;
			ms_prod_track_2[site].b.EEtest = 001;
			ms_prod_track_1[site].b.CASID = 0xFFFF;
		}
	}

	FOR_EACH_SITE(site)
		ms_write_data[site] = ms_prod_track_0[site].frame.fields.content;
	serial.write((int)0x3000, ms_write_data);	//EE0_REG0
	serial.write((int)0x3000, ms_write_data);	//EE0_REG0
	serial.run();
	lwait(ee_burn_wait);

	FOR_EACH_SITE(site)
		ms_write_data[site] = ms_prod_track_1[site].frame.fields.content;
	serial.write((int)0x3004, ms_write_data);	//EE0_REG1
	serial.write((int)0x3004, ms_write_data);	//EE0_REG1
	serial.run();
	lwait(ee_burn_wait);

	FOR_EACH_SITE(site)
		ms_write_data[site] = ms_prod_track_2[site].frame.fields.content;
	serial.write((int)0x3008, ms_write_data);	//EE0_REG2
	serial.write((int)0x3008, ms_write_data);	//EE0_REG2
	serial.run();
	lwait(ee_burn_wait);

	//EE0_REG3 programmed below inthe DUT ID section

	//Log metadata
	FOR_EACH_SITE(site)
	{
		msLogResult( site, DSIndex,   ms_prod_track_0[site].b.x_die_loc);
		msLogResult( site, DSIndex+1, ms_prod_track_0[site].b.y_die_loc);
		msLogResult( site, DSIndex+2, ms_prod_track_0[site].b.factory_wafer);
		msLogResult( site, DSIndex+3, ms_prod_track_1[site].b.factory_lot);
		msLogResult( site, DSIndex+4, ms_prod_track_1[site].b.CASID);
		msLogResult( site, DSIndex+5, ms_prod_track_0[site].b.Itest);
		msLogResult( site, DSIndex+6, ms_prod_track_2[site].b.Ptest);
		msLogResult( site, DSIndex+7, ms_prod_track_2[site].b.EEtest);
	}
	DSIndex += 8;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( MS_ALL ) );	



	//    ___  _   _ _____   ___ ___  
	//   |   \| | | |_   _| |_ _|   \ 
	//   | |) | |_| | | |    | || |) |
	//   |___/ \___/  |_|   |___|___/ 
	//                                
	if(GetUserSwitch(New_DUT_ID)) //if user selects to add new DUT ID (when DUT ID not programmed in at Probe or blind build)
	{
		//Add a Unique ID to DUT based off current year, month, day, hour, minute, and second
		Create_UniqueID(); //puts a unique ID into ms_dut_id_cfg
		FOR_EACH_SITE(site)
			ms_dut_id_cfg[site].frame.fields.content = ms_dut_id_cfg[site].frame.fields.content;
	}	

	FOR_EACH_SITE(site)
		ms_write_data[site] = ms_dut_id_cfg[site].frame.fields.content;
	serial.write((int)0x300C, ms_write_data);	//EE0_REG3 DUT ID
	serial.write((int)0x300C, ms_write_data);	//EE0_REG3 DUT ID
	serial.run();
	lwait(ee_burn_wait);
			
	serial.read((int)0x300C); //Read DUT ID EE0_REG3 
	serial.run();
	serial.dequeue(temp_read_result);	

	//Check to make sure EEPROM ID wrote correctly
	
	FOR_EACH_SITE(site)
	{
		if(temp_read_result[site] != ms_dut_id_cfg[site].frame.fields.content)
			msLogResult(site, DSIndex, 1 );	//Log as fail to indicate the EEPROM does not read same as the DUT ID
		else
			msLogResult(site, DSIndex, 0 );	//Log no fail
		
		//Log EEPROM DUT ID as the full ID (for datalog sorting) and split-up (for easy reading on the ATE shell)	
		msLogResult( site, DSIndex+1, ms_write_data[site] );
		msLogResult( site, DSIndex+2, ms_write_data[site]&0xFFFF );
		msLogResult( site, DSIndex+3, (ms_write_data[site]>>16)&0xFFFF );
	}
	DSIndex += 4;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
}
else  //No need to update ITEST/Ptest at CI
{
	DSIndex+=12; //Skip logging
	SetSubTestNumber(SubTestNmbr[DSIndex]);
}


//EEPROM Margin Check After Trim (DEBUG, NOT PRODUCTION....or perhaps keep in SafeLaunch?)
//if( TrimLockOut == false || GetUserSwitch( Force_Trim ) ) 										
if( GetUserSwitch( Force_Trim ))
{
	bool posttrim_EE_margin_check_fail[NUM_SITES];
	posttrim_EE_margin_check_fail[0] = FALSE;
	posttrim_EE_margin_check_fail[1] = FALSE;
	posttrim_EE_margin_check_fail[2] = FALSE;
	posttrim_EE_margin_check_fail[3] = FALSE;

	//Enable both EEPROMS for readback
	tmMap.dft_ee_cfg.b.ee0_dft_en = 1;				//Enable DFT functions EE0
	tmMap.dft_ee_cfg.b.ee1_dft_en = 1;				//Enable DFT functions EE1
	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;				//Disable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;				//Disable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.write(tmMap.dft_ee_cfg);
	serial.run();
	lwait(3 MSEC);

	for (i=1; i<4; i++)
	{
		if (i == 1)
		{
			//Nom margin, do nothing
		}
		if (i == 2)
		{
			//Setup LOW Margning DFT
			tmMap.dft_ee_cfg.b.ee0_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
			tmMap.dft_ee_cfg.b.ee1_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
			tmMap.dft_ee_cfg.b.ee0_mr_vread = 1;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
			tmMap.dft_ee_cfg.b.ee1_mr_vread = 1;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
			serial.write( tmMap.dft_ee_cfg );
			serial.run();
			lwait(3 MSEC);
		}
		if (i == 3)
		{
			//Setup HIGH Margning DFT
			tmMap.dft_ee_cfg.b.ee0_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
			tmMap.dft_ee_cfg.b.ee1_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
			tmMap.dft_ee_cfg.b.ee0_mr_vread = 2;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
			tmMap.dft_ee_cfg.b.ee1_mr_vread = 2;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
			serial.write( tmMap.dft_ee_cfg );
			serial.run();
			lwait(3 MSEC);
		}

		serial.read((int)0x3000);  //Reg 0
		serial.run();
		serial.dequeue(temp_read_result);
			FOR_EACH_SITE(site)
			{
				if(temp_read_result[site] != ms_prod_track_0[site].frame.fields.content)
					posttrim_EE_margin_check_fail[site] = TRUE; 
			}

		serial.read((int)0x3004);  //Reg 1
		serial.run();
		serial.dequeue(temp_read_result);
			FOR_EACH_SITE(site)
			{
				if(temp_read_result[site] != ms_prod_track_1[site].frame.fields.content)
					posttrim_EE_margin_check_fail[site] = TRUE; 
			}

		serial.read((int)0x3008);  //Reg 2
		serial.run();
		serial.dequeue(temp_read_result);
			FOR_EACH_SITE(site)
			{
				if(temp_read_result[site] != ms_prod_track_2[site].frame.fields.content)
					posttrim_EE_margin_check_fail[site] = TRUE; 
			}
		
		serial.read((int)0x300C);  //Reg 3
		serial.run();
		serial.dequeue(temp_read_result);
			FOR_EACH_SITE(site)
			{
				if(temp_read_result[site] != ms_dut_id_cfg[site].frame.fields.content)
					posttrim_EE_margin_check_fail[site] = TRUE; 
			}
		serial.read((int)0x3010); //Reg 4
		serial.run();
		serial.dequeue(temp_read_result);
			FOR_EACH_SITE(site)
			{
				if(temp_read_result[site] != ms_trim_cfg0[site].frame.fields.content)
					posttrim_EE_margin_check_fail[site] = TRUE; 
			}
		serial.read((int)0x3014); //Reg 5
		serial.run();
		serial.dequeue(temp_read_result);
			FOR_EACH_SITE(site)
			{
				if(temp_read_result[site] != ms_trim_cfg1[site].frame.fields.content)
					posttrim_EE_margin_check_fail[site] = TRUE; 
			}
		serial.read((int)0x3018); //Reg 6
		serial.run();
		serial.dequeue(temp_read_result);
			FOR_EACH_SITE(site)
			{
				if(temp_read_result[site] != ms_dig_cfg_trim[site].frame.fields.content)
					posttrim_EE_margin_check_fail[site] = TRUE; 
			}
		//serial.read((int)0x301C); //Reg 7
		//serial.run();
		//serial.dequeue(temp_read_result);
		//	FOR_EACH_SITE(site)
		//	{
		//		if(temp_read_result[site] != 0)
		//			posttrim_EE_margin_check_fail[site] = TRUE; 
		//	}
	
		//Log results for each margin setting
		FOR_EACH_SITE( site )
		{

			if(posttrim_EE_margin_check_fail[site] == true)
			{
				lwait(1 MSEC);
				msLogResult( site, DSIndex, 1 );	//Log as a fail
			}
			else
			{
				msLogResult( site, DSIndex, 0 );	//Log as a pass 
			}	
		}
		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	//Disable Margning DFT
	tmMap.dft_ee_cfg.b.ee0_mr_en = 0;			//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee1_mr_en = 0;			//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee_dft_block_mode = 0;	//return to normal writing mode
	serial.write( tmMap.dft_ee_cfg );
	serial.run();	
}
else
{
	DSIndex += 3; //Skip margin logging
	SetSubTestNumber(SubTestNmbr[DSIndex]); 
}
if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );



//     ___ _    ___   _   _  _   _   _ ___ 
//    / __| |  | __| /_\ | \| | | | | | _ \
//   | (__| |__| _| / _ \| .` | | |_| |  _/
//    \___|____|___/_/ \_\_|\_|  \___/|_|  
//                                         
	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	sp100set(VBB1_SPU_GP, SP_FV, 0.0, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 	

	lwait(1 MSEC);
	sp100set(VBB1_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 	
	
	lwait (3 MSEC);
	cbitopen(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_17_Connect_25K_Resistor_to_1ROSC,
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN,
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	//Connect 22uF cap to VBB
				CBIT_49_Connect_VREF_and_VREG_to_GND );
	//gprclosem(	GPM6_Connect_VREG_AND_VREF_K);
	gpropenk(	GPK7_Connect_SPU_to_VBB1);
	lwait(2 MSEC); 

	CPP_TT_LOGGING(1, 0, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

	return( msSiteStat( MS_ALL ) ); // Return w/status

} // END_ETS_PRGFLOW_FUNC