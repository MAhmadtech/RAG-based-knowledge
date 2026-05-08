 #include	"includes.h"

// Test Function: EEPROM_Program_values
ETS_PRGFLOW_FUNC EEPROM_Program_values( int DSIndex, LPCTSTR TestLabel )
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

	//RESULTS_STR	VPP_voltage[NUM_SITES];
	int		i, site, write_map[32], level, reg;
	unsigned long int	data_customer[32];
	unsigned long int	data_test[NUM_SITES][8];
	//unsigned long int	data[NUM_SITES];
	//unsigned long int	lower[NUM_SITES], upper[NUM_SITES];
	//unsigned long int	result[NUM_SITES];
	unsigned long int	error[NUM_SITES];
	unsigned long int	MSB_MARGIN, LSB_MARGIN, MARGINHI_MSB[NUM_SITES][23], MARGINHI_LSB[NUM_SITES][23], MARGINLO_MSB[NUM_SITES][23], MARGINLO_LSB[NUM_SITES][23];
	double vbb;

	cbitclose(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );

	cbitclose(	C31_AMP_INPUTS_to_GND_DIV_or_APU,
				C0_APU_to_DIAG_or_CS1P,
				C51_QMS_MUX,
				C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER,
				C4_APU_to_SDO_or_CS3P,
				//C26_BUFFER_OUTPUT_MUX,
				//C36_BUFFER_OUTPUT_MUX,
				C28_20X_DIVIDER_to_P_or_BYPASSED,
				44 ); 
	lwait(3 MS);

	gprclosek(	17 );
 	lwait(3 MS );

	vbb = VBB_EEPROM;
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );
	
	dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_5MHZ)) );		//run at 5MHz rather than 10MHz to prevent EEPROM readback issues
	lwait(3 MS);

	if(location == PACKAGETEST)
	{
		cbitclose( C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL );
		gprclosek( GPK17_DPU13_SAL_COMP );
		lwait(3 MS);
		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "- ------ 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
		dpinforce("DP13_GHX", "1", 2.5, DIG_LO, MS_ALL );
	}
	else if(location == PROBETEST)
	{
		apu12set( APU0_RESET_CS1O_GP, APU12_FV, 3.3, APU12_10V, APU12_1MA); //Use APU to wake device
		dpinforce("DP12_RST", "1", 1.5, DIG_LO, MS_ALL );
	}
	lwait(3 MS);


	////////////////////////////////////////////////////////
	// Write Customer Data first
	////////////////////////////////////////////////////////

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
	serial_write( TM_R2, payload, TEST_WRITE );

	//AVC31 Read All Rows
	Read_Serialx4x16();

	//Datalog all rows
	for( reg=0; reg<23;reg++)	
	{
		FOR_EACH_SITE(site)
		{
			msLogResult( site, DSIndex+(reg), (part_data[site].Register_data[reg]&0xFFFF0000)>>16 );			
			msLogResult( site, DSIndex+(reg)+1, part_data[site].Register_data[reg]&0xFFFF );
		}
		DSIndex++;
	}
	DSIndex+=23;
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	//AVC
	//Read_Serialx4x16();
	//FOR_EACH_SITE(site)
	//{	
	//	part_data[site].ee_revision			= part_data[site].Register_data[19]			& 0x000003F;
	//	part_data[site].itest				= (part_data[site].Register_data[19]		& 0x3C00000) >> 22;
	//	part_data[site].ptest				= (part_data[site].Register_data[20]		& 0x3C00000) >> 22;
	//	part_data[site].etest				= (part_data[site].Register_data[22]		& 0x00000FF);
	//	part_data[site].eepost_status		= (part_data[site].Register_data[21]		& 0x0000380) >> 7;
	//	part_data[site].CAS_num				= (part_data[site].Register_data[21]		& 0x3FFFC00) >> 10;

	////Datalog Metadata
	//	msLogResult( site, DSIndex, part_data[site].probe_lot_number );
	//	msLogResult( site, DSIndex+1, part_data[site].ee_revision );
	//	msLogResult( site, DSIndex+2, part_data[site].itest );
	//	msLogResult( site, DSIndex+3, part_data[site].CAS_num );
	//	msLogResult( site, DSIndex+4, part_data[site].ptest );
	//	msLogResult( site, DSIndex+5, part_data[site].etest );
	//	msLogResult( site, DSIndex+6, part_data[site].probe_wafer_number );
	//	msLogResult( site, DSIndex+7, part_data[site].probe_x_loc );
	//	msLogResult( site, DSIndex+8, part_data[site].probe_y_loc );
	//}
	//DSIndex+=8;
	//SetSubTestNumber(SubTestNmbr[DSIndex]);
	//if(fastBin()) return( msSiteStat( MS_ALL ) );


	FOR_EACH_SITE( site )
	{
		payload[site] = 0x20;	//this clears wrap_bypass and leaves ee_en_inv set
	}
	serial_write( TM_R10, payload, TEST_WRITE );

	if( limits == FT_LIMITS)
	{
		FOR_EACH_SITE(site)
		{
			if( part_data[site].itest < 15 )
			{
				part_data[site].itest++;
			}
		}
	}
	if( limits == FT_LIMITS)
	{
		FOR_EACH_SITE( site )
		{
			if(temperature==HOT){
				part_data[site].ptest = 9;
			}
			else if(temperature==ROOM){
				part_data[site].ptest = 13;
			}

			part_data[site].etest = 1;
		}
	}

	FOR_EACH_SITE( site )
	{
		//This data is harcoded into the Vector
		data_customer[0]	= 0x03F;	//config 0
		data_customer[1]	= 0x02F;	//config 1
		data_customer[2]	= 0x010;	//config 2
		data_customer[3]	= 0x018;	//config 3
		data_customer[4]	= 0x018;	//config 4
		data_customer[5]	= 0x008;	//config 5
		
		/*if( cas == A891991_3 )*/
		//if( temperature == HOT )
			data_customer[6]	= 0x0a0;	//config 6
		//else if (temperature == ROOM)
		//	data_customer[6]	= 0x000;
		//else //4918_5
		//	data_customer[6]	= 0x0E0;	//config 6

		data_customer[7]	= 0x0;		//			- Does Not Exist on 4918
		//if ( temperature = HOT )
			data_customer[8]	= 0x0000;
		//else if ( temperature = ROOM )
		//	data_customer[8]	= 0x0080;		//config 8
		data_customer[9]	= 0x0;		//config 9
		data_customer[10]	= 0x0;		//config 10
		data_customer[11]	= 0x0;		//config 11
		data_customer[12]	= 0x0;		//config 12
		data_customer[13]	= 0x0;		//config 13
		data_customer[14]	= 0x00F;	//config 14
		data_customer[15]	= 0x092;	//config 15
		data_customer[16]	= 0x0;		//			- Does Not Exist on 4918
		data_customer[17]	= 0x0;		//			- Does Not Exist on 4918
		data_customer[18]	= 0x18F;	//Stop on Fault 0
		data_customer[19]	= 0x17F;	//Stop on Fault 1
		data_customer[20]	= 0x000;	//verify 0
		data_customer[21]	= 0x0;	//verify 1	
		data_customer[22]	= 0x000;	//verify 2
		data_customer[23]	= 0x0;		//Verify result 0 read only
		data_customer[24]	= 0x0;		//Verify result 1 read only
		data_customer[25]	= 0x000;	//Mask 0
		data_customer[26]	= 0x000;	//Mask 1
		data_customer[27]	= 0x000;	//Mask 2
		data_customer[28]	= 0x0;		//DIAG 0 read only
		data_customer[29]	= 0x0;		//DIAG 1 read only
		data_customer[30]	= 0x0;		//DIAG 2 read only
		data_customer[31]	= 0x0;		//Control 

		write_map[0]	= 1;	//config 0
		write_map[1]	= 1;	//config 1
		write_map[2]	= 1;	//config 2
		write_map[3]	= 1;	//config 3
		write_map[4]	= 1;	//config 4
		write_map[5]	= 1;	//config 5
		write_map[6]	= 1;	//config 6
		write_map[7]	= 0;	//			- Does Not Exist on 4918
		write_map[8]	= 1;	//config 8
		write_map[9]	= 1;	//config 9
		write_map[10]	= 1;	//config 10
		write_map[11]	= 1;	//config 11
		write_map[12]	= 1;	//config 12
		write_map[13]	= 1;	//config 13
		write_map[14]	= 1;	//config 14
		write_map[15]	= 1;	//config 15
		write_map[16]	= 0;	//			- Does Not Exist on 4918
		write_map[17]	= 0;	//			- Does Not Exist on 4918
		write_map[18]	= 1;	//Stop on Fault 0
		write_map[19]	= 1;	//Stop on Fault 1
		write_map[20]	= 1;	//verify 0
		write_map[21]	= 1;	//verify 1	
		write_map[22]	= 1;	//verify 2
		write_map[23]	= 0;	//Verify result 0 read only
		write_map[24]	= 0;	//Verify result 1 read only
		write_map[25]	= 1;	//Mask 0
		write_map[26]	= 1;	//Mask 1
		write_map[27]	= 1;	//Mask 2
		write_map[28]	= 0;	//DIAG 0 read only
		write_map[29]	= 0;	//DIAG 1 read only
		write_map[30]	= 0;	//DIAG 2 read only
		write_map[31]	= 1;	//Control 

		//Trim Registers
		//Reg 15				tocp_clk_divider								rov_sel									ee_cp_freq									tsd									fst_sync								violvl									bias								VBG									OSC
		data_test[site][0] =	part_data[site].tocp_clk_divider_trim<<23	|	part_data[site].rov_sel_trim<<22	|	part_data[site].ee_cp_freq_trim<<20		|	part_data[site].TSD_trim<<18	|	part_data[site].fst_sync_trim<<17	|	part_data[site].violvl_trim<<16		|	part_data[site].bias_trim<<10	|	part_data[site].VBG_trim<<7		|	part_data[site].OSC_trim;
	
		//Reg 16				CS3TCT									CS1TCT								CS1TCT
		data_test[site][1] =	part_data[site].CS3TCT_trim<<12		|	part_data[site].CS2TCT_trim<<6	|	part_data[site].CS1TCT_trim;

		//Reg 17				vdstlc									vdsthc									vdstlb									vdsthb									vdstla									vdstha
		data_test[site][2] =	part_data[site].vdstlc_trim<<20		|	part_data[site].vdsthc_trim<<16		|	part_data[site].vdstlb_trim<<12		|	part_data[site].vdsthb_trim<<8		|	part_data[site].vdstla_trim<<4		|	part_data[site].vdstha_trim;
		
		//Reg 18				pulse
		data_test[site][3] =	part_data[site].pulse_trim;

		// The following follows the (now) current format (as of 8/2/17) for MFG data except the address of the locations

		//Reg 19				Binary Count of Test exexutions			Probe Y Location							Probe X Location					EEPROM revision
		data_test[site][4] =	part_data[site].itest<<22			|	part_data[site].probe_y_loc<<14			|	part_data[site].probe_x_loc<<6	|	part_data[site].ee_revision;
		
		//Reg 20				Last Test Pass							3rd to 7th digit of Lot Number				Wafer Number
		data_test[site][5] =	part_data[site].ptest<<22			|	part_data[site].probe_lot_number<<6		|	part_data[site].probe_wafer_number;

		//Reg 21				CAS Number								Post Bake Status
		data_test[site][6] =	part_data[site].CAS_num<<10			|	part_data[site].eepost_status<<7;	//Note positions [6:0] are spare in this register

		//Reg 22
		data_test[site][7] =	part_data[site].etest;
	}

	if( (location==PACKAGETEST	&& (temperature==HOT || temperature == ROOM) && limits==FT_LIMITS) ||
		(location == PROBETEST) ||
		force_trim_pass )
	{
		
		/////*if( cas == A891991_3 )*/
		////	mcurun( MCU_NOANALOG, "Load_Customer_Registers" );
		//////else //A891991_5
		//////	mcurun( MCU_NOANALOG, "Load_Customer_Registers_5V" );


		////lwait(350 MS );	//time for 9 rows of the EEPROM to program at 30MS each (per design spec)
 
		////////////////////////////////////////////////////////
		// Write Trim Data
		////////////////////////////////////////////////////////

		FOR_EACH_SITE( site )
		{
			payload[site] = wrap_bypass | ee_en_inv;	//this sets wrap_bypass and ee_en_inv
		}
		serial_write( TM_R10, payload, TEST_WRITE );

		for( i=15; i<23; i++ )
		{
			FOR_EACH_SITE( site )
			{
				payload[site] = i<<1;	//address to program
			}
			serial_write( TM_R8, payload, TEST_WRITE );

			FOR_EACH_SITE( site )
			{
				payload[site] = (data_test[site][i-15] & 0x000000FF)<<1;	//data to program
			}
			serial_write( TM_R4, payload, TEST_WRITE );
		
			FOR_EACH_SITE( site )
			{
				payload[site] = ((data_test[site][i-15] & 0x0000FF00)>>8)<<1;	//data to program
			}
			serial_write( TM_R5, payload, TEST_WRITE );

			FOR_EACH_SITE( site )
			{
				payload[site] = ((data_test[site][i-15] & 0x00FF0000)>>16)<<1;	//data to program
			}
			serial_write( TM_R6, payload, TEST_WRITE );

			FOR_EACH_SITE( site )
			{
				payload[site] = ((data_test[site][i-15] & 0x03000000)>>24)<<1;	//data to program
			}
			serial_write( TM_R7, payload, TEST_WRITE );


			//if( i==11 && location != PROBETEST )
			//{
			//	FOR_EACH_SITE( site )
			//	{
			//		payload[site] = SAL_TMUX_OE;	//Enable the TMUX on SAL		
			//	}
			//	serial_write( TM_R30, payload, TEST_WRITE );

			//	FOR_EACH_SITE( site )
			//	{
			//		payload[site] = MUX_EEPROM_VPP;	
			//	}
			//	serial_write( TM_R27, payload, TEST_WRITE );

			//	qmsset		( QMS0_GP, QMS_2V, QMS_4MHZ );
			//	qmsadcmode	( QMS0_GP, QMS_ADC12 );
			//	mcuconnect	( MCU_CH0, "GROUP%d", QMS0_GP );

			//}

			FOR_EACH_SITE( site )
			{
				payload[site] = auto_wr;	//sets auto_wr
			}

			if( i==15)
				serial_write( TM_R13, payload, TEST_WRITE, VPP_SEQ );
			else
				serial_write( TM_R13, payload, TEST_WRITE, VPP_SEQ );	
			lwait(40 MS );	
		

			//if( i==11 && location != PROBETEST )
			//{
			//	FOR_EACH_SITE( site )
			//	{
			//		payload[site] = 0;	
			//	}
			//	serial_write( TM_R27, payload, TEST_WRITE );

			//	qmsset		( QMS0_GP, QMS_OFF, QMS_4MHZ );
			//	qmsadcmode	( QMS0_GP, QMS_ADC_OFF );
			//	mcuconnect	( MCU_CHLOFF, "GROUP%d", QMS0_GP );

			//	namearray( "VPP", NAMEARRAY_QMS_DSP, QMS0_GP, 1 );	//only captured 5 points in the middle of the first HV pulse

			//	dspaverage( "VPP", 1, 5 );
			//	groupgetresults( VPP_voltage, NUM_SITES);
			//	msScaleDataAll( 17, VPP_voltage, NUM_SITES );	//scale by divider on die
			//	msLogResultAll( DSIndex++, VPP_voltage );

			//}
			//else if( i== 13 && location == PROBETEST )
			//{
			if( i == 15 )
			{
				//DSIndex++;
				//SetSubTestNumber(SubTestNmbr[DSIndex]);
			}
			/*}*/

			FOR_EACH_SITE( site )
			{
				payload[site] = 0x000;	//clears auto_wr
			}
			serial_write( TM_R13, payload, TEST_WRITE );
			
		}
	 
		FOR_EACH_SITE( site )
		{
			payload[site] = 0x20;	//this clears wrap_bypass and leaves ee_en_inv set
		}
		serial_write( TM_R10, payload, TEST_WRITE );
	}
	else
	{
		//DSIndex++;
		//SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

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
	
	//AVC31
	Read_Serialx4x16();
	FOR_EACH_SITE(site)
	{	
		part_data[site].ee_revision			= part_data[site].Register_data[19]			& 0x000003F;
		part_data[site].itest				= (part_data[site].Register_data[19]		& 0x3C00000) >> 22;
		part_data[site].ptest				= (part_data[site].Register_data[20]		& 0x3C00000) >> 22;
		part_data[site].etest				= (part_data[site].Register_data[22]		& 0x00000FF);
		part_data[site].eepost_status		= (part_data[site].Register_data[21]		& 0x0000380) >> 7;
		part_data[site].CAS_num				= (part_data[site].Register_data[21]		& 0x3FFFC00) >> 10;

		//Datalog Metadata
		if( !AVC_test_bypass )
		{
			msLogResult( site, DSIndex, part_data[site].probe_lot_number );
			msLogResult( site, DSIndex+1, part_data[site].ee_revision );
			msLogResult( site, DSIndex+2, part_data[site].itest );
			msLogResult( site, DSIndex+3, part_data[site].CAS_num );
			msLogResult( site, DSIndex+4, part_data[site].ptest );
			msLogResult( site, DSIndex+5, part_data[site].etest );
			msLogResult( site, DSIndex+6, part_data[site].probe_wafer_number );
			msLogResult( site, DSIndex+7, part_data[site].probe_x_loc );
			msLogResult( site, DSIndex+8, part_data[site].probe_y_loc );
		}
	}
	DSIndex+=9;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//Datalog Trim Register
	FOR_EACH_SITE(site)
	{
		part_data[site].OSC_trim			= (part_data[site].Register_data[15]		& 0x000007F);		
		part_data[site].VBG_trim			= (part_data[site].Register_data[15]		& 0x0000380) >> 7;
		part_data[site].bias_trim			= (part_data[site].Register_data[15]		& 0x0000FC00) >> 10;
		part_data[site].violvl_trim			= (part_data[site].Register_data[15]		& 0x0010000) >> 16;	//fixed value for all parts
		part_data[site].fst_sync_trim			= (part_data[site].Register_data[11]		& 0x0020000) >> 17; //fixed value for all parts
		part_data[site].rov_sel_trim		= (part_data[site].Register_data[15]		& 0x0400000) >> 22; //fixed value for all parts
		part_data[site].TSD_trim			= (part_data[site].Register_data[15]		& 0x00C0000) >> 18;

		part_data[site].CS1TCT_trim			= (part_data[site].Register_data[16]		& 0x000003F);
		part_data[site].CS2TCT_trim			= (part_data[site].Register_data[16]		& 0x0000FC0) >> 6;
		part_data[site].CS3TCT_trim			= (part_data[site].Register_data[16]		& 0x003F000) >> 12;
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
	}

	DSIndex+=9;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	//Datalog Defaults
	FOR_EACH_SITE(site)
	{
		msLogResult( site, DSIndex, part_data[site].Register_data[4] & 0x00001FF );			//CONFIG 0
		msLogResult( site, DSIndex+1, (part_data[site].Register_data[4]& 0x003FE00) >> 9 );	//CONFIG 1
		msLogResult( site, DSIndex+2, part_data[site].Register_data[5] & 0x00001FF );		//CONFIG 2
		msLogResult( site, DSIndex+3, (part_data[site].Register_data[5]& 0x003FE00) >> 9 );	//CONFIG 3
		msLogResult( site, DSIndex+4, part_data[site].Register_data[6] & 0x00001FF );		//CONFIG 4
		msLogResult( site, DSIndex+5, (part_data[site].Register_data[6]& 0x003FE00) >> 9 );	//CONFIG 5
		msLogResult( site, DSIndex+6, part_data[site].Register_data[7] & 0x00001FF );		//CONFIG 6
		msLogResult( site, DSIndex+7, (part_data[site].Register_data[7]& 0x003FE00) >> 9 );	//CONFIG 8
		msLogResult( site, DSIndex+8, part_data[site].Register_data[8] & 0x00001FF );		//CONFIG 9
		msLogResult( site, DSIndex+9, (part_data[site].Register_data[8]& 0x003FE00) >> 9 );	//CONFIG 10
		msLogResult( site, DSIndex+10, part_data[site].Register_data[9] & 0x00001FF );		//CONFIG 11
		msLogResult( site, DSIndex+11, (part_data[site].Register_data[9]& 0x003FE00) >> 9 );	//CONFIG 12
		msLogResult( site, DSIndex+12, part_data[site].Register_data[10] & 0x00001FF );		//CONFIG 13
		msLogResult( site, DSIndex+13, (part_data[site].Register_data[10]& 0x003FE00) >> 9 );//CONFIG 14
		msLogResult( site, DSIndex+14, part_data[site].Register_data[11] & 0x00001FF );		//CONFIG 15
		msLogResult( site, DSIndex+15, (part_data[site].Register_data[11]& 0x003FE00) >> 9 );//CONFIG 18
		msLogResult( site, DSIndex+16, part_data[site].Register_data[12] & 0x00001FF );		//CONFIG 19
		msLogResult( site, DSIndex+17, (part_data[site].Register_data[12]& 0x003FE00) >> 9 );//MASK 0
		msLogResult( site, DSIndex+18, part_data[site].Register_data[13] & 0x00001FF );		//MASK 1
		msLogResult( site, DSIndex+19, (part_data[site].Register_data[13]& 0x003FE00) >> 9 );//MASK 2
		msLogResult( site, DSIndex+20, part_data[site].Register_data[14] & 0x00001FF );		//CONTROL
	}

	DSIndex+=21;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	////////////////////////////////////////////////////////
	// Read all address
	////////////////////////////////////////////////////////
	//AVC32 Margin Reads
	FOR_EACH_SITE( site )
	{
		payload[site] = treg_rd_sel;	//set readbacks to be from Test Registers not Customer Registers
	}
	serial_write( TM_R2, payload, TEST_WRITE );
	
	for( level = 0; level<2; level++ )
	{
		FOR_EACH_SITE( site )
		{
			if( level == 0 )
				payload[site] = vread_0;	
			else
				payload[site] = vread_1;	
		}
		serial_write( TM_R12, payload, TEST_WRITE );
		//lwait(1 MS );
		lwait(3 MS );

		Read_Serialx4x16( );
		
		FOR_EACH_SITE(site)
		{
			for( reg=4; reg<23;reg++)
			{
				if( level == 0 ){
					//part_data[site].Register_data_compare[reg] = part_data[site].Register_data[reg]; //preserve old data for compare later
					MSB_MARGIN = (part_data[site].Register_data[reg]&0xFFFF0000)>>16;
					LSB_MARGIN = part_data[site].Register_data[reg]&0xFFFF;
					MARGINLO_MSB[site][reg] = MSB_MARGIN;
					MARGINLO_LSB[site][reg] = LSB_MARGIN;

				//msLogResult( site, DSIndex+(reg)*2, (part_data[site].Register_data[reg]&0xFFFF0000)>>16 );//MSB
				//msLogResult( site, DSIndex+(reg)*2+1,  part_data[site].Register_data[reg]&0xFFFF );//LSB

				}
				else{
					MSB_MARGIN = (part_data[site].Register_data[reg]&0xFFFF0000)>>16;
					LSB_MARGIN = part_data[site].Register_data[reg]&0xFFFF;
					MARGINHI_MSB[site][reg] = MSB_MARGIN;
					MARGINHI_LSB[site][reg] = LSB_MARGIN;

				//msLogResult( site, DSIndex+(reg)*2, (part_data[site].Register_data[reg]&0xFFFF0000)>>16 );//MSB
				//msLogResult( site, DSIndex+(reg)*2+1,  part_data[site].Register_data[reg]&0xFFFF );//LSB

				}
				//msLogResult( site, DSIndex+(reg-4)*2, part_data[site].Register_data[reg]  );
				//msLogResult( site, DSIndex+(reg-4)*2+1, (part_data[site].Register_data[reg] & 0x03FFFFFF) );

			}
		}
	}

	//Datalog Margin Low
	for( i=4; i<23; i++ )
	{
			FOR_EACH_SITE( site )
			{
				msLogResult( site, DSIndex+(i-4), MARGINLO_MSB[site][i]);
				msLogResult( site, DSIndex+(i-4)+1,	MARGINLO_LSB[site][i]);
			}
		DSIndex++;
	}
	DSIndex+=19;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	

	//Datalog Margin High
	for( i=4; i<23; i++ )
	{
			FOR_EACH_SITE( site )
			{
				msLogResult( site, DSIndex+(i-4),MARGINHI_MSB[site][i]);
				msLogResult( site, DSIndex+(i-4)+1,	MARGINHI_LSB[site][i]);
			}
		DSIndex++;
	}
	DSIndex+=19;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	

	
	FOR_EACH_SITE( site )
	{
		payload[site] = 0x0000; //tm_gvs3
	}
	serial_write( TM_R30, payload, TEST_WRITE );
	lwait(3 MS );

	for( i=4; i<23; i++ )
	{
		//FOR_EACH_SITE(site)
		//{				//	Margin Low								Margin High
		//	//data[site] = part_data[site].Register_data_compare[i] ^ part_data[site].Register_data[i]; //XOR the two
		//	
		//	msLogResult( site, DSIndex, data[site] );
		//}
		//DSIndex++;

			FOR_EACH_SITE( site )
			{
				msLogResult( site, DSIndex+(i-4),		MARGINHI_MSB[site][i] ^ MARGINLO_MSB[site][i]	);//Compare Margin Lo and Hi MSB
				msLogResult( site, DSIndex+(i-4)+1,	MARGINHI_LSB[site][i] ^ MARGINLO_LSB[site][i]	);//Compare Margin Lo and Hi LSB
			}
		DSIndex++;
	}
	DSIndex+=19;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if(fastBin()) return( msSiteStat( MS_ALL ) );


	//if( !(location == PROBETEST && probe_pass==PREBAKE) )	//everywhere but prebake
	//{
	//	for( i=4; i<20; i++ )
	//	{
	//		FOR_EACH_SITE(site)
	//		{
	//			switch(i)
	//			{
	//				case 4:
	//					lower[site] = data_customer[0];	//config 0
	//					upper[site] = data_customer[1]; //config 1
	//				break;

	//				case 5:
	//					lower[site] = data_customer[2];	//config 2
	//					upper[site] = data_customer[3]; //config 3
	//				break;

	//				case 6:
	//					lower[site] = data_customer[4];	//config 4
	//					upper[site] = data_customer[5]; //config 5
	//				break;

	//				case 7:
	//					lower[site] = data_customer[6];	//config 6
	//					upper[site] = data_customer[8];	//Config 8
	//				break;
	//			
	//				case 8:
	//					lower[site] = data_customer[9];	//config 9
	//					upper[site] = data_customer[10]; //config 10
	//				break;
	//					
	//				case 9:
	//					lower[site] = data_customer[11];	//config 11
	//					upper[site] = data_customer[12];	//config 12
	//				break;
	//					
	//				case 10:
	//					lower[site] = data_customer[13];	//config 13
	//					upper[site] = data_customer[14];	//config 14
	//				break;
	//				
	//				case 11:
	//					lower[site] = data_customer[15];	//config 14
	//					upper[site] = data_customer[18];	//Stop on Fault 0
	//				break;
	//			
	//				case 12:
	//					lower[site] = data_customer[19];	//Stop on Fault 1
	//					upper[site] = data_customer[25];	//Mask 0
	//				break;
	//				
	//				case 13:
	//					lower[site] = data_customer[26];	//Mask 1
	//					upper[site] = data_customer[27];	//Mask 2
	//				break;

	//				case 14:
	//					lower[site] = data_customer[31];	//Control
	//					upper[site] = 0x0;
	//				break;

	//				case 15:
	//					lower[site] = data_test[site][0];	
	//					upper[site] = 0x0; 
	//				break;

	//				case 16:
	//					lower[site] = data_test[site][1];	
	//					upper[site] = 0x0; 
	//				break;

	//				case 17:
	//					lower[site] = data_test[site][2];	
	//					upper[site] = 0x0; 
	//				break;

	//				case 18:
	//					lower[site] = data_test[site][3];	
	//					upper[site] = 0x0; 
	//				break;
	//				
	//				case 19:
	//					lower[site] = data_test[site][4];
	//					upper[site] = 0x0; 
	//				break;
	//			}

	//			if ( i>14 )
	//			{
	//				result[site]  =  (part_data[site].Register_data[i] & 0x3FFFFFF)^lower[site];
	//			}
	//			else
	//			{
	//				result[site]  =  (part_data[site].Register_data[i] & 0x00001FF)^lower[site];
	//				result[site] |= ((part_data[site].Register_data[i] & 0x003FE00)>>9)^upper[site];
	//				result[site] |= ((part_data[site].Register_data[i] & 0x3FC0000)>>18)^0x00;
	//			}

	//			msLogResult( site, DSIndex+(i-4), result[site] );
	//		}
	//				
	//	}
	//	if(fastBin()) return( msSiteStat( MS_ALL ) );
	//}
	//DSIndex+=16;
	
	FOR_EACH_SITE( site )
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
		
		part_data[site].ee_revision			= part_data[site].Register_data[19]			& 0x000003F;
		part_data[site].probe_x_loc			= (part_data[site].Register_data[19]		& 0x0003FC0) >> 6;
		part_data[site].probe_y_loc			= (part_data[site].Register_data[19]		& 0x03FC000) >> 14;
		part_data[site].itest				= (part_data[site].Register_data[19]		& 0x3C00000) >> 22;

		part_data[site].probe_wafer_number	= part_data[site].Register_data[20]			& 0x000003F;
		part_data[site].probe_lot_number	= (part_data[site].Register_data[20]		& 0x03FFFC0) >> 6;
		part_data[site].ptest				= (part_data[site].Register_data[20]		& 0x3C00000) >> 22;

		part_data[site].eepost_status		= (part_data[site].Register_data[21]		& 0x0000380) >> 7;
		part_data[site].CAS_num				= (part_data[site].Register_data[21]		& 0x3FFFC00) >> 10;
	
	}

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL );	// Wake 

	vbb = 0.0;
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA, 2 );

	lwait(1 MS );

	vbb = VBB_EEPROM;
	sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA, 2 );
	lwait(4 MS );
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "- ------ 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
	lwait(3 MS );

	Read_Serial( STATUS );
	Read_Serial( STATUS );	//need to read twice

	FOR_EACH_SITE( site )
	{
		error[site] = part_data[site].register_readback & 0x0800; //EE bit of Status Register
		msLogResult( site, DSIndex, error[site] );
	}
	DSIndex++;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	if( location == PACKAGETEST)
	{
		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL ); 
		dpinforce("DP13_GHX", "-", 2.5, DIG_LO, MS_ALL );
	}
	else if(location == PROBETEST)
	{
		apu12set( APU0_RESET_CS1O_GP, APU12_FV, 0, APU12_10V, APU12_1MA); //Use APU to wake device
		apu12set( APU0_RESET_CS1O_GP, APU12_OFF, 0, APU12_10V, APU12_1MA); //Use APU to wake device
		dpinforce("DP12_RST", "-", 1.5, DIG_LO, MS_ALL );
	}
	lwait(1 MS );

	vbb = 0.0;
	sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );
	lwait(1 MS );
	sp100set( SPU3_UP4_VBB_S1_GP, SP_OFF, vbb, SP_100V, SP_100MA );

	cbitopen(	C51_QMS_MUX, 
				C34_SDO_to_QMS_DPIN_or_DPIN_via_BUFFER);
	lwait(3 MS);

	if( location == PACKAGETEST )
	{
		cbitopen( C44_DPIN_to_GHx_GLx_CSAMP_or_SAL_SBL_SCL );
		gpropenk( GPK17_DPU13_SAL_COMP );
		lwait(3 MS);

	}

	dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ)) );
	lwait(3 MS);

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.

	return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC
