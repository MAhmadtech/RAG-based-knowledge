#include	"includes.h"

int	lot_letters_to_int( char letter[] );

// Test Function: EEPROM_program
ETS_PRGFLOW_FUNC EEPROM_program( int DSIndex, LPCTSTR TestLabel )
{

	bool	AVC_test_bypass=master_test_bypass; // Not for production - debug only, set to false for production

	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);

	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging

    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}
	
	if( stop_on_break )
		lwait(1 );
	
	int		i, site;//, reg;
	unsigned long int	/*data[NUM_SITES],*/ error[NUM_SITES], ecc_error[NUM_SITES];
	unsigned long int	data_test[NUM_SITES][4];
	double vbb;
  
	DPIN_FAILSTR	FailData[5];
	int		num_fails; 

	//RESULTS_STR AGND_results[NUM_SITES];
	
	//LPCTSTR	LotNumber_lpctstr, 
	//		SubLotNumber_lpctstr;
	char	Fab[] = "~", 
			Test[] = "~", 
			split1[] = "~", 
			split2[] = "~", 
			w_check[] = "~",
			ft_mode[] = "~",
			ft_temp[] = "~",
			hyphen1[] = "~",
			hyphen2[] = "~",
			TempC[] = "~";

	char	*Fab_ptr = Fab, 
			*Test_ptr = Test, 
			*split1_ptr = split1, 
			*split2_ptr = split2, 
			*w_check_ptr = w_check,
			*ft_mode_ptr = ft_mode,
			*ft_temp_ptr = ft_temp,
			*hyphen1_ptr = hyphen1,
			*hyphen2_ptr = hyphen2,
			*TempC_ptr = TempC;


	//unsigned long int	LotNumber, wafer;
	//int		w_check_int, format_error, *x, *y, format_check;

	const char* test = getenv("ADSiteOU");

	dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_5MHZ)) );		//run at 5MHz rather than 10MHz to prevent EEPROM readback issues
	lwait(3 MS);


	if( cas == A891991_3_JP )
	{
		FOR_EACH_SITE( site )
		{	
			part_data[site].CAS_num			=	20225;
			part_data[site].violvl_trim		=	0;	//3.3V Operation
			part_data[site].rov_sel_trim	=	1;	//disable OV on Reset
			part_data[site].fst_sync_trim		=	1;	//trim this option to use the metastability syncronizers on the input pins

		}
	}
	else if( cas == A891991_5_JP )
	{
		FOR_EACH_SITE( site )
		{	
			part_data[site].CAS_num			=	20222;
			part_data[site].violvl_trim		=	1;	//5V Operation
			part_data[site].rov_sel_trim	=	1;	//disable OV on Reset
			part_data[site].fst_sync_trim		=	1;	//trim this option to use the metastability syncronizers on the input pins
		}
	}
	else if( cas == A891991_3_EV )
	{
		FOR_EACH_SITE( site )
		{	
			part_data[site].CAS_num			=	20227;
			part_data[site].violvl_trim		=	0;	//3.3V Operation
			part_data[site].rov_sel_trim	=	1;	//disable OV on Reset
			part_data[site].fst_sync_trim		=	1;	//trim this option to use the metastability syncronizers on the input pins

		}
	}
	else
	{
		FOR_EACH_SITE( site )
		{	
			part_data[site].CAS_num			=	20226;
			part_data[site].violvl_trim		=	1;	//5V Operation
			part_data[site].rov_sel_trim	=	1;	//disable OV on Reset
			part_data[site].fst_sync_trim		=	1;	//trim this option to use the metastability syncronizers on the input pins
		}
	}

    cbitclose(	C4_APU_to_SDO_or_CS3P,
				C0_APU_to_DIAG_or_CS1P,
				C35_APU_to_SAL_or_CS2P,
				C39_APU_to_SCL_or_CS3M,
				C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER,
				C31_AMP_INPUTS_to_GND_DIV_or_APU );

	cbitclose( C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL );
	//cbitclose(C7_2p2UF_to_BLEEDER_or_VBB); //20260127 Evaluate closing big line cap for signal stability before entering test mode and subsequent reads. Need to supplement this change with settle time
	lwait(3 MS);
	gprclosek( GPK17_DPU13_SAL_COMP );
	lwait(3 MS );

	vbb = VBB_EEPROM;
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );
	//sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA, 5 ); //20260127 augment settle time below
	//lwait(10 MS); //20260127 Additional settle time

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
	dpinforce("DP13_GHX", "1", 2.5, DIG_LO, MS_ALL );
	lwait(3 MS);

	//Read_Serial( STATUS );

	FOR_EACH_SITE( site )
	{
		payload[site] = VRG_8V | VPT_PHASE_DEFAULT /*| VIO_setting*/;	//set VIO to CAS level
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE, MCU_NOANALOG, INITIAL_WRITE );

	//Testmode Access
	cbitopen( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	lwait(3 MS);

	apu12set( APU20_SDI_CS2M_GP , APU12_FV, V_TM, APU_10V, APU12_100MA, PIN_TO_VI );
	lwait(2 MS);

	apu12set( APU20_SDI_CS2M_GP , APU12_FV, 0, APU_10V, APU_10MA, PIN_TO_VI );
	lwait(2 MS); 

	apu12set( APU20_SDI_CS2M_GP , APU12_OFF, 0, APU_10V, APU_10MA, PIN_TO_VI );
	lwait(2 MS); 

	cbitclose( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
	lwait(3 MS);

	Test_Mode_Key();	// unlock the test mode registers
	lwait(2 MS);

	FOR_EACH_SITE( site )
	{
		payload[site] = treg_rd_sel;	//set readbacks to be from Test Registers not Customer Registers
	}
	serial_write( TM_R2, payload, TEST_WRITE, NULL, INITIAL_WRITE );

/////////////////////////////////////////////////////////////////////////////////////////////////////////////
// AVC18 - Read and Store All EEPROMs rows
//				EEPROM Write Parameter
//					-N/A
//				EEPROM Read Parameter
//					-Read All EEPROMs
//				Datalog Parameter
//					-All EEPROM Rows
//				Datalog Tag Name
//					-MemProg_Eeprom_Data
//					-MemProg_ITEST_Count
//					-MemProg_PTEST_Data
//					-MemProg_ETEST_Data
//				AVC Comments
//					-Read and datalog all EEPROM rows. 
//						Be sure to include all Error Correction Code (raw ECC) bits to program the full register width. 
//						(ECC disabled).
//					-Make sure you store metadata rows for adding back in.
////////////////////////////////////////////////////////////////////////////////////////////////////////////
	
	Read_Serialx4x16();//READ ALL ROWS

	FOR_EACH_SITE(site)
	{
 		//for( reg=4; reg<20;reg++)
			//msLogResult( site, DSIndex+(reg-4), part_data[site].Register_data[reg] );
		
		part_data[site].ee_revision			= part_data[site].Register_data[19]	& 0x000003F;
		part_data[site].probe_x_loc			= (part_data[site].Register_data[19]& 0x0003FC0) >> 6;
		part_data[site].probe_y_loc			= (part_data[site].Register_data[19]& 0x03FC000) >> 14;
		part_data[site].itest				= (part_data[site].Register_data[19]& 0x3C00000) >> 22;

		part_data[site].probe_wafer_number	= part_data[site].Register_data[20]	& 0x000003F;
		part_data[site].probe_lot_number	= (part_data[site].Register_data[20]& 0x03FFFC0) >> 6;
		part_data[site].ptest				= (part_data[site].Register_data[20]& 0x3C00000) >> 22;
		//part_data[site].etest				= (part_data[site].Register_data[22]& 0x00000FF);
		part_data[site].etest				= (part_data[site].Register_data[22]& 0x0000007);//3 bits only to align with AVC
		part_data[site].eepost_status		= (part_data[site].Register_data[21]& 0x0000380) >> 7;//DO NOT USE for AVC19, datalogging purposes only


	}
	//DSIndex+=16;

	//Datalog Metadata
	FOR_EACH_SITE(site)
	{
		if( !AVC_test_bypass )
		{
			msLogResult( site, DSIndex, part_data[site].itest );
			msLogResult( site, DSIndex+1, part_data[site].probe_x_loc );
			msLogResult( site, DSIndex+2, part_data[site].probe_y_loc );
			msLogResult( site, DSIndex+3, part_data[site].ee_revision );
			msLogResult( site, DSIndex+4, part_data[site].ptest );
			msLogResult( site, DSIndex+5, part_data[site].probe_lot_number );
			msLogResult( site, DSIndex+6, part_data[site].probe_wafer_number );
			msLogResult( site, DSIndex+7, part_data[site].etest );
		}

		//etsprintf("S0%d part_data[site].itest: %d\n", site + 1, part_data[site].itest);
		//etsprintf("S0%d part_data[site].probe_x_loc: %d\n", site + 1, part_data[site].probe_x_loc);
		//etsprintf("S0%d part_data[site].probe_y_loc: %d\n", site + 1, part_data[site].probe_y_loc);
		//etsprintf("S0%d part_data[site].ee_revision: %d\n", site + 1, part_data[site].ee_revision);
		//etsprintf("S0%d part_data[site].ptest: %d\n", site + 1, part_data[site].ptest);
		//etsprintf("S0%d part_data[site].probe_lot_number: %d\n", site + 1, part_data[site].probe_lot_number);
		//etsprintf("S0%d part_data[site].probe_wafer_number: %d\n", site + 1, part_data[site].probe_wafer_number);
		//etsprintf("S0%d part_data[site].etest: %d\n", site + 1, part_data[site].etest);
	}
	DSIndex+=8;
	SetSubTestNumber(SubTestNmbr[DSIndex]);

	//Datalog all rows
	for( int reg=0; reg<23;reg++)	
	{
		FOR_EACH_SITE(site)
		{
			msLogResult( site, DSIndex+(reg), (part_data[site].Register_data[reg]&0xFFFF0000)>>16 );//MSB			
			msLogResult( site, DSIndex+(reg)+1, part_data[site].Register_data[reg]&0xFFFF );//LSB
		}
		DSIndex++;
	}
	DSIndex+=23;
    SetSubTestNumber( SubTestNmbr[DSIndex] );

///////////////////////////////////////////////////////////
//End of
//AVC18 - Read and Store All EEPROMs rows
///////////////////////////////////////////////////////////

//////FOR_EACH_SITE(site)
//////{
//////	if(site==0){
//////		part_data[site].ptest = 15;//debug only to force check all 1's and erase
//////		part_data[site].etest = 7;//debug only to force check all 1's and erase
//////	}
//////	else if (site==1){
//////		part_data[site].ptest = 9;//debug only to force check all 1's and erase
//////		part_data[site].etest = 1;//debug only to force check all 1's and erase
//////	}
//////	else{
//////		part_data[site].ptest = 3;//debug only to force check all 1's and erase
//////		part_data[site].etest = 3;//debug only to force check all 1's and erase
//////	}
//////}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////
// AVC19 - PTEST & ETEST Decision Tree
//				EEPROM Write Parameter
//					-N/A
//				EEPROM Read Parameter
//					-ETEST & PTEST Data
//				Datalog Parameter
//					-Decision P/F
//				Datalog Tag Name
//					-MemCheck_Retention_Status
//				AVC Comments
//					-Read and datalog Insertions Count, ETEST & PTEST values, 
//						and pass/fail depending on decision if statement (use 1Pr_I_E_P_TEST_Decoder Tab)
////////////////////////////////////////////////////////////////////////////////////////////////////////////

	//ETEST = 7 means NEW Material
	//PTEST = 4 means untested New Material
	//PTEST = 9 means tested in FT-HOT New Solution
	//PTEST = 13 means tested in FT-AMB New Solution
	//etsprintf("\n-----AVC19-----\n");
	FOR_EACH_SITE( site )
	{
		if( !AVC_test_bypass )
		{
			if(temperature == HOT) msLogResult( site, DSIndex, part_data[site].ptest == 4 || part_data[site].ptest == 9 || part_data[site].ptest == 13);
			//if(temperature == HOT) msLogResult( site, DSIndex, part_data[site].ptest == 4 || part_data[site].ptest == 9 || part_data[site].ptest == 13 || part_data[site].ptest == 1);//debug only
			else if(temperature == ROOM) msLogResult( site, DSIndex, part_data[site].ptest == 9 || part_data[site].ptest == 13);
			else if(temperature == COLD) msLogResult( site, DSIndex, part_data[site].ptest == 13);

			msLogResult( site, DSIndex+1,	part_data[site].etest == 7 || part_data[site].etest == 1 );
		}
	}
	DSIndex+=2;
	SetSubTestNumber( SubTestNmbr[DSIndex] );


///////////////////////////////////////////////////////////
//End of
//AVC19 - PTEST & ETEST Decision Tree
///////////////////////////////////////////////////////////

	//if( temperature == HOT && GetUserSwitch(GP7) )

	if( temperature == HOT && limits == FT_LIMITS )
	{

			//AVC-20 Auto-pattern Check All 1's
			mcurun	( MCU_NOANALOG, "PostBake_Read_1s"); //run pattern		
		
			FOR_EACH_SITE(site)
			{
				if (part_data[site].ptest == 4 && part_data[site].etest == 7)
				{
					num_fails = dpingetfaildata( DP4_SDO, FailData, 1, site ); //Fail count in first scan chain
					msLogResult(site, DSIndex, num_fails);
					if(fastBin()) return( msSiteStat( MS_ALL ) );
				}
				else if (part_data[site].ptest == 9 && part_data[site].etest == 1)
				{
					num_fails = 0;//force pass for retesting bin1 parts
					msLogResult(site, DSIndex, num_fails);
				}
				else if (part_data[site].ptest == 13 && part_data[site].etest == 1)//else if (part_data[site].ptest == 13 && part_data[site].etest == 1)
				{
					num_fails = 0;//force pass for retesting bin1 parts
					msLogResult(site, DSIndex, num_fails);
				}
				else
				{
					num_fails = 999;//ptest and etest values invalid
					msLogResult(site, DSIndex, num_fails);
				}
				
			}

			//AVC-24 Update ptest, itest, etest
			FOR_EACH_SITE(site)
			{
				part_data[site].itest = 2;
				part_data[site].ptest = 9;
				part_data[site].etest = 1;

				//Reg 19				Binary Count of Test exexutions			Probe Y Location							Probe X Location					EEPROM revision
				data_test[site][0] =	part_data[site].itest<<22			|	part_data[site].probe_y_loc<<14			|	part_data[site].probe_x_loc<<6	|	part_data[site].ee_revision;
				
				//Reg 20				Last Test Pass							3rd to 7th digit of Lot Number				Wafer Number
				data_test[site][1] =	part_data[site].ptest<<22			|	part_data[site].probe_lot_number<<6		|	part_data[site].probe_wafer_number;

				//Reg 21				CAS Number								Post Bake Status
				data_test[site][2] =	part_data[site].CAS_num<<10			|	part_data[site].eepost_status<<7;	//Note positions [6:0] are spare in this register

				//Reg 22
				data_test[site][3] =	part_data[site].etest;
			}

			//AVC-22 Erase All Rows
			mcurun	( MCU_NOANALOG, "BlockMode_Erase"); //run pattern

			FOR_EACH_SITE( site )
			{
				payload[site] = wrap_bypass | ee_en_inv;	//this sets wrap_bypass and ee_en_inv
			}
			serial_write( TM_R10, payload, TEST_WRITE );
			//AVC-23 Re-write Metadata with udpated ptest, itest, etest
			for( i=19; i<23; i++ )
			{
				FOR_EACH_SITE( site )
				{
					payload[site] = i<<1;	//address to program
				}
				serial_write( TM_R8, payload, TEST_WRITE );

				FOR_EACH_SITE( site )
				{
					payload[site] = (data_test[site][i-19] & 0x000000FF)<<1;	//data to program
				}
				serial_write( TM_R4, payload, TEST_WRITE );
			
				FOR_EACH_SITE( site )
				{
					payload[site] = ((data_test[site][i-19] & 0x0000FF00)>>8)<<1;	//data to program
				}
				serial_write( TM_R5, payload, TEST_WRITE );

				FOR_EACH_SITE( site )
				{
					payload[site] = ((data_test[site][i-19] & 0x00FF0000)>>16)<<1;	//data to program
				}
				serial_write( TM_R6, payload, TEST_WRITE );

				FOR_EACH_SITE( site )
				{
					payload[site] = ((data_test[site][i-19] & 0x03000000)>>24)<<1;	//data to program
				}
				serial_write( TM_R7, payload, TEST_WRITE );

				FOR_EACH_SITE( site )
				{
					payload[site] = auto_wr;	//sets auto_wr
				}

				serial_write( TM_R13, payload, TEST_WRITE, VPP_SEQ );	
				lwait(40 MS );	

				FOR_EACH_SITE( site )
				{
					payload[site] = 0x000;	//clears auto_wr
				}
				serial_write( TM_R13, payload, TEST_WRITE );
				
			}

			FOR_EACH_SITE( site )
			{
				payload[site] = 0x80;	//this clears wrap_bypass and leaves ee_en_inv set
			}
			serial_write( TM_R10, payload, TEST_WRITE );

			//Power on Reset
			vbb = VBB_EEPROM;
			///////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL );	// Wake 
			dpinforce("DP13_GHX", "1", 2.5, DIG_LO, MS_ALL );

			sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0, SP_100V, SP_100MA , 5 );
			sp100set( SPU3_UP4_VBB_S1_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
			lwait(10 MS);

			sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );

			///////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "- ------ 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
			dpinforce("DP13_GHX", "1", 2.5, DIG_LO, MS_ALL );
			lwait(3 MS);

			//Testmode Access
			cbitopen( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
			lwait(3 MS);

			apu12set( APU20_SDI_CS2M_GP , APU12_FV, V_TM, APU_10V, APU12_100MA, PIN_TO_VI );
			lwait(2 MS);

			apu12set( APU20_SDI_CS2M_GP , APU12_FV, 0, APU_10V, APU_10MA, PIN_TO_VI );
			lwait(2 MS); 

			apu12set( APU20_SDI_CS2M_GP , APU12_OFF, 0, APU_10V, APU_10MA, PIN_TO_VI );
			lwait(2 MS); 

			cbitclose( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
			lwait(3 MS);

			Test_Mode_Key();	// unlock the test mode registers
			lwait(2 MS);

			FOR_EACH_SITE( site )
			{
				payload[site] = treg_rd_sel;	//set readbacks to be from Test Registers not Customer Registers
			}
			serial_write( TM_R2, payload, TEST_WRITE, NULL, INITIAL_WRITE );


			////AVC21
			Read_Serialx4x16();//READ ALL ROWS
			Read_Serial( TM_R14 );//read [ee_status<6:0>]
			FOR_EACH_SITE(site)
			{
				//ee_status<6:5> 2’b00 – no error event reported
				//ee_status<6:5> 2’b01 – single error event reported
				//ee_status<6:5> 2’b10 – double error event reported
				//ee_status<4:0> - address of where the error was found
				ecc_error[site] = (part_data[site].register_readback& 0x060)>> 5;
				msLogResult(site, DSIndex+1, ecc_error[site]);
			}
	}
	
	DSIndex+=2;  
	SetSubTestNumber( SubTestNmbr[DSIndex] );


	////////////////////////////////////////////////////////
	// Erase
	////////////////////////////////////////////////////////
	// Erase the EEPROM at PreBake Probe
	if ( GetUserSwitch(GP8) ) //blind builds
	{
		FOR_EACH_SITE( site )
		{
			payload[site] = wrap_bypass | ee_en_inv;	//this sets wrap_bypass and ee_en_inv
		}
		serial_write( TM_R10, payload, TEST_WRITE, NULL, INITIAL_WRITE );

		for( i=0; i<10/*2*//*16*/; i++ )
		{
			FOR_EACH_SITE( site )
			{
				if( i==0 || i==2 || i==4 || i==6 || i==8)
					payload[site] = 0x02;	//blockmode 01
				else
					payload[site] = 0x04;	//blockmode 10
			}
			serial_write( 0x0C, payload, TEST_WRITE, NULL, INITIAL_WRITE );

			lwait(2 MS);
			
			FOR_EACH_SITE( site )
			{
				payload[site] = 0x0;	//data to program
			}
			serial_write( TM_R4, payload, TEST_WRITE, NULL, INITIAL_WRITE );

			lwait(2 MS);
		
			FOR_EACH_SITE( site )
			{
				payload[site] = 0x0;	//data to program
			}
			serial_write( TM_R5, payload, TEST_WRITE, NULL, INITIAL_WRITE );

			lwait(2 MS);

			FOR_EACH_SITE( site )
			{
				payload[site] = 0x0;	//data to program
			}
			serial_write( TM_R6, payload, TEST_WRITE, NULL, INITIAL_WRITE );

			lwait(2 MS);

			FOR_EACH_SITE( site )
			{
				payload[site] = 0x0;	//data to program
			}
			serial_write( TM_R7, payload, TEST_WRITE, NULL, INITIAL_WRITE );

			lwait(2 MS);

			FOR_EACH_SITE( site )
			{
				payload[site] = auto_wr;	//sets auto_wr
			}
			serial_write( TM_R13, payload, TEST_WRITE, NULL, INITIAL_WRITE );
			lwait(40 MS );
			FOR_EACH_SITE( site )
			{
				payload[site] = 0x000;	//clears auto_wr
			}
			serial_write( TM_R13, payload, TEST_WRITE );

		}

		FOR_EACH_SITE( site )
		{
			payload[site] = 0x00;	//blockmode individual writes
		}
		serial_write( 0x0C, payload, TEST_WRITE );
		FOR_EACH_SITE( site )
		{
			payload[site] = 0x80;	//this clears wrap_bypass and leaves ee_en_inv set
		}
		serial_write( TM_R10, payload, TEST_WRITE );
	
		////////////////////////////////////////////////////////
		// Read all address
		////////////////////////////////////////////////////////
		Read_Serialx4x16();

		FOR_EACH_SITE(site)
		{
			//for( reg=4; reg<20;reg++)	
				//msLogResult( site, DSIndex+(reg-4), part_data[site].Register_data[reg] );

			part_data[site].ee_revision			= part_data[site].Register_data[19]			& 0x000003F;

			if( part_data[site].probe_x_loc == 0 && part_data[site].probe_y_loc == 0)
			{
			part_data[site].probe_x_loc			= (part_data[site].Register_data[19]		& 0x0003FC0) >> 6;
			part_data[site].probe_y_loc			= (part_data[site].Register_data[19]		& 0x03FC000) >> 14;
			}
			part_data[site].itest				= (part_data[site].Register_data[19]		& 0x3C00000) >> 22;

			if(GetUserSwitch(GP4))
			{


				Create_UniqueID(); //This is to create a unique ID for using Datacache when testing with blind builds
				part_data[site].probe_x_loc			= part_data[site].test_minute + site;
				part_data[site].probe_y_loc			= part_data[site].test_second + site;
				part_data[site].probe_wafer_number	= part_data[site].test_hour;
				part_data[site].probe_lot_number	= part_data[site].test_datestamp;				
	
			}

		}
		DSIndex+=24;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	
		FOR_EACH_SITE(site)
		{
			msLogResult( site, DSIndex, part_data[site].probe_lot_number );
			msLogResult( site, DSIndex+1, part_data[site].probe_wafer_number );
			msLogResult( site, DSIndex+2, part_data[site].probe_x_loc );
			msLogResult( site, DSIndex+3, part_data[site].probe_y_loc );
		}
		DSIndex+=10;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		if( location == PACKAGETEST && temperature == HOT && limits!=CI_LIMITS )
		{

			FOR_EACH_SITE( site )
			{
				payload[site] = 0x20;	//this clears wrap_bypass and leaves ee_en_inv set
			}
			serial_write( TM_R10, payload, TEST_WRITE );

			/*if( cas == A891991_3 )*/
				mcurun( MCU_NOANALOG, "Load_Customer_Registers" );
			//else //A891991_5
			//	mcurun( MCU_NOANALOG, "Load_Customer_Registers_5V" );


			lwait(350 MS );	//time for 9 rows of the EEPROM to program at 30MS each (per design spec)


			FOR_EACH_SITE( site )
			{
				payload[site] = wrap_bypass | ee_en_inv;	//this sets wrap_bypass and ee_en_inv
			}
			serial_write( TM_R10, payload, TEST_WRITE, NULL, INITIAL_WRITE );

			for( i=15; i<22; i++ )	//clear registers 11 and 12 to clear out any trim on retested parts
			{
				FOR_EACH_SITE( site )
				{
					payload[site] = i<<1;	//address to program
				}
				serial_write( 0x08, payload, TEST_WRITE, NULL, INITIAL_WRITE );

				FOR_EACH_SITE( site )
				{
					payload[site] = 0x0;	//data to program
				}
				serial_write( TM_R4, payload, TEST_WRITE, NULL, INITIAL_WRITE );
			
				FOR_EACH_SITE( site )
				{
					payload[site] = 0x0;	//data to program
				}
				serial_write( TM_R5, payload, TEST_WRITE, NULL, INITIAL_WRITE );

				FOR_EACH_SITE( site )
				{
					if( i == 15 )
					{
						if( part_data[site].CAS_num == 20222 || part_data[site].CAS_num == 20226 )
							payload[site] = 0x002;	//data to program	//5.0V IO
						else
							payload[site] = 0x000;	//data to program	//3.3V IO
					}
					else
						payload[site] = 0x000;
				}
				serial_write( TM_R6, payload, TEST_WRITE, NULL, INITIAL_WRITE );

				FOR_EACH_SITE( site )
				{
					payload[site] = 0x0;	//data to program
				}
				serial_write( TM_R7, payload, TEST_WRITE, NULL, INITIAL_WRITE );

				FOR_EACH_SITE( site )
				{
					payload[site] = auto_wr;	//sets auto_wr
				}
				serial_write( TM_R13, payload, TEST_WRITE, NULL, INITIAL_WRITE );
				lwait(40 MS );
				FOR_EACH_SITE( site )
				{
					payload[site] = 0x000;	//clears auto_wr
				}
				serial_write( TM_R13, payload, TEST_WRITE );

			}

			FOR_EACH_SITE( site )
			{
				payload[site] = 0x80;	//this clears wrap_bypass and leaves ee_en_inv set
			}
			serial_write( TM_R13, payload, TEST_WRITE );
		}

	}
	else	//pass other than "first pass", so load data to arrays to store trim codes
	{	

		if( location == PACKAGETEST && temperature == HOT && limits!=CI_LIMITS )
		{
			DSIndex+=16;
			SetSubTestNumber(SubTestNmbr[DSIndex]);


			FOR_EACH_SITE( site )
			{
				payload[site] = 0x20;	//this clears wrap_bypass and leaves ee_en_inv set
			}
			serial_write( TM_R10, payload, TEST_WRITE );

			/*if( cas == A891991_3 )*/
				mcurun( MCU_NOANALOG, "Load_Customer_Registers" );
			//else //A891991_5
			//	mcurun( MCU_NOANALOG, "Load_Customer_Registers_5V" );


			lwait(350 MS );	//time for 9 rows of the EEPROM to program at 30MS each (per design spec)


			FOR_EACH_SITE( site )
			{
				payload[site] = wrap_bypass | ee_en_inv;	//this sets wrap_bypass and ee_en_inv
			}
			serial_write( TM_R10, payload, TEST_WRITE, NULL, INITIAL_WRITE );

			for( i=15; i<19; i++ )	//clear registers 11 and 12 to clear out any trim on retested parts
			{
				FOR_EACH_SITE( site )
				{
					payload[site] = i<<1;	//address to program
				}
				serial_write( 0x08, payload, TEST_WRITE, NULL, INITIAL_WRITE );

				FOR_EACH_SITE( site )
				{
					payload[site] = 0x0;	//data to program
				}
				serial_write( TM_R4, payload, TEST_WRITE, NULL, INITIAL_WRITE );
			
				FOR_EACH_SITE( site )
				{
					payload[site] = 0x0;	//data to program
				}
				serial_write( TM_R5, payload, TEST_WRITE, NULL, INITIAL_WRITE );

				FOR_EACH_SITE( site )
				{
					if( i == 15 )
					{
						if( part_data[site].CAS_num == 20222 || part_data[site].CAS_num == 20226 )
							payload[site] = 0x002;	//data to program	//5.0V IO
						else
							payload[site] = 0x000;	//data to program	//3.3V IO
					}
					else
						payload[site] = 0x000;
				}
				serial_write( TM_R6, payload, TEST_WRITE, NULL, INITIAL_WRITE );

				FOR_EACH_SITE( site )
				{
					payload[site] = 0x0;	//data to program
				}
				serial_write( TM_R7, payload, TEST_WRITE, NULL, INITIAL_WRITE );

				FOR_EACH_SITE( site )
				{
					payload[site] = auto_wr;	//sets auto_wr
				}
				serial_write( TM_R13, payload, TEST_WRITE, NULL, INITIAL_WRITE );
				lwait(40 MS );
				FOR_EACH_SITE( site )
				{
					payload[site] = 0x000;	//clears auto_wr
				}
				serial_write( TM_R13, payload, TEST_WRITE );

			}

			FOR_EACH_SITE( site )
			{
				payload[site] = 0x80;	//this clears wrap_bypass and leaves ee_en_inv set
			}
			serial_write( TM_R13, payload, TEST_WRITE );
			DSIndex+=9;
			SetSubTestNumber(SubTestNmbr[DSIndex]);

			FOR_EACH_SITE(site)
			{
				//msLogResult( site, DSIndex, part_data[site].probe_lot_number );
				//msLogResult( site, DSIndex+1, part_data[site].probe_wafer_number );
				//msLogResult( site, DSIndex+2, part_data[site].probe_x_loc );
				//msLogResult( site, DSIndex+3, part_data[site].probe_y_loc );
				//msLogResult( site, DSIndex+4, part_data[site].ee_revision );		
				//msLogResult( site, DSIndex+5, part_data[site].eepost_status );				
				msLogResult( site, DSIndex, part_data[site].CAS_num );
			}
			DSIndex+=1;
			SetSubTestNumber(SubTestNmbr[DSIndex]);

			if( cas == A891991_3_JP )
			{
				FOR_EACH_SITE( site )
				{	
					part_data[site].CAS_num			=	20225;	
					part_data[site].violvl_trim		=	0;	//3.3V Operation
					part_data[site].rov_sel_trim	=	1;	//disable OV on Reset
					part_data[site].fst_sync_trim		=	1;	//trim this option to use the metastability syncronizers on the input pins
				}
			}
			else if( cas == A891991_5_JP )
			{
				FOR_EACH_SITE( site )
				{	
					part_data[site].CAS_num			=	20222;	
					part_data[site].violvl_trim		=	1;	//5V Operation
					part_data[site].rov_sel_trim	=	1;	//disable OV on Reset
					part_data[site].fst_sync_trim		=	1;	//trim this option to use the metastability syncronizers on the input pins
				}
			}
			else if( cas == A891991_3_EV )
			{
				FOR_EACH_SITE( site )
				{	
					part_data[site].CAS_num			=	20227;	
					part_data[site].violvl_trim		=	0;	//3.3V Operation
					part_data[site].rov_sel_trim	=	1;	//disable OV on Reset
					part_data[site].fst_sync_trim		=	1;	//trim this option to use the metastability syncronizers on the input pins
				}
			}
			else if( cas == A891991_5_EV )
			{
				FOR_EACH_SITE( site )
				{	
					part_data[site].CAS_num			=	20226;	
					part_data[site].violvl_trim		=	1;	//5V Operation
					part_data[site].rov_sel_trim	=	1;	//disable OV on Reset
					part_data[site].fst_sync_trim		=	1;	//trim this option to use the metastability syncronizers on the input pins
				}
			}
		}
		else
		{
			DSIndex+=16;
			SetSubTestNumber(SubTestNmbr[DSIndex]);

			FOR_EACH_SITE(site)
			{
				part_data[site].OSC_trim			= (part_data[site].Register_data[15]		& 0x000007F);		
				part_data[site].VBG_trim			= (part_data[site].Register_data[15]		& 0x0000380) >> 7;
				part_data[site].bias_trim			= (part_data[site].Register_data[15]		& 0x0000FC00) >> 10;
				part_data[site].violvl_trim			= (part_data[site].Register_data[15]		& 0x0010000) >> 16;	//fixed value for all parts
				//part_data[site].fst_sync_trim			= (part_data[site].Register_data[11]		& 0x0020000) >> 17; //fixed value for all parts
				//part_data[site].rov_sel_trim		= (part_data[site].Register_data[15]		& 0x0400000) >> 22; //fixed value for all parts
				part_data[site].TSD_trim			= (part_data[site].Register_data[15]		& 0x00C0000) >> 18;

				part_data[site].CS1TCT_trim			= (part_data[site].Register_data[16]		& 0x000003F);
				part_data[site].CS2TCT_trim			= (part_data[site].Register_data[16]		& 0x0000FC0) >> 6;
				part_data[site].CS3TCT_trim			= (part_data[site].Register_data[16]		& 0x003F000) >> 12;
				
				//part_data[site].ee_revision			= part_data[site].Register_data[19]			& 0x000003F;
				//part_data[site].probe_x_loc			= (part_data[site].Register_data[19]		& 0x0003FC0) >> 6;
				//part_data[site].probe_y_loc			= (part_data[site].Register_data[19]		& 0x03FC000) >> 14;
				//part_data[site].itest				= (part_data[site].Register_data[19]		& 0x3C00000) >> 22;

				//part_data[site].probe_wafer_number	= part_data[site].Register_data[20]			& 0x000003F;
				//part_data[site].probe_lot_number	= (part_data[site].Register_data[20]		& 0x03FFFC0) >> 6;
				//part_data[site].ptest				= (part_data[site].Register_data[20]		& 0x3C00000) >> 22;

				//part_data[site].eepost_status		= (part_data[site].Register_data[21]		& 0x0000380) >> 7;//DO NOT USE
				part_data[site].CAS_num				= (part_data[site].Register_data[21]		& 0x3FFFC00) >> 10;

				msLogResult( site, DSIndex, part_data[site].VBG_trim );
				msLogResult( site, DSIndex+1, part_data[site].OSC_trim );
				msLogResult( site, DSIndex+2, part_data[site].TSD_trim );
				msLogResult( site, DSIndex+3, part_data[site].fst_sync_trim );
				msLogResult( site, DSIndex+4, part_data[site].CS1TCT_trim );
				msLogResult( site, DSIndex+5, part_data[site].CS2TCT_trim );
				msLogResult( site, DSIndex+6, part_data[site].CS3TCT_trim );
				msLogResult( site, DSIndex+7, part_data[site].rov_sel_trim );
				msLogResult( site, DSIndex+8, part_data[site].violvl_trim );
				if( !AVC_test_bypass )
					msLogResult( site, DSIndex+9, part_data[site].CAS_num );

			}
			DSIndex+=10;
			SetSubTestNumber(SubTestNmbr[DSIndex]);

			if( cas == A891991_3_JP )
			{
				FOR_EACH_SITE( site )
				{	
					part_data[site].CAS_num			=	20225;	
					part_data[site].violvl_trim		=	0;	//3.3V Operation
					part_data[site].rov_sel_trim	=	1;	//disable OV on Reset
					part_data[site].fst_sync_trim		=	1;	//trim this option to use the metastability syncronizers on the input pins
				}
			}
			else if( cas == A891991_5_JP )
			{
				FOR_EACH_SITE( site )
				{	
					part_data[site].CAS_num			=	20222;	
					part_data[site].violvl_trim		=	1;	//5V Operation
					part_data[site].rov_sel_trim	=	1;	//disable OV on Reset
					part_data[site].fst_sync_trim		=	1;	//trim this option to use the metastability syncronizers on the input pins
				}
			}
			else if( cas == A891991_3_EV )
			{
				FOR_EACH_SITE( site )
				{	
					part_data[site].CAS_num			=	20227;	
					part_data[site].violvl_trim		=	0;	//3.3V Operation
					part_data[site].rov_sel_trim	=	1;	//disable OV on Reset
					part_data[site].fst_sync_trim		=	1;	//trim this option to use the metastability syncronizers on the input pins
				}
			}
			else if( cas == A891991_5_EV )
			{
				FOR_EACH_SITE( site )
				{	
					part_data[site].CAS_num			=	20226;	
					part_data[site].violvl_trim		=	1;	//5V Operation
					part_data[site].rov_sel_trim	=	1;	//disable OV on Reset
					part_data[site].fst_sync_trim		=	1;	//trim this option to use the metastability syncronizers on the input pins
				}
			}

		}
	}
	FOR_EACH_SITE( site )
	{
		sprintf( part_data[site].probe_lot_full, "%i", part_data[site].probe_lot_number  );
	}

	if( location != PROBETEST )
	{
		vbb = VBB_EEPROM;

		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "- ------ 0", 5.0, DIG_LO, MS_ALL );	// Wake 
		sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, 0.0, SP_100V, SP_100MA );
		lwait(1 MS );
		sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );
		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "- ------ 1", 5.0, DIG_LO, MS_ALL );	// Wake 

		FOR_EACH_SITE( site )
		{
			payload[site] = VRG_8V | VPT_PHASE_DEFAULT /*| VIO_setting*/;	//set VIO to CAS level
		}
		serial_write( CONFIG_6, payload, CUSTOMER_WRITE, MCU_NOANALOG, INITIAL_WRITE );

		Read_Serial( STATUS );
		Read_Serial( STATUS );	//need to read twice

		FOR_EACH_SITE( site )
		{
			error[site] = (part_data[site].register_readback & 0x0800); //EE bit of Status Register
			msLogResult( site, DSIndex, error[site] );
		}
		//DSIndex++;
	}

	DSIndex+=1;
	SetSubTestNumber(SubTestNmbr[DSIndex]);	

	if( location == PACKAGETEST)
	{
		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL ); 
		lwait(2 MS);
		dpinforce("DP13_GHX", "-", 2.5, DIG_LO, MS_ALL );
	}
	else if(location == PROBETEST)
	{
		apu12set( APU0_RESET_CS1O_GP, APU12_FV, 0, APU12_10V, APU12_1MA); //Use APU to wake device
		apu12set( APU0_RESET_CS1O_GP, APU12_OFF, 0, APU12_10V, APU12_1MA); //Use APU to wake device
		dpinforce("DP12_RST", "-", 1.5, DIG_LO, MS_ALL );
	}


	//dpinforce("DP15_CSAMP_SDO2", "-", 2.5, 0.0, MS_ALL );	//with 4x buffer, this brings CS1x to 10V for TM
	
	

	lwait(1 MS );
	apu12set( APU_CSxP_GP , APU_OFF, 0.0, APU_10V, APU_1MA, PIN_TO_VI );
	apu12set( APU_CSxM_GP , APU_OFF, 0.0, APU_10V, APU_1MA, PIN_TO_VI );

	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 30, SP_100V, SP_100MA, 2 );
	lwait(2 MS);
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 20, SP_100V, SP_100MA, 2 );
	lwait(2 MS);
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 10, SP_100V, SP_100MA, 2 );
	lwait(2 MS);
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, 0, SP_100V, SP_100MA, 2 );
	lwait(3 MS);
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_OFF, 0, SP_100V, SP_100MA, 2 );
	lwait(1 MS);

	if( location == PACKAGETEST )
	{
		cbitopen(	C26_BUFFER_OUTPUT_MUX, 
					C28_20X_DIVIDER_to_P_or_BYPASSED,
					C36_BUFFER_OUTPUT_MUX );

		cbitopen( C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL );
		lwait(3 MS);
		gpropenk( GPK17_DPU13_SAL_COMP );

		cbitopen(	C10_CSxM_to_AGND_or_APU);
		lwait(3 MS);

	}
    cbitopen(	C10_CSxM_to_AGND_or_APU,
				C4_APU_to_SDO_or_CS3P,
				C0_APU_to_DIAG_or_CS1P,
				C35_APU_to_SAL_or_CS2P,
				C39_APU_to_SCL_or_CS3M,
				C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER ); 
	cbitclose(	C31_AMP_INPUTS_to_GND_DIV_or_APU );
	lwait(3 MS);

	dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ)) );	
	lwait(3 MS);

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC
int	lot_letters_to_int( char letter[] )
{
	unsigned int temp;

	if( (int)letter[0] > 64 && (int)letter[0] < 91 )
		temp = (int)letter[0] - 65; //subtract ASCII Code for "A" (65) from the value if its a capital letter
	else if ((int)letter[0] > 96 && (int)letter[0] < 123 )
		temp = (int)letter[0] - 97; //subtract ASCII Code for "a" (97) from the value if its not a capital letter
	else
		temp = 126; //error code

	return( temp );
}