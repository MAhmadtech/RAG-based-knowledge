#include	"includes.h"

void	slew_currents( int &dsIdx );
void	slew_currents_ton_toff( int &dsIdx );

// Test Function: Gate_Slew_Currents
ETS_PRGFLOW_FUNC Gate_Slew_Currents( int DSIndex, LPCTSTR TestLabel )
{

	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	
	int	site, i, sim_codes[NUM_SITES][5], level, best_code[NUM_SITES], start, index, output;

	double	pretrim[NUM_SITES][2], posttrim[NUM_SITES][2], sims[NUM_SITES][5][2], vreg = 15.5, error[NUM_SITES][6], target, best_sim[NUM_SITES][2], best_error, ton[NUM_SITES][6][16], toff[NUM_SITES][6][16], 
			ton_step[NUM_SITES][6][15], toff_step[NUM_SITES][6][15], ton_avg_step[NUM_SITES][6], toff_avg_step[NUM_SITES][6], ton_min_step[NUM_SITES][6], toff_min_step[NUM_SITES][6], ton_max_step[NUM_SITES][6], toff_max_step[NUM_SITES][6];

	RESULTS_STR	results[NUM_SITES];

	testmode6	ms_eedata0[NUM_SITES];
	testmode7	ms_eedata1[NUM_SITES];
	testmode8	ms_eedata2[NUM_SITES];
	testmode9	ms_eedata3[NUM_SITES];

	SPU_TYPE	Gate_spu;

	Gate_spu = SPU_A_GP;

	unsigned int	code[5] = { 1,2,4,8,15};

	int	clock_channel[NUM_SITES] = { MCU_CH1, MCU_CH2, MCU_CH3, MCU_CH4 },
		Gate_spu_array[NUM_SITES] = { 0, 8, 26, 36 }, stop, dss_divider,
		psq_select[NUM_SITES] = { MCU_CLKPSQ0, MCU_CLKPSQ1, MCU_CLKPSQ2, MCU_CLKPSQ3 };

	target = 315;

	if( location == PROBETEST && probe_pass != PREBAKE )
		return( msSiteStat( MS_ALL ) );

	dpinviset( "GHx", DPIN_LOAD, 2.6*0.2, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source
	//2.6V is the highest the Amux is outputting

	if ((location==PACKAGETEST	&& temperature==HOT && limits==FT_LIMITS) ||	// trim in FT hot,
	 GetUserSwitch(FORCE_SIM) ||												// manually set sim
	 GetUserSwitch(FORCE_TRIM))													// or trim
	{ 

		/////////////////////////////////////////////////////////////////////////////////////////////////////
		// Program BG & OSC into the EEPROM to workaround the issue of only simulating 1 register at a time
		/////////////////////////////////////////////////////////////////////////////////////////////////////
		apu12setcapload( VBB_APU_GP, APU12_FV, VBB_EEPROM, APU12_30V, APU12_100MA, Tramp( 16, 100, 2.3), APU12_PIN_TO_VI );

		FOR_EACH_SITE( site )
		{
			ms_eedata0[site].b.ee_data_trim_data7_0 = ((part_data[site].VBG_trim & 0x01 )<<7) | part_data[site].OSC_trim;
			ms_eedata1[site].b.ee_data_trim_data15_8 = (part_data[site].TSD_trim << 4 ) | ((part_data[site].VBG_trim & 0x1E )>>1);
			ms_eedata2[site].b.ee_data_trim_data23_16 = (part_data[site].VDS_H_trim << 4) | part_data[site].VDS_L_trim;
			ms_eedata3[site].b.ee_data_trim_data31_24 = 1;	//always set SYN
		}

		serial.write( ms_eedata0 );
		serial.write( ms_eedata1 );
		serial.write( ms_eedata2 );
		serial.write( ms_eedata3 );
		
		tmMap.eectrl0.b.ee_addr_trim_addr = 14; //row of EEPROM
		tmMap.eectrl0.b.auto_save = 0;			//Bit 1 = erase, Bit 0 = program
		tmMap.eectrl0.b.ee_blockmode = 0;		//single row
		serial.write( tmMap.eectrl0);
		serial.run();
		lwait( 1 MS );

		tmMap.eectrl0.b.auto_save = 3;			//Bit 1 = erase, Bit 0 = program		
		serial.write( tmMap.eectrl0);
		serial.run();

		lwait( 8 MS ); //2ms per operation (erase + program) = 4ms, need to account for untrimmed part, 4ms*1.6=6.4ms --> round up to 8 to makes sure it works

		tmMap.eectrl0.b.auto_save = 0;			//Bit 1 = erase, Bit 0 = program
		serial.write( tmMap.eectrl0);
		serial.run();

		//Power cycle part to get trim into analog circuits
		apu12set(VREG_APU_GP, APU12_OFF, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_EEPROM, 12, 2.3), APU12_PIN_TO_VI );
		if( product == A491061 )
			apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

		tmMap.reset();
		dpinforce( "STRn", "1",3.3, 0.0, MS_ALL );			//per GA 11/30/17 hold STRn hi through power-up before test mode, prevent false frame
		lwait( 1 MS );
		
		apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );

		if( product == A491061 )
			apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

		apu12setcapload( VREG_APU_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, 1.5*Tramp( vreg, 100, 2.3), APU12_PIN_TO_VI );




		//////////////////////////////////////
		// Power-up the DUT
		//////////////////////////////////////
		if( product == A491061 )
			dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
		else
		{
			apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
			apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
			dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
		}

		lwait( 1 MS );
		Test_Mode_Key();	// unlock the test mode registers
		lwait( 1 MS );
		Disable_QnA_WD();

		/////////////////////////////////////////////////////////////////////////////////////////////////////
		// PreTrim
		/////////////////////////////////////////////////////////////////////////////////////////////////////

		custMap.Mask0.frame.fields.content = 0xFFF;	//mask all faults
		custMap.Mask1.frame.fields.content = 0xFFF; //mask all faults
		custMap.Mask2.frame.fields.content = 0xFFF; //mask all faults
		custMap.SOFault0.frame.fields.content = 0;	//do not stop on fault
		custMap.SOFault1.frame.fields.content = 0;	//do not stop on fault
		tmMap.ext_test0.b.tm_testslewen = 1;		//mux out slew signal on SDO
		tmMap.dtmux.b.tmux_sel = 9;
	
		custMap.config7.bcom.THF = 15;
		custMap.config7.bcom.THR = 15;
		custMap.config8.bcom.IHF1 = 15;
		custMap.config8.bcom.IHR1 = 15;
		custMap.config9.bcom.IHF2 = 15;
		custMap.config9.bcom.IHR2 = 15;
		custMap.config10.bcom.TLF = 15;
		custMap.config10.bcom.TLR = 15;
		
		serial.write( custMap.Mask0 );
		serial.write( custMap.Mask1 );
		serial.write( custMap.Mask2 );
		serial.write( custMap.SOFault0 );
		serial.write( custMap.SOFault1 );
		serial.write( tmMap.ext_test0 );
		serial.write( custMap.config7 );
		serial.write( custMap.config8 );
		serial.write( custMap.config9 );
		serial.write( custMap.config10 );
		serial.write( tmMap.dtmux );

		FOR_EACH_SITE( site )
		{
			ms_eedata0[site].b.trim_sel = 0;
			ms_eedata0[site].b.ee_data_trim_data7_0 = 0;
			ms_eedata1[site].b.ee_data_trim_data15_8 = 0;
			ms_eedata2[site].b.ee_data_trim_data23_16 = 0;
			ms_eedata3[site].b.ee_data_trim_data31_24 = 0;
			ms_eedata3[site].b.trim_wr =0;
		}

		serial.write( ms_eedata0 );
		serial.write( ms_eedata1 );
		serial.write( ms_eedata2 );
		serial.write( ms_eedata3 );
		
		tmMap.eectrl0.b.ee_addr_trim_addr = 12; //row of EEPROM
		serial.write( tmMap.eectrl0 );
		
		FOR_EACH_SITE( site )
		{
			ms_eedata0[site].b.trim_sel = 1;	//enable trim sims
			ms_eedata3[site].b.trim_wr =1;
		}
		serial.write( ms_eedata0 );
		serial.write( ms_eedata3 );
		
		serial.run();

		// set receiver pin comparator thresholds
		dpinrcvset("SDO", DPIN_RCV_IO, 4.5, 0.5, MS_ALL );	
		qtmumode( DIG_QTMU_DIGQTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		qtmustart( DIG_QTMU_DIGQTMU_GP, "SDO", QTMU_RCVL, QTMU_POS, 0, 100 , 0.0 );
		qtmustop( DIG_QTMU_DIGQTMU_GP, "SDO", QTMU_RCVH, QTMU_NEG, 0, 100 , 0.0 );
		qtmuarm	( DIG_QTMU_DIGQTMU_GP, "TMU_Arm", 1, QTMU_EDGE, QTMU_POS );
		lwait( 1 MS );
		
		mcurun( MCU_NOANALOG, "Islew_GLA" );

		FOR_EACH_SITE( site )
		{
			ms_eedata0[site].b.trim_sel = 0;	//enable trim sims
			ms_eedata3[site].b.trim_wr =0;
		}
		serial.write( ms_eedata0 );
		serial.write( ms_eedata3 );
		
		serial.run();

		qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 500 );
		namearray( "SlewTrimdata", NAMEARRAY_QTMU, DIG_QTMU_DIGQTMU_GP, -1 );		//20 points (10 rising and 10 falling)
		qtmuarm	( DIG_QTMU_DIGQTMU_GP, "OFF", 1, QTMU_EDGE, QTMU_POS );
		
		for( level=0; level<2; level++ )
		{
			if( !Offline )
				average( "SlewTrimdata", level*11+1, (level+1)*11 );
			groupgetresults( results, NUM_SITES );

			FOR_EACH_SITE( site )
			{
				pretrim[site][level] = results[site].value;
				msLogResult( site, DSIndex, pretrim[site][level]);
			}
			DSIndex++;
			if(fastBin()) return( msSiteStat( MS_ALL ) );
		}

		/////////////////////////////////////////////////////////////////////////////////////////////////////
		// Simulate
		// Use the OSC code as the start and go up and down 2 codes
		/////////////////////////////////////////////////////////////////////////////////////////////////////
		FOR_EACH_SITE( site )
		{
			//sim_codes[site][0] = part_data[site].OSC_trim & 0x1F;		// Take 5 LSBs of OSC and use that as the start
 			//sim_codes[site][0] = part_data[site].OSC_trim ^ 0x3F;		// Invert the MSB then take next 5 LSBs of OSC and use that as the start
			//sim_codes[site][0] = ((part_data[site].OSC_trim & 0x3F) << 1) -8;
			
			sim_codes[site][0] = part_data[site].OSC_trim;
			
			

			sim_codes[site][1] = sim_codes[site][0] - 1;
			sim_codes[site][2] = sim_codes[site][0] - 2;

			if( sim_codes[site][2] < 0 )
				sim_codes[site][2] = 0;
			
			if( sim_codes[site][1] < 0 )
				sim_codes[site][1] = 0;

			sim_codes[site][3] = sim_codes[site][0] + 1;
			sim_codes[site][4] = sim_codes[site][0] + 2;

			if( sim_codes[site][3] > 127 )
				sim_codes[site][3] = 127;
			
			if( sim_codes[site][4] > 127 )
				sim_codes[site][4] = 127;

		}


		for( i=0; i<5; i++ )
		{
			FOR_EACH_SITE( site )
			{
				ms_eedata0[site].b.trim_sel = 0;
				ms_eedata0[site].b.ee_data_trim_data7_0 = sim_codes[site][i];
			}

			serial.write( ms_eedata0 );
			tmMap.eectrl0.b.ee_addr_trim_addr = 12; //row of EEPROM
			serial.write( tmMap.eectrl0 );

			FOR_EACH_SITE( site )
			{
				ms_eedata0[site].b.trim_sel = 1;	//enable trim sims
			}

			serial.write( ms_eedata0 );
			tmMap.eedata3.b.trim_wr = 1;
			serial.write( tmMap.eedata3 );
			
			serial.run();

			dpinrcvset("SDO", DPIN_RCV_IO, 4.5, 0.5, MS_ALL );	
			qtmumode( DIG_QTMU_DIGQTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
			qtmustart( DIG_QTMU_DIGQTMU_GP, "SDO", QTMU_RCVL, QTMU_POS, 0, 100 , 0.0 );
			qtmustop( DIG_QTMU_DIGQTMU_GP, "SDO", QTMU_RCVH, QTMU_NEG, 0, 100 , 0.0 );
			qtmuarm	( DIG_QTMU_DIGQTMU_GP, "TMU_Arm", 1, QTMU_EDGE, QTMU_POS );
			lwait( 1 MS );

			mcurun( MCU_NOANALOG, "Islew_GLA" );

			FOR_EACH_SITE( site )
			{
				ms_eedata0[site].b.trim_sel = 0;	//enable trim sims
			}

			serial.write( ms_eedata0 );
			tmMap.eedata3.b.trim_wr = 0;
			serial.write( tmMap.eedata3 );
			
			serial.run();

			qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 500 );
			namearray( "SlewTrimdata", NAMEARRAY_QTMU, DIG_QTMU_DIGQTMU_GP, -1 );		//20 points (10 rising and 10 falling)
			qtmuarm	( DIG_QTMU_DIGQTMU_GP, "OFF", 1, QTMU_EDGE, QTMU_POS );
			
			for( level=0; level<2; level++ )
			{
				if( !Offline )
					average( "SlewTrimdata", level*11+1, (level+1)*11 );
				groupgetresults( results, NUM_SITES );

				FOR_EACH_SITE( site )
				{
					sims[site][i][level] = results[site].value;
					if( level == 0 )
					{
						msLogResult( site, DSIndex, sim_codes[site][i]);
						msLogResult( site, DSIndex+1, sims[site][i][level]);
					}
					else
						msLogResult( site, DSIndex, sims[site][i][level]);
				}
				if( level == 0 )
					DSIndex+=2;
				else
					DSIndex++;
				if(fastBin()) return( msSiteStat( MS_ALL ) );
			}
		}


		/////////////////////////////////////////////////////////////////////////////////////////////////////
		// Best Fit
		/////////////////////////////////////////////////////////////////////////////////////////////////////
		FOR_EACH_SITE( site )
		{
			for( i=5; i>=0; i-- )
			{
				if( i==5 )
				{
					error[site][i] = sqrt( pow( pretrim[site][0] - target, 2.0 ) + pow( pretrim[site][1] - target, 2.0 ) );
					best_code[site] = 0;
					best_sim[site][0] = pretrim[site][0];
					best_sim[site][1] = pretrim[site][1];
					best_error = error[site][i];
				}
				else
				{
					error[site][i] = sqrt( pow( sims[site][i][0] - target, 2.0 ) + pow( sims[site][i][1] - target, 2.0 ) );

					if( error[site][i] < best_error )
					{
						best_code[site] = sim_codes[site][i];
						best_sim[site][0] = sims[site][i][0];
						best_sim[site][1] = sims[site][i][1];
						best_error = error[site][i];
					}

				}
			}

			part_data[site].SLEWT_trim = best_code[site];
		}

		FOR_EACH_SITE( site )
		{
			msLogResult( site, DSIndex, best_code[site] );
			msLogResult( site, DSIndex+1, best_sim[site][0] );
			msLogResult( site, DSIndex+2, best_sim[site][1] );
		}
		DSIndex+=3;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		/////////////////////////////////////////////////////////////////////////////////////////////////////
		// Post Trim
		/////////////////////////////////////////////////////////////////////////////////////////////////////
		FOR_EACH_SITE( site )
		{
			ms_eedata0[site].b.trim_sel = 0;	//enable trim sims
			ms_eedata0[site].b.ee_data_trim_data7_0 = part_data[site].SLEWT_trim;
		}

		serial.write( ms_eedata0 );
		
		tmMap.eectrl0.b.ee_addr_trim_addr = 12; //row of EEPROM
		serial.write( tmMap.eectrl0 );
		
		FOR_EACH_SITE( site )
		{
			ms_eedata0[site].b.trim_sel = 1;	//enable trim sims
			ms_eedata3[site].b.trim_wr =1;
		}
		serial.write( ms_eedata0 );
		serial.write( ms_eedata3 );
		
		serial.run();

		dpinrcvset("SDO", DPIN_RCV_IO, 4.5, 0.5, MS_ALL );	
		qtmumode( DIG_QTMU_DIGQTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		qtmustart( DIG_QTMU_DIGQTMU_GP, "SDO", QTMU_RCVL, QTMU_POS, 0, 100 , 0.0 );
		qtmustop( DIG_QTMU_DIGQTMU_GP, "SDO", QTMU_RCVH, QTMU_NEG, 0, 100 , 0.0 );
		qtmuarm	( DIG_QTMU_DIGQTMU_GP, "TMU_Arm", 1, QTMU_EDGE, QTMU_POS );
		lwait( 1 MS );

		mcurun( MCU_NOANALOG, "Islew_GLA" );

		qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 500 );
		namearray( "SlewTrimdata", NAMEARRAY_QTMU, DIG_QTMU_DIGQTMU_GP, -1 );		//20 points (10 rising and 10 falling)
		qtmuarm	( DIG_QTMU_DIGQTMU_GP, "OFF", 1, QTMU_EDGE, QTMU_POS );
		
		for( level=0; level<2; level++ )
		{
			if( !Offline )
				average( "SlewTrimdata", level*11+1, (level+1)*11 );
			groupgetresults( results, NUM_SITES );

			FOR_EACH_SITE( site )
			{
				posttrim[site][level] = results[site].value;
				msLogResult( site, DSIndex, posttrim[site][level]);
			}
			DSIndex++;
			if(fastBin()) return( msSiteStat( MS_ALL ) );
		}
	}
	else
	{	
		//----------------------------------------------------------------------------------------------------//
		//Ativoot: 29 May 2020: Temporary add below code to test mode registers due to site3 and site4 fail CI_HOT
		//----------------------------------------------------------------------------------------------------//
		//Power cycle part to get trim into analog circuits
		apu12set(VREG_APU_GP, APU12_OFF, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_EEPROM, 12, 2.3), APU12_PIN_TO_VI );
		if( product == A491061 )
			apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

		tmMap.reset();
		dpinforce( "STRn", "1",3.3, 0.0, MS_ALL );			//per GA 11/30/17 hold STRn hi through power-up before test mode, prevent false frame
		lwait( 1 MS );
		
		apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );

		if( product == A491061 )
			apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

		apu12setcapload( VREG_APU_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, 1.5*Tramp( vreg, 100, 2.3), APU12_PIN_TO_VI );

		//////////////////////////////////////
		// Power-up the DUT
		//////////////////////////////////////
		if( product == A491061 )
			dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
		else
		{
			apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
			apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
			dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
		}

		lwait( 1 MS );
		Test_Mode_Key();	// unlock the test mode registers
		lwait( 1 MS );
		Disable_QnA_WD();
		//----------------------------------------------------------------------------------------------------//
		//Ativoot: added end
		//----------------------------------------------------------------------------------------------------//
		DSIndex+=22;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		Disable_QnA_WD();
	}


	if( product == A491061 )
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	}

	/////////////////////////////////////////////////////////////////////////////////////////////////////
	// Ton \ Toff
	/////////////////////////////////////////////////////////////////////////////////////////////////////
	
	custMap.Mask0.frame.fields.content = 0xFFF;	//mask all faults
	custMap.Mask1.frame.fields.content = 0xFFF; //mask all faults
	custMap.Mask2.frame.fields.content = 0xFFF; //mask all faults
	custMap.SOFault0.frame.fields.content = 0;	//do not stop on fault
	custMap.SOFault1.frame.fields.content = 0;	//do not stop on fault
	tmMap.ext_test0.b.tm_testslewen = 1;		//mux out slew signal on SDO
	tmMap.dtmux.b.tmux_sel = 9;

	custMap.config7.bcom.THF = 15;
	custMap.config7.bcom.THR = 15;
	custMap.config8.bcom.IHF1 = 15;
	custMap.config8.bcom.IHR1 = 15;
	custMap.config9.bcom.IHF2 = 15;
	custMap.config9.bcom.IHR2 = 15;
	custMap.config10.bcom.TLF = 15;
	custMap.config10.bcom.TLR = 15;
	
	serial.write( custMap.Mask0 );
	serial.write( custMap.Mask1 );
	serial.write( custMap.Mask2 );
	serial.write( custMap.SOFault0 );
	serial.write( custMap.SOFault1 );
	serial.write( tmMap.ext_test0 );
	serial.write( custMap.config7 );
	serial.write( custMap.config8 );
	serial.write( custMap.config9 );
	serial.write( custMap.config10 );
	serial.write( tmMap.dtmux );
	serial.run();

	for( i=0; i<16; i++ )
	{
		custMap.config7.bcom.THF = i;
		custMap.config7.bcom.THR = i;
		custMap.config10.bcom.TLF = i;
		custMap.config10.bcom.TLR = i;

		serial.write( custMap.config7 );
		serial.write( custMap.config10 );

		serial.run();

		dpinrcvset("SDO", DPIN_RCV_IO, 4.5, 0.5, MS_ALL );	
		qtmumode( DIG_QTMU_DIGQTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );
		qtmustart( DIG_QTMU_DIGQTMU_GP, "SDO", QTMU_RCVL, QTMU_POS, 0, 35 , 0.0 );
		qtmustop( DIG_QTMU_DIGQTMU_GP, "SDO", QTMU_RCVH, QTMU_NEG, 0, 35 , 0.0 );
		qtmuarm	( DIG_QTMU_DIGQTMU_GP, "TMU_Arm", 1, QTMU_EDGE, QTMU_POS );
		lwait( 1 MS );

		mcurun( MCU_NOANALOG, "Islew_All" );

		qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 500 );
		namearray( "SlewTimingdata", NAMEARRAY_QTMU, DIG_QTMU_DIGQTMU_GP, -1 );		//120 points (10 rising and 10 falling for each output)
		qtmuarm	( DIG_QTMU_DIGQTMU_GP, "OFF", 1, QTMU_EDGE, QTMU_POS );

		start = 2;
		index = 9;

		for( output = 0; output<6; output++)
		{
			if( !Offline )
				average( "SlewTimingdata", start, start+index );
			groupgetresults( results, NUM_SITES );
			start+=index;
			start++;

			FOR_EACH_SITE( site )
			{
				ton[site][output][i] = results[site].value;
			}

			if( !Offline )
				average( "SlewTimingdata", start, start+index );
			groupgetresults( results, NUM_SITES );
			start+=index;
			start++;

			FOR_EACH_SITE( site )
			{
				toff[site][output][i] = results[site].value;
			}
		}

	}

	for( output = 0; output<6; output++)
	{
		for( i=0; i<16; i++ )
		{
			FOR_EACH_SITE(site)
			{
				msLogResult( site, DSIndex, ton[site][output][i]);

				if( i>0 )
				{
					ton_step[site][output][i-1] = ton[site][output][i] - ton[site][output][i-1];

					if( i==1)
					{
						ton_avg_step[site][output] = ton_step[site][output][i-1];
						ton_min_step[site][output] = ton_step[site][output][i-1];
						ton_max_step[site][output] = ton_step[site][output][i-1];
					}
					else
					{
						ton_avg_step[site][output] += ton_step[site][output][i-1];

						if( i == 15 )
							ton_avg_step[site][output] /= 15;

						if( ton_step[site][output][i-1] < ton_min_step[site][output])
							ton_min_step[site][output] = ton_step[site][output][i-1];

						if( ton_step[site][output][i-1] > ton_max_step[site][output] )
							ton_max_step[site][output] = ton_step[site][output][i-1];
					}
				}
			}
			DSIndex++;
			if(fastBin()) return( msSiteStat( MS_ALL ) );
		}

		for( i=0; i<16; i++ )
		{
			FOR_EACH_SITE(site)
			{
				msLogResult( site, DSIndex, toff[site][output][i]);
				
				if( i>0 )
				{
					toff_step[site][output][i-1] = toff[site][output][i] - toff[site][output][i-1];

					if( i==1)
					{
						toff_avg_step[site][output] = toff_step[site][output][i-1];
						toff_min_step[site][output] = toff_step[site][output][i-1];
						toff_max_step[site][output] = toff_step[site][output][i-1];
					}
					else
					{
						toff_avg_step[site][output] += toff_step[site][output][i-1];

						if( i == 15 )
							toff_avg_step[site][output] /= 15;

						if( toff_step[site][output][i-1] < toff_min_step[site][output])
							toff_min_step[site][output] = toff_step[site][output][i-1];

						if( toff_step[site][output][i-1] > toff_max_step[site][output] )
							toff_max_step[site][output] = toff_step[site][output][i-1];
					}
				}
			}
			DSIndex++;
			if(fastBin()) return( msSiteStat( MS_ALL ) );
		}


	}

	for( output = 0; output<6; output++)
	{
		FOR_EACH_SITE( site )
		{
			msLogResult( site, DSIndex, ton_avg_step[site][output] );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}
	for( output = 0; output<6; output++)
	{
		FOR_EACH_SITE( site )
		{
			msLogResult( site, DSIndex, toff_avg_step[site][output] );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}
	for( output = 0; output<6; output++)
	{
		FOR_EACH_SITE( site )
		{
			msLogResult( site, DSIndex, ton_min_step[site][output] );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}
	for( output = 0; output<6; output++)
	{
		FOR_EACH_SITE( site )
		{
			msLogResult( site, DSIndex, toff_min_step[site][output] );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}
	for( output = 0; output<6; output++)
	{
		FOR_EACH_SITE( site )
		{
			msLogResult( site, DSIndex, ton_max_step[site][output] );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}
	for( output = 0; output<6; output++)
	{
		FOR_EACH_SITE( site )
		{
			msLogResult( site, DSIndex, toff_max_step[site][output] );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}

	qtmustart( DIG_QTMU_DIGQTMU_GP, "OFF", QTMU_RCVL, QTMU_POS, 0, 100 , 0.0 );
	qtmustop( DIG_QTMU_DIGQTMU_GP, "OFF", QTMU_RCVH, QTMU_NEG, 0, 100 , 0.0 );
	dpinviset( "GHx", DPIN_OFF, DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source
	qtmumode( DIG_QTMU_DIGQTMU_GP, QTMU_OFF, QTMU_ARMOUTOFF );


	///////////////////////////////////////////////
	//	the new method isn't working...
	//	use the old method that 49100 did for now
	//	but it also doesn't work...
	///////////////////////////////////////////////
	//	slew_currents( DSIndex );	//old method from 49100
	
	if( location == PACKAGETEST )
		slew_currents_ton_toff( DSIndex );	//newest method based on Ton\Toff measurements

	if(fastBin()) return( msSiteStat( MS_ALL ) );
	

	//////////////////////////////////////////
	// Don't use this code, not working...

	//custMap.reset();
	//tmMap.reset();

	//serial.write( custMap.Mask0 );
	//serial.write( custMap.Mask1 );
	//serial.write( custMap.Mask2 );
	//serial.write( custMap.SOFault0 );
	//serial.write( custMap.SOFault1 );
	//serial.write( custMap.config7 );
	//serial.write( custMap.config10 );
	//serial.write( custMap.config8 );
	//serial.write( custMap.config9 );
	//serial.write( tmMap.ext_test0 );
	//serial.write( tmMap.dtmux );
	//serial.write( tmMap.eedata0 );
	//serial.write( tmMap.eedata1 );
	//serial.write( tmMap.eedata2 );
	//serial.write( tmMap.eedata3 );
	//serial.write( tmMap.eectrl0 );
	//serial.run();


	///////////////////////////////////////////////////////////////////////////////////////////////////////
	//// IGS on / off
	///////////////////////////////////////////////////////////////////////////////////////////////////////

	//gprclosem(	GPM_HCM13TOH_ONLYORH_AND_L_GP,
	//			GPM_HCM15TOH_ONLYORH_AND_L_GP,
	//			GPM_MPUTOGNDORDIFF_GP );
	//gprclosek(	GPK_SPUATOGNDORDIFF_GP );
	//cbitclose( C5_MTXDISC_OR_MPU_HCM_GP );


	//maton(SPUA_H_MATIN_GP,MPUH_QMS_MTX_MAT_GP, FALSE );
	//maton(SPUA_L_MATIN_GP,MPUL_QMS_MTX_MAT_GP, FALSE );

	//lwait( 1 MS );

	//sp100set( Gate_spu, SP_FV, 6, SP_10V, SP_20MA );
	////sp100clamp( Gate_spu, SP_NOCLAMP, SP_NOCLAMP, 70, 70 ); //clamp to 1.4A

	////////////////////////////////////////
	//// Power-up the DUT
	//if( product == A491061 )
	//	dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	//else
	//{
	//	apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//	apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//	dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	//}

	//lwait( 1 MS );

	//Disable_QnA_WD();

	//custMap.Mask0.frame.fields.content = 0xFFF;	//mask all faults
	//custMap.Mask1.frame.fields.content = 0xFFF; //mask all faults
	//custMap.Mask2.frame.fields.content = 0xFFF; //mask all faults
	//custMap.SOFault0.frame.fields.content = 0;	//do not stop on fault
	//custMap.SOFault1.frame.fields.content = 0;	//do not stop on fault

	//custMap.config7.bcom.THF = 15;
	//custMap.config7.bcom.THR = 15;
	//custMap.config10.bcom.TLF = 15;
	//custMap.config10.bcom.TLR = 15;
	//custMap.config0.bcom.DT = 1;
	
	//serial.write( custMap.Mask0 );
	//serial.write( custMap.Mask1 );
	//serial.write( custMap.Mask2 );
	//serial.write( custMap.SOFault0 );
	//serial.write( custMap.SOFault1 );
	//serial.write( custMap.config7 );
	//serial.write( custMap.config10 );
	//serial.write( custMap.config0 );
	//serial.run();

	////if( !Offline )
	////	dspmode( Gate_spu , DSP_SP100, SP100_ON );

	//for( i=0; i<5; i++ )
	//{
	//	
	//	custMap.config8.bcom.IHF1 = code[i];
	//	custMap.config8.bcom.IHR1 = code[i];
	//	custMap.config9.bcom.IHF2 = code[i];
	//	custMap.config9.bcom.IHR2 = code[i];
	//	
	//	serial.write( custMap.config8 );
	//	serial.write( custMap.config9 );

	//	serial.run();
	//
	//	mcuclksource( MCU_CLKA, MCU_MAIN );
	//	dss_divider = (int)(MASTER_CLOCK_FREQ_25MHZ/(FREQ_500KHZ));
	//	dpinperiod( dss_divider );

	//	
	//	sp100set( Gate_spu, SP_FVAWG, 6, SP_10V, SP_20MA );	
	//	sp100awgselect( Gate_spu , ISLEW_AWG );
	//	//sp100adcmode( Gate_spu, SP_MV_1X, SP_MI_1X, 1 );

	//	FOR_EACH_SITE( site )
	//	{
	//		mcumode	(clock_channel[site], MCU_CLK, 2, psq_select[site], MCU_TRIGNORMAL, 0.0 );
	//		mcuconnect( clock_channel[site], "SP100_%d", Gate_spu_array[site] );
	//	}

	//	mcuconnect( MCU_CH5, "HCMUX" );
	//	hcmuxacpselect( ISLEW_ACP );

	//	lwait( 10 MS );

	//	mcurun( ISLEW_SEQ, "Islew_Current" );

	//	//if( !Offline )
	//	//	namearray( ISLEW_CAPT, NAMEARRAY_SP100_IADC_DSP, Gate_spu, 1 );
	//	//else
	//	//	namearray( ISLEW_CAPT, NAMEARRAY_SP100_IADC, Gate_spu, 1 );

	//	//namearray( ISLEW_AWG , NAMEARRAY_SP100_AWG, Gate_spu, 1 );

	//	if( drv.Which_Plot(	PLOT_ISLEW_CURRENT) )
	//	{
	//		//plotoverlay( ISLEW_AWG, ADD_OVERLAY);

	//		//if( !Offline )
	//		//	dsp_dsptohost( ISLEW_CAPT, ISLEW_CAPT, 1, (sizeof(ISLEW_AWG_Data)/sizeof(double)) );
	//		
	//		//plotoverlay( ISLEW_CAPT, SHOW_OVERLAY );

	//	}

	//	for( output = 0; output < 12; output++ )	//6 outs on and off = 12
	//	{
	//		//start = 10 + output*25;
	//		//stop =  24 + output*25;

	//		/*if( !Offline )
	//			dspaverage( ISLEW_CAPT, start, stop );
	//		else
	//			average( ISLEW_CAPT, start, stop );*/

	//		sp100miaccum( Gate_spu, output+1 );

	//		groupgetresults( results, NUM_SITES);
	//		msLogResultAll( DSIndex++, results );
	//		if(fastBin()) return( msSiteStat( MS_ALL ) );
	//	}

	//	FOR_EACH_SITE( site )
	//	{
	//		mcuconnect( MCU_CHLOFF, "SP100_%d", Gate_spu_array[site] );
	//	}

	//	mcumode( MCU_CH2, MCU_CLK, 2, MCU_CLKPSQ0, MCU_TRIGNORMAL, 0.0 );
	//	// ch3 PSQ1 clock for digitizing.
	//	mcumode( MCU_CH3, MCU_CLK, 2, MCU_CLKPSQ1, MCU_TRIGNORMAL, 0.0 );
	//	// ch4 PSQ2 clock for digitizing.
	//	mcumode( MCU_CH4, MCU_CLK, 2, MCU_CLKPSQ2, MCU_TRIGNORMAL, 0.0 );
	//	// ch5 HCM Pattern clock 0.5kHz
	//	mcumode( MCU_CH5, MCU_CLK, 50000, MCU_CLKB, MCU_TRIGNORMAL, 0.0 );

	//	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ));
	//	dpinperiod( dss_divider );
	//	mcuset(MCU_MAIN, 25.0);
	//	mcuclksource( MCU_CLKA, MCU_50MHZ );	

	//}

	////dspmode( Gate_spu , DSP_SP100, SP100_OFF );

	//if( product == A491061 )
	//	dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	//else
	//{
	//	apu12set( RESETN_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//	apu12set( POK_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//	dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	//}

	//gpropenm(	GPM_HCM13TOH_ONLYORH_AND_L_GP,
	//			GPM_HCM15TOH_ONLYORH_AND_L_GP,
	//			GPM_MPUTOGNDORDIFF_GP );
	//gpropenk(	GPK_SPUATOGNDORDIFF_GP );

	//matoff(SPUA_H_MATIN_GP,MPUH_QMS_MTX_MAT_GP, FALSE );
	//matoff(SPUA_L_MATIN_GP,MPUL_QMS_MTX_MAT_GP, FALSE );

	////sp100clamp( Gate_spu, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP ); //clamp to 400mA
	//sp100set( Gate_spu, SP_OFF, 0, SP_10V, SP_20MA );

	custMap.reset();
	tmMap.reset();

	serial.write( custMap.Mask0 );
	serial.write( custMap.Mask1 );
	serial.write( custMap.Mask2 );
	serial.write( custMap.SOFault0 );
	serial.write( custMap.SOFault1 );
	serial.write( custMap.config7 );
	serial.write( custMap.config10 );
	serial.write( custMap.config8 );
	serial.write( custMap.config9 );
	serial.write( tmMap.ext_test0 );
	serial.write( tmMap.dtmux );
	serial.write( tmMap.eedata0 );
	serial.write( tmMap.eedata1 );
	serial.write( tmMap.eedata2 );
	serial.write( tmMap.eedata3 );
	serial.write( tmMap.eectrl0 );
	serial.run();


    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

//use the old method that 49100 did for now
void	slew_currents( int &dsIdx )
{

	int				GLx_output,
					GHx_output,
					site;
	unsigned int	i_level;

	double			vreg = 15.5;

	SPU_TYPE		Gate_SPU = SPU_A_GP,
					Vreg_SPU = SPU_D_GP;

	MLOCAL int SPU0_MPUH_SPU2HL_MPUHL[] =
	{
		SPUA_L_MATIN_GP,	MPUH_QMS_MTX_MAT_GP,		
		SPUA_H_MATIN_GP,	MPUL_QMS_MTX_MAT_GP,
		MAT_LIST_TERMINATE
	};
	int	HCMUX_GLA_LSSA_setup[]	=	{		MPUH_2_HCM_GP, HCMxA_Relay,		// GLA
											MPUX_3_HCM_GP, HCMxA_Relay	};	// LSSA
	int	HCMUX_GLA_LSSA_setup_pairs =	 sizeof(HCMUX_GLA_LSSA_setup) / (2*sizeof(HCMUX_GLA_LSSA_setup[0]));

	int	HCMUX_GLB_LSSB_setup[]	=	{		MPUH_2_HCM_GP, HCMxB_Relay,		// GLB
											MPUX_3_HCM_GP, HCMxB_Relay	};	// LSSB

	int	HCMUX_GLB_LSSB_setup_pairs =	 sizeof(HCMUX_GLB_LSSB_setup) / (2*sizeof(HCMUX_GLB_LSSB_setup[0]));

	int	HCMUX_GLC_LSSC_setup[]	=	{		MPUH_2_HCM_GP, HCMxC_Relay,		// GLC
											MPUX_3_HCM_GP, HCMxC_Relay	};	// LSSC
	int	HCMUX_GLC_LSSC_setup_pairs =	 sizeof(HCMUX_GLC_LSSC_setup) / (2*sizeof(HCMUX_GLC_LSSC_setup[0]));

	int	HCMUX_GLA_VREG_setup[]	=	{		MPUH_2_HCM_GP, HCMxA_Relay,		// GLA
											MPUX_3_HCM_GP, HCMxD_Relay,	};	// VREG
	int	HCMUX_GLA_VREG_setup_pairs =	 sizeof(HCMUX_GLA_VREG_setup) / (2*sizeof(HCMUX_GLA_VREG_setup[0]));


	int	HCMUX_GHA_SA_setup[]	=	{		MPUH_0_HCM_GP, HCMxA_Relay,		// GHA
											MPUX_1_HCM_GP, HCMxA_Relay	};	// SA
	int	HCMUX_GHA_SA_setup_pairs =	 sizeof(HCMUX_GHA_SA_setup) / (2*sizeof(HCMUX_GHA_SA_setup[0]));

	int	HCMUX_GHB_SB_setup[]	=	{		MPUH_0_HCM_GP, HCMxB_Relay,		// GHB
											MPUX_1_HCM_GP, HCMxB_Relay	};	// SB
	int	HCMUX_GHB_SB_setup_pairs =	 sizeof(HCMUX_GHB_SB_setup) / (2*sizeof(HCMUX_GHB_SB_setup[0]));

	int	HCMUX_GHC_SC_setup[]	=	{		MPUH_0_HCM_GP, HCMxC_Relay,		// GHC
											MPUX_1_HCM_GP, HCMxC_Relay	};	// SC
	int	HCMUX_GHC_SC_setup_pairs =	 sizeof(HCMUX_GHC_SC_setup) / (2*sizeof(HCMUX_GHC_SC_setup[0]));

	int	HCMUX_GHA_CA_setup[]	=	{		MPUH_0_HCM_GP, HCMxA_Relay,		// GHA
											MPUX_1_HCM_GP, HCMxA_Relay	};	// CA
	int	HCMUX_GHA_CA_setup_pairs =	 sizeof(HCMUX_GHA_CA_setup) / (2*sizeof(HCMUX_GHA_CA_setup[0]));

	int	HCMUX_GHB_CB_setup[]	=	{		MPUH_0_HCM_GP, HCMxB_Relay,		// GHB
											MPUX_1_HCM_GP, HCMxB_Relay	};	// CB
	int	HCMUX_GHB_CB_setup_pairs =	 sizeof(HCMUX_GHB_CB_setup) / (2*sizeof(HCMUX_GHB_CB_setup[0]));

	int	HCMUX_GHC_CC_setup[]	=	{		MPUH_0_HCM_GP, HCMxC_Relay,		// GHC
											MPUX_1_HCM_GP, HCMxC_Relay	};	// CC
	int	HCMUX_GHC_CC_setup_pairs =	 sizeof(HCMUX_GHC_CC_setup) / (2*sizeof(HCMUX_GHC_CC_setup[0]));

	int	HCMUX_Cx_setup[]	=	{			MPUX_1_HCM_GP, HCMxA_F_Relay,		// CA
											MPUX_1_HCM_GP, HCMxB_F_Relay,		// CB
											MPUX_1_HCM_GP, HCMxC_F_Relay	};	// CC 		
	int	HCMUX_Cx_setup_pairs =	 sizeof(HCMUX_Cx_setup) / (2*sizeof(HCMUX_Cx_setup[0]));

	char			*ph[] = {"A","B","C"},
					*up_dn[] = {"up","down"};

	RESULTS_STR		results[NUM_SITES];	

	gprclosem(	GPM_HCM13TOH_ONLYORH_AND_L_GP,
				GPM_HCM15TOH_ONLYORH_AND_L_GP,
				GPM_MPUTOGNDORDIFF_GP );
	gprclosek(	GPK_SPUATOGNDORDIFF_GP, GPM_UP4_SPUD_GP );
	cbitclose( C5_MTXDISC_OR_MPU_HCM_GP );

	matonl(		SPU0_MPUH_SPU2HL_MPUHL, FALSE	);
	lwait(3 MSEC);	// for CBIT relays

	apu12set( VREG_APU_GP, APU12_OFF, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait( 1 MS );
	sp100set( Vreg_SPU, SP_FV, vreg, SP_100V, SP_500MA );
	lwait( 1 MS );


	custMap.Mask0.frame.fields.content = 0xFFF;	//mask all faults
	custMap.Mask1.frame.fields.content = 0xFFF; //mask all faults
	custMap.Mask2.frame.fields.content = 0xFFF; //mask all faults
	custMap.SOFault0.frame.fields.content = 0;	//do not stop on fault
	custMap.SOFault1.frame.fields.content = 0;	//do not stop on fault

	custMap.config7.bcom.THR = 15;
	custMap.config8.bcom.IHF1 = 1;
	custMap.config8.bcom.IHR1 = 1;
	custMap.config9.bcom.IHF2 = 1;
	custMap.config9.bcom.IHR2 = 1;
	custMap.config10.bcom.TLF = 15;
	custMap.config10.bcom.TLR = 15;
	custMap.config0.bcom.DT = 1;
	
	serial.write( custMap.Mask0 );
	serial.write( custMap.Mask1 );
	serial.write( custMap.Mask2 );
	serial.write( custMap.SOFault0 );
	serial.write( custMap.SOFault1 );
	serial.write( custMap.config7 );
	serial.write( custMap.config8 );
	serial.write( custMap.config9 );
	serial.write( custMap.config10 );
	serial.write( custMap.config0 );
	serial.run();

	////////////////////////////////////////
	//	LOW SIDE (GLx) IL Falling
	////////////////////////////////////////
	for( GLx_output = 0; GLx_output < 3; GLx_output++) 
	{
		switch (GLx_output)
		{
			case 0:	
				hcmuxonl( HCMUX_GLA_LSSA_setup, HCMUX_GLA_LSSA_setup_pairs, HCMUX_WAIT_OFF);
			break;
			
			case 1:	
				hcmuxoffl( HCMUX_GLA_LSSA_setup, HCMUX_GLA_LSSA_setup_pairs, HCMUX_WAIT_OFF);
				hcmuxonl( HCMUX_GLB_LSSB_setup, HCMUX_GLB_LSSB_setup_pairs, HCMUX_WAIT_OFF);
			break;
			
			case 2:	
				hcmuxoffl( HCMUX_GLB_LSSB_setup, HCMUX_GLB_LSSB_setup_pairs, HCMUX_WAIT_OFF);
				hcmuxonl( HCMUX_GLC_LSSC_setup, HCMUX_GLC_LSSC_setup_pairs, HCMUX_WAIT_OFF);
			break;
		}
		lwait( 4 MS );

		for( i_level=1; i_level<16; i_level++ )
		{	
			switch (GLx_output)
			{
				case 0:	
					//////////////////////////////////////
					//	                           H H H
					//	                           A B C
					//	                           |L|L|L
					//							   |A|B|C
					dpinforce("GATE_CONTROL_ALL", "010000", DIG_HI, DIG_LO, MS_ALL );
				break;
				
				case 1:	
					//////////////////////////////////////
					//	                           H H H
					//	                           A B C
					//	                           |L|L|L
					//							   |A|B|C
					dpinforce("GATE_CONTROL_ALL", "000100", DIG_HI, DIG_LO, MS_ALL );
					break;
				
				case 2:	
					//////////////////////////////////////
					//	                           H H H
					//	                           A B C
					//	                           |L|L|L
					//							   |A|B|C
					dpinforce("GATE_CONTROL_ALL", "000001", DIG_HI, DIG_LO, MS_ALL );	
					break;
			}	


			if( i_level == 1 || i_level == 2 || i_level == 3 || i_level == 4 || i_level == 7 || i_level == 8 || i_level == 14 || i_level == 15 )
			{
			
				custMap.config8.bcom.IHF1 = i_level;
				custMap.config8.bcom.IHR1 = i_level;
				custMap.config9.bcom.IHF2 = i_level;
				custMap.config9.bcom.IHR2 = i_level;
				serial.write( custMap.config8 );
				serial.write( custMap.config9 );
				serial.run();

				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

				switch (GLx_output)
				{
					case 0:	
						//////////////////////////////////////
						//	                           H H H
						//	                           A B C
						//	                           |L|L|L
						//							   |A|B|C
						dpinforce("GATE_CONTROL_ALL", "010000", DIG_HI, DIG_LO, MS_ALL );
					break;
					
					case 1:	
						//////////////////////////////////////
						//	                           H H H
						//	                           A B C
						//	                           |L|L|L
						//							   |A|B|C
						dpinforce("GATE_CONTROL_ALL", "000100", DIG_HI, DIG_LO, MS_ALL );
						break;
						
					case 2:	
						//////////////////////////////////////
						//	                           H H H
						//	                           A B C
						//	                           |L|L|L
						//							   |A|B|C
						dpinforce("GATE_CONTROL_ALL", "000001", DIG_HI, DIG_LO, MS_ALL );	
						break;
				}	


				sp100set( Gate_SPU, SP_DRV_18BIT, 9.0, SP_30V, SP_1A );	
				lwait( 100 );

				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

				lwait( 1 MS );
				sp100mi( Gate_SPU, SP_MV_1X, SP_MI_1X, 21, 11 );
				groupgetresults ( results, NUM_SITES );

				sp100set( Gate_SPU, SP_OFF, 0.0, SP_30V, SP_1A );	

				// ISlew_Vreg11p5V_GL<X>_ILF1_<Y>_9V		where X = phase A, B or C and Y = 1 to 15
				// ISlew_Vreg13p5V_GL<X>_ILF1_<Y>_9V		where X = phase A, B or C and Y = 1 to 15
				msLogResultAll (dsIdx++, results );
				if(fastBin()) return ;
			}
		}

	}	// end GLx_output pulldown loop
	hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_ON );
	lwait( 5 MSEC );

	////////////////////////////////////////
	//	LOW SIDE (GLx) IL Rising
	////////////////////////////////////////
	for( GLx_output = 0; GLx_output < 3; GLx_output++)
	{
		//////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

		switch (GLx_output)
		{
			case 0:	
				hcmuxonl( HCMUX_GLA_VREG_setup, HCMUX_GLA_VREG_setup_pairs, HCMUX_WAIT_OFF);
			break;
	
			case 1:	
				hcmuxoff( MPUH_2_HCM_GP, HCMxA_Relay, HCMUX_WAIT_OFF);
				hcmuxon( MPUH_2_HCM_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// GLB
				break;
			
			case 2:	
				hcmuxoff( MPUH_2_HCM_GP, HCMxB_Relay, HCMUX_WAIT_OFF);		// GL
				hcmuxon( MPUH_2_HCM_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// GLC
			break;
		}
		lwait( 5 MSEC );

		for( i_level=1; i_level<16; i_level++ )
		{
			if( i_level == 1 || i_level == 2 || i_level == 3 || i_level == 4 || i_level == 7 || i_level == 8 || i_level == 14 || i_level == 15 )
			{
				custMap.config8.bcom.IHF1 = i_level;
				custMap.config8.bcom.IHR1 = i_level;
				custMap.config9.bcom.IHF2 = i_level;
				custMap.config9.bcom.IHR2 = i_level;
				serial.write( custMap.config8 );
				serial.write( custMap.config9 );
				serial.run();

				switch (GLx_output)
				{
					case 0:	
						//////////////////////////////////////
						//	                           H H H
						//	                           A B C
						//	                           |L|L|L
						//							   |A|B|C
						dpinforce("GATE_CONTROL_ALL", "010000", DIG_HI, DIG_LO, MS_ALL );
					break;
						
					case 1:	
						//////////////////////////////////////
						//	                           H H H
						//	                           A B C
						//	                           |L|L|L
						//							   |A|B|C
						dpinforce("GATE_CONTROL_ALL", "000100", DIG_HI, DIG_LO, MS_ALL );
						break;
					
					case 2:	
						//////////////////////////////////////
						//	                           H H H
						//	                           A B C
						//	                           |L|L|L
						//							   |A|B|C
						dpinforce("GATE_CONTROL_ALL", "000001", DIG_HI, DIG_LO, MS_ALL );	
						break;
				}	


				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

				switch (GLx_output)
				{
					case 0:	
						//////////////////////////////////////
						//	                           H H H
						//	                           A B C
						//	                           |L|L|L
						//							   |A|B|C
						dpinforce("GATE_CONTROL_ALL", "010000", DIG_HI, DIG_LO, MS_ALL );
					break;
					
					case 1:	
						//////////////////////////////////////
						//	                           H H H
						//	                           A B C
						//	                           |L|L|L
						//							   |A|B|C
						dpinforce("GATE_CONTROL_ALL", "000100", DIG_HI, DIG_LO, MS_ALL );
						break;
					
					case 2:	
						//////////////////////////////////////
						//	                           H H H
						//	                           A B C
						//	                           |L|L|L
						//							   |A|B|C
						dpinforce("GATE_CONTROL_ALL", "000001", DIG_HI, DIG_LO, MS_ALL );	
						break;
				}	

				sp100set( Gate_SPU, SP_FV, -1*(vreg), SP_30V, SP_1A );	//  0V
				lwait( 2 MSEC );

				sp100mi( Gate_SPU, SP_MV_1X, SP_MI_1X, 21, 11 );
				groupgetresults ( results, NUM_SITES );
				
				sp100set( Gate_SPU, SP_OFF, 0, SP_30V, SP_1A );	

				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

				// ISlew_Vreg11p5V_GL<X>_ILR1_<Y>_0V		where X = phase A, B or C and Y = 1 to 15
				// ISlew_Vreg13p5V_GL<X>_ILR1_<Y>_0V		where X = phase A, B or C and Y = 1 to 15
				msLogResultAll (dsIdx++, results );
				if(fastBin()) return;
			}
		}
		sp100set( Gate_SPU, SP_OFF, 0.0, SP_30V, SP_1A );
		lwait(3 MSEC );

		//////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
		lwait( 5 MSEC );


	}	// end GLx_output pullup loop
	hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_ON );
	lwait( 4 MS ); 

	////////////////////////////////
	//	HIGH SIDE (GHx) IH Falling
	////////////////////////////////
	for( GHx_output = 0; GHx_output < 3; GHx_output++)
	{
		switch (GHx_output)
		{
			case 0:
				hcmuxonl( HCMUX_GHA_SA_setup, HCMUX_GHA_SA_setup_pairs, HCMUX_WAIT_OFF);
				lwait( 1 MSEC );
				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "100000", DIG_HI, DIG_LO, MS_ALL );
			break;
			
			case 1:	
				hcmuxoffl( HCMUX_GHA_SA_setup, HCMUX_GHA_SA_setup_pairs, HCMUX_WAIT_OFF);
				hcmuxonl( HCMUX_GHB_SB_setup, HCMUX_GHB_SB_setup_pairs, HCMUX_WAIT_OFF);
				lwait( 1 MSEC );
				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "001000", DIG_HI, DIG_LO, MS_ALL );
			break;

			case 2:	
				hcmuxoffl( HCMUX_GHB_SB_setup, HCMUX_GHB_SB_setup_pairs, HCMUX_WAIT_OFF);
				hcmuxonl( HCMUX_GHC_SC_setup, HCMUX_GHC_SC_setup_pairs, HCMUX_WAIT_OFF);
				lwait( 1 MSEC );
				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "000010", DIG_HI, DIG_LO, MS_ALL );
			break;
		}
		lwait( 4 MSEC );
			
		for( i_level=1; i_level<16; i_level++ )
		{
			if( i_level == 1 || i_level == 2 || i_level == 3 || i_level == 4 || i_level == 7 || i_level == 8 || i_level == 14 || i_level == 15 )
			{
				custMap.config8.bcom.IHF1 = i_level;
				custMap.config8.bcom.IHR1 = i_level;
				custMap.config9.bcom.IHF2 = i_level;
				custMap.config9.bcom.IHR2 = i_level;
				serial.write( custMap.config8 );
				serial.write( custMap.config9 );
				serial.run();
			
				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
				lwait( 1 MSEC );	

				// Set GHx high
				switch (GHx_output)
				{
					case 0:	
						//////////////////////////////////////
						//	                           H H H
						//	                           A B C
						//	                           |L|L|L
						//							   |A|B|C
						dpinforce("GATE_CONTROL_ALL", "100000", DIG_HI, DIG_LO, MS_ALL );
					break;
				
					case 1:	
						//////////////////////////////////////
						//	                           H H H
						//	                           A B C
						//	                           |L|L|L
						//							   |A|B|C
						dpinforce("GATE_CONTROL_ALL", "001000", DIG_HI, DIG_LO, MS_ALL );
						break;
					
					case 2:	
						//////////////////////////////////////
						//	                           H H H
						//	                           A B C
						//	                           |L|L|L
						//							   |A|B|C
						dpinforce("GATE_CONTROL_ALL", "000010", DIG_HI, DIG_LO, MS_ALL );
						break;
				}	
				lwait( 1 MSEC );	

				sp100set( Gate_SPU, SP_DRV_18BIT, 9.0, SP_30V, SP_1A );	
				lwait( 100 );

				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
				lwait( 1 MSEC );

				sp100mi( Gate_SPU, SP_MV_1X, SP_MI_1X, 21, 11 );
				groupgetresults ( results, NUM_SITES );

				// ISlew_Vreg13p5V_GH<X>_ILF1_<Y>_9V		where X = phase A, B or C and Y = 1 to 15
				// ISlew_Vreg8p5V_GH<X>_ILF1_<Y>_9V		where X = phase A, B or C and Y = 1 to 15
				msLogResultAll (dsIdx++, results );
				if(fastBin()) return;

				sp100set( Gate_SPU, SP_OFF, 0, SP_30V, SP_1A );	

			}
		}
		sp100set( Gate_SPU, SP_OFF, 0.0, SP_30V, SP_1A );	
		lwait(3 MS );
		//////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
		lwait( 5 MS );

	}	// end GHx_output loop
	hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_ON );
	lwait( 4 MS ); 

	cbitclose( C23_HCMTOCX_OR_SX_GP );
	lwait( 1 MS );

	////////////////////////////////////////
	//	HIGH SIDE (GHx) IH Rising
	////////////////////////////////////////
	for( GHx_output = 0; GHx_output < 3; GHx_output++)
	{
		switch (GHx_output)
		{
			case 0:	
				hcmuxonl( HCMUX_GHA_CA_setup, HCMUX_GHA_CA_setup_pairs, HCMUX_WAIT_OFF);
			break;
			
			case 1:	
				hcmuxoffl( HCMUX_GHA_CA_setup, HCMUX_GHA_CA_setup_pairs, HCMUX_WAIT_OFF);
				hcmuxonl( HCMUX_GHB_CB_setup, HCMUX_GHB_CB_setup_pairs, HCMUX_WAIT_OFF);
			break;
			case 2:	
				hcmuxoffl( HCMUX_GHB_CB_setup, HCMUX_GHB_CB_setup_pairs, HCMUX_WAIT_OFF);
				hcmuxonl( HCMUX_GHC_CC_setup, HCMUX_GHC_CC_setup_pairs, HCMUX_WAIT_OFF);
			break;
		}
		lwait( 4 MSEC );

		//////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

		for( i_level=1; i_level<16; i_level++ )
		{
			if( i_level == 1 || i_level == 2 || i_level == 3 || i_level == 4 || i_level == 7 || i_level == 8 || i_level == 14 || i_level == 15 )
			{
				custMap.config8.bcom.IHF1 = i_level;
				custMap.config8.bcom.IHR1 = i_level;
				custMap.config9.bcom.IHF2 = i_level;
				custMap.config9.bcom.IHR2 = i_level;
				serial.write( custMap.config8 );
				serial.write( custMap.config9 );
				serial.run();
				
				// Set GHx high
				switch (GHx_output)
				{
					case 0:	
						//////////////////////////////////////
						//	                           H H H
						//	                           A B C
						//	                           |L|L|L
						//							   |A|B|C
						dpinforce("GATE_CONTROL_ALL", "100000", DIG_HI, DIG_LO, MS_ALL );
					break;
				
					case 1:	
						//////////////////////////////////////
						//	                           H H H
						//	                           A B C
						//	                           |L|L|L
						//							   |A|B|C
						dpinforce("GATE_CONTROL_ALL", "001000", DIG_HI, DIG_LO, MS_ALL );
						break;
					
					case 2:	
						//////////////////////////////////////
						//	                           H H H
						//	                           A B C
						//	                           |L|L|L
						//							   |A|B|C
						dpinforce("GATE_CONTROL_ALL", "000010", DIG_HI, DIG_LO, MS_ALL );
						break;
				}	

				// Set GHx low
				lwait( 100 );
				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
				lwait( 100 );

				// Set GHx high
				switch (GHx_output)
				{
					case 0:	
						//////////////////////////////////////
						//	                           H H H
						//	                           A B C
						//	                           |L|L|L
						//							   |A|B|C
						dpinforce("GATE_CONTROL_ALL", "100000", DIG_HI, DIG_LO, MS_ALL );
					break;
				
					case 1:	
						//////////////////////////////////////
						//	                           H H H
						//	                           A B C
						//	                           |L|L|L
						//							   |A|B|C
						dpinforce("GATE_CONTROL_ALL", "001000", DIG_HI, DIG_LO, MS_ALL );
						break;
					
					case 2:	
						//////////////////////////////////////
						//	                           H H H
						//	                           A B C
						//	                           |L|L|L
						//							   |A|B|C
						dpinforce("GATE_CONTROL_ALL", "000010", DIG_HI, DIG_LO, MS_ALL );
						break;
				}	

				lwait( 100 );
				sp100set( Gate_SPU, SP_DRV_16BIT, -1*(vreg), SP_30V, SP_1A );	//0V

				lwait( 1 MSEC );

				sp100mi( Gate_SPU, SP_MV_1X, SP_MI_1X, 21, 11 );
				groupgetresults ( results, NUM_SITES );

				// ISlew_Vreg13p5V_GH<X>_ILR1_<Y>_0V );
				// ISlew_Vreg8p5V_GH<X>_ILR1_<Y>_0V );
				msLogResultAll (dsIdx++, results );
				if(fastBin()) return;
			}
		}
		
		sp100set( Gate_SPU, SP_OFF, 0.0, SP_30V, SP_1A );	
		lwait(3 MS );
		//////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );	
		lwait( 5 MS );
			
		if (fastBin()) return;	
	}	// end GHx_output loop
	hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_ON );

	sp100set( Vreg_SPU, SP_OFF, vreg, SP_100V, SP_500MA );
	lwait( 1 MS );
	apu12set( VREG_APU_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait( 1 MS );

	gpropenm(	GPM_HCM13TOH_ONLYORH_AND_L_GP,
				GPM_HCM15TOH_ONLYORH_AND_L_GP,
				GPM_MPUTOGNDORDIFF_GP );
	gpropenk(	GPK_SPUATOGNDORDIFF_GP, GPM_UP4_SPUD_GP );
	cbitopen(	C5_MTXDISC_OR_MPU_HCM_GP,
				C23_HCMTOCX_OR_SX_GP);

	matoffl(	SPU0_MPUH_SPU2HL_MPUHL, FALSE	);
	lwait(3 MSEC);	// for CBIT relays


}

void	slew_currents_ton_toff( int &dsIdx )
{
	RESULTS_STR fallTimeResults[NUM_SITES],
				riseTimeResults[NUM_SITES];

	double	vreg		= 15.5,
			gate_hi,
			gate_lo,
			ipeak,
			dv,
			cdv,
			slew_currents[NUM_SITES][6][2][5];	//[site][output][on_off][code]

	char	*start_DCgp, *stop_DCgp, *Dpat1;

	int tst_cnt,
		site,
		QTMU_GP = DIG_QTMU_DIGQTMU_GP,
		sim_codes[5] = { 1, 2, 4, 8, 15 },
		dsidx_temp,
		code,
		on_off;

	if( product == A491061 )
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	}

	cbitclose(	C21_GHXTOAPU_HCM_OR_DPIN_GP,
				C22_GLXTOAPU_HCM_OR_DPIN_GP	);
	cbitopen( C6_DPINTOGXYDIV_OR_DIRECT_GP );

	Disable_QnA_WD();

	custMap.Mask0.frame.fields.content = 0xFFF;	//mask all faults
	custMap.Mask1.frame.fields.content = 0xFFF; //mask all faults
	custMap.Mask2.frame.fields.content = 0xFFF; //mask all faults
	custMap.SOFault0.frame.fields.content = 0;	//do not stop on fault
	custMap.SOFault1.frame.fields.content = 0;	//do not stop on fault
	custMap.config7.bcom.THF = 0xF;
	custMap.config7.bcom.THR = 0xF;
	custMap.config8.bcom.IHF1 = 1;	//1,2,4,8,15
	custMap.config8.bcom.IHR1 = 1;	//1,2,4,8,15
	custMap.config9.bcom.IHF2 = 1;	//1,2,4,8,15
	custMap.config9.bcom.IHR2 = 1;	//1,2,4,8,15
	custMap.config11.bcom.ILF1 = 1;	//1,2,4,8,15
	custMap.config11.bcom.ILR1 = 1;	//1,2,4,8,15
	custMap.config12.bcom.ILF2 = 1; //1,2,4,8,15
	custMap.config12.bcom.ILR2 = 1; //1,2,4,8,15
	custMap.config10.bcom.TLF = 0xF;
	custMap.config10.bcom.TLR = 0xF;

	
	serial.write( custMap.Mask0 );
	serial.write( custMap.Mask1 );
	serial.write( custMap.Mask2 );
	serial.write( custMap.SOFault0 );
	serial.write( custMap.SOFault1 );
	serial.write( custMap.config7 );
	serial.write( custMap.config8 );
	serial.write( custMap.config9 );
	serial.write( custMap.config10 );
	serial.write( custMap.config11 );
	serial.write( custMap.config12 );
	
	serial.run();
	lwait( 2 MS );

	qtmumode( QTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );

	/////////////////////////////////////// Gate Rise Fall Times Starts Here ///////////////////////////////////	
	cbitclose(	C56_CAPDISC_OR_GHX_GP, C58_CAPDISC_OR_GLX_GP );
	lwait(2 MSEC);

	gate_hi = 0.80*vreg/2.0;
	gate_lo = 0.20*vreg/2.0;


	for(tst_cnt = 0; tst_cnt < 6; tst_cnt++)
	{
		for( code = 0; code<5; code++ )
		{
		
			custMap.config8.bcom.IHF1 = sim_codes[code];	//1,2,4,8,15
			custMap.config8.bcom.IHR1 = sim_codes[code];	//1,2,4,8,15
			custMap.config9.bcom.IHF2 = sim_codes[code];	//1,2,4,8,15
			custMap.config9.bcom.IHR2 = sim_codes[code];	//1,2,4,8,15
			custMap.config11.bcom.ILF1 = sim_codes[code];	//1,2,4,8,15
			custMap.config11.bcom.ILR1 = sim_codes[code];	//1,2,4,8,15
			custMap.config12.bcom.ILF2 = sim_codes[code];	//1,2,4,8,15
			custMap.config12.bcom.ILR2 = sim_codes[code];	//1,2,4,8,15
			
			serial.write( custMap.config8 );
			serial.write( custMap.config9 );
			serial.write( custMap.config11 );
			serial.write( custMap.config12 );			
			serial.run();

			switch(tst_cnt)
			{
			case 0:// GHA
				cbitclose(	C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP, C9_DPINMUXTOGLB_OR_GLA_GLC_GP  );
				cbitopen(	C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_GP, C10_DPINMUXTOGLA_OR_GLB_GLC_GP );
				lwait( 2 MS );
				
				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "100000", DIG_HI, DIG_LO, MS_ALL );
				start_DCgp = "GHx";
				stop_DCgp = "GHx";
				//////////////////////////////////////
				//	                       H H H
				//	                       A B C
				//	                       |L|L|L
				//                         |A|B|C
				Dpat1 =					  "100000";// Fall
				break;
			case 1:// GLA
				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "010000", DIG_HI, DIG_LO, MS_ALL );
				start_DCgp = "GLx";
				stop_DCgp = "GLx";
				//////////////////////////////////////
				//	                       H H H
				//	                       A B C
				//	                       |L|L|L
				//                         |A|B|C
				Dpat1 =					  "010000";// Fall
				break;

			case 2:// GHB
				cbitopen(	C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP, C9_DPINMUXTOGLB_OR_GLA_GLC_GP  );
				cbitclose(	C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_GP, C10_DPINMUXTOGLA_OR_GLB_GLC_GP );
				lwait ( 2 MSEC );
				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "001000", DIG_HI, DIG_LO, MS_ALL );
				start_DCgp = "GHx";
				stop_DCgp = "GHx";
				//////////////////////////////////////
				//	                       H H H
				//	                       A B C
				//	                       |L|L|L
				//                         |A|B|C
				Dpat1 =					  "001000";// Fall
				break;
			case 3:// GLB
				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "000100", DIG_HI, DIG_LO, MS_ALL );
				start_DCgp = "GLx";
				stop_DCgp = "GLx";
				//////////////////////////////////////
				//	                       H H H
				//	                       A B C
				//	                       |L|L|L
				//                         |A|B|C
				Dpat1 =					  "000100";// Fall
				break;

			case 4:// GHC
				cbitclose(	C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP, C9_DPINMUXTOGLB_OR_GLA_GLC_GP  );
				lwait( 2 MSEC);
				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "000010", DIG_HI, DIG_LO, MS_ALL );
				start_DCgp = "GHx";
				stop_DCgp = "GHx";
				//////////////////////////////////////
				//	                       H H H
				//	                       A B C
				//	                       |L|L|L
				//                         |A|B|C
				Dpat1 =					  "000010";// Fall
				break;
			case 5:// GLC
				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "000001", DIG_HI, DIG_LO, MS_ALL );
				start_DCgp = "GLx";
				stop_DCgp = "GLx";
				//////////////////////////////////////
				//	                       H H H
				//	                       A B C
				//	                       |L|L|L
				//                         |A|B|C
				Dpat1 =					  "000001";// Fall
				break;
			}// end switch

			lwait(1 MS);
			// Measure fall time
			
			if(temperature== COLD)
			{	
				dpinrcvset(start_DCgp, DPIN_RCV_IO, gate_hi-0.18, gate_lo+0.18, MS_ALL );		//Ativoot: high offset and noise at site4.
			}
			else
			{	
				dpinrcvset(start_DCgp, DPIN_RCV_IO, gate_hi-0.15, gate_lo+0.15, MS_ALL );		//Ativoot: high offset and noise at site4.
			}
			qtmustart( QTMU_GP, start_DCgp, QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );
			qtmustop( QTMU_GP, stop_DCgp, QTMU_RCVL, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );

			qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );

			//////////////////////////////////////
			//	                           H H H
			//	                           A B C
			//	                           |L|L|L
			//							   |A|B|C
			dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
			lwait(1 MS);	
			
			qtmumt( QTMU_GP, QTMU_READTIME, 10, -1, -1, 1 );
			groupgetresults( fallTimeResults, NUM_SITES );	
			
			FOR_EACH_SITE( site )
			{
				if (fallTimeResults[site].value < 1.0)
					fallTimeResults[site].value = 10.0;
				else if (fallTimeResults[site].value > 100000)
					fallTimeResults[site].value = 1000;

				dv = 2* (gate_hi-gate_lo);
				cdv=GxyCapValue[site][tst_cnt]*dv;	// A = 33 nF*dv/nsec

				ipeak = 1E3 * cdv / fallTimeResults[site].value;
				slew_currents[site][tst_cnt][0][code] = ipeak;
			}
			
			// Measure rise time
			//dpinrcvset(start_DCgp, DPIN_RCV_IO, gate_hi-0.1, gate_lo+0.1, MS_ALL );
			dpinrcvset(start_DCgp, DPIN_RCV_IO, gate_hi-0.02, gate_lo+0.02, MS_ALL );//JMV DEBUG ONLY FROM +/-0.1 TO +/-0.02
			qtmustart( QTMU_GP, start_DCgp, QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
			qtmustop( QTMU_GP, stop_DCgp, QTMU_RCVH, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );

			qtmuarm( QTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );

			dpinforce("GATE_CONTROL_ALL", Dpat1, DIG_HI, DIG_LO, MS_ALL);

			qtmumt( QTMU_GP, QTMU_READTIME, 10, -1, -1, 1 );
			
			groupgetresults( riseTimeResults, NUM_SITES );

			FOR_EACH_SITE( site )
			{
				if (riseTimeResults[site].value < 1.0)
					riseTimeResults[site].value = 10.0;
				else if (riseTimeResults[site].value > 100000)
					riseTimeResults[site].value = 1000;

				dv = 2* (gate_hi-gate_lo);
				cdv=GxyCapValue[site][tst_cnt]*dv;	// A = 33 nF*dv/nsec

				ipeak = -1E3 * cdv / riseTimeResults[site].value;
				slew_currents[site][tst_cnt][1][code] = ipeak;
			}

			dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
			lwait		( 1 MSEC);
		}

	}// end for(tst_cnt = 0; tst_cnt < 6; tst_cnt++)

	dsidx_temp = dsIdx;
	//Use correctionfactor base on GRR result for 491701// AMTC 8 June 20
	#define temp 3
	#define Islaw_output 3
	#define output_code 5
					   																	 
	//double Islew_Igs_off_Code_GLx_correction_factors[temp][NUM_SITES][Islaw_output][output_code] = {	 //GLA				//GLB				//GLC 
	//																								 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site0 //ROOM 
	//																								 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site1 //ROOM 
	//																								 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site2 //ROOM 
	//																								 0, 0, 0, 0, 0,	    0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site3 //ROOM 

	//																								 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site0 //COLD
	//																								 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site1 //COLD
	//																								 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site2 //COLD
	//																								 0, 0, 0, 0, 0,	    0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site3 //COLD

	//																								 0, 0, 0, 0, 0,		0, 1, 1, 1, 0,		1, 3, 3, 7, 12,		//Site0 //HOT
	//																								 0, 1, 1, 0, 0,		0, 0, 0, 0, 0,		-1, -1, -3, -4, -6, //Site1 //HOT
	//																								 0, 1, 17, 29, 48,  0, 0, 0, 0, 0,		0, 0, 1, 2, 15,		//Site2 //HOT
	//																								 0, 0, 16, 28, 44,	0, 0, 16, 67, 84,	1, 2, 19, 33, 54,   //Site3 //HOT
	//																								};

	//double Islew_Igs_off_Code_GHx_correction_factors[temp][NUM_SITES][Islaw_output][output_code] = {	 //GHA				//GHB				//GHC 
	//																								 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site0 //ROOM 
	//																								 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site1 //ROOM 
	//																								 0, 0, 0, 0, 45,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site2 //ROOM 
	//																								 0, 0, 0, 0, 0,	    0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site3 //ROOM 

	//																								 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site0 //COLD
	//																								 0, 0, 0, 0, 0,		0, 0, 0, 30, 50,	0, 0, 0, 0, 50,		//Site1 //COLD
	//																								 0, 0, 30, 30, 50,	0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site2 //COLD
	//																								 0, 0, 0, 0, 0,		0, 0, 30, 30, 50,	0, 0, 10, 30, 50,	//Site3 //COLD

	//																								 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site0 //HOT
	//																								 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site1 //HOT
	//																								 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site2 //HOT
	//																								 0, 0, 0, 0, 0,	    0, 0, 0, 0, 0,		0, 0, 16, 67, 84,		//Site3 //HOT
	//																								};



//====================================================================JMVILLANUEVA DEBUG=========================================///////////////////////////////////////////////
	double Islew_Igs_off_Code_GLx_correction_factors[temp][NUM_SITES][Islaw_output][output_code] = {	 //GLA				//GLB				//GLC 
																									 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site0 //ROOM 
																									 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site1 //ROOM 
																									 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site2 //ROOM 
																									 0, 0, 0, 0, 0,	    0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site3 //ROOM 

																								     0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site0 //ROOM 
																									 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site1 //ROOM 
																									 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site2 //ROOM 
																									 0, 0, 0, 0, 0,	    0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site3 //ROOM 

																									 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site0 //ROOM 
																									 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site1 //ROOM 
																									 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site2 //ROOM 
																									 0, 0, 0, 0, 0,	    0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site3 //ROOM 
																									};

	double Islew_Igs_off_Code_GHx_correction_factors[temp][NUM_SITES][Islaw_output][output_code] = {	 //GHA				//GHB				//GHC 
																									 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site0 //ROOM 
																									 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site1 //ROOM 
																									 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site2 //ROOM 
																									 0, 0, 0, 0, 0,	    0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site3 //ROOM 

																									 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site0 //ROOM 
																									 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site1 //ROOM 
																									 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site2 //ROOM 
																									 0, 0, 0, 0, 0,	    0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site3 //ROOM 

																									 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site0 //ROOM 
																									 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site1 //ROOM 
																									 0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site2 //ROOM 
																									 0, 0, 0, 0, 0,	    0, 0, 0, 0, 0,		0, 0, 0, 0, 0,		//Site3 //ROOM 
																									};


//===============================================JMVILLANUEVA DEBUG===================================================================///////////////////////////////////////////////


	int i=0;
	FOR_EACH_SITE( site )
	{
		dsIdx = dsidx_temp;		
		for( on_off = 0; on_off<2; on_off++ )			//off=0, on=1
		{
			i=0;
			for(tst_cnt = 1; tst_cnt < 6; tst_cnt+=2 )	//GLA, GLB, GLC
			{	
				for( code = 0; code<5; code++ )			//1,2,4,8,15
				{
					if(on_off==0)
					{
						msLogResult( site, dsIdx++, slew_currents[site][tst_cnt][on_off][code] + Islew_Igs_off_Code_GLx_correction_factors[temperature-1][site][i][code]);
					}
					else
					{
						msLogResult( site, dsIdx++, slew_currents[site][tst_cnt][on_off][code]);
					}
				}
				i++;
			}
		}
		for( on_off = 0; on_off<2; on_off++ )			//off=0, on=1
		{
			i=0;
			for(tst_cnt = 0; tst_cnt < 6; tst_cnt+=2 )	//GHA, GHB, GHC
			{
				for( code = 0; code<5; code++ )			//1,2,4,8,15
				{
					if(on_off==0)
					{
						msLogResult( site, dsIdx++, slew_currents[site][tst_cnt][on_off][code] + Islew_Igs_off_Code_GHx_correction_factors[temperature-1][site][i][code] );
					}
					else
					{
						msLogResult( site, dsIdx++, slew_currents[site][tst_cnt][on_off][code] );
					}
				}
				i++;
			}
		}
	}

	if(fastBin()) return;

	cbitopen(	C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP, C9_DPINMUXTOGLB_OR_GLA_GLC_GP, C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_GP, C10_DPINMUXTOGLA_OR_GLB_GLC_GP,
				C56_CAPDISC_OR_GHX_GP, C58_CAPDISC_OR_GLX_GP, C21_GHXTOAPU_HCM_OR_DPIN_GP, C22_GLXTOAPU_HCM_OR_DPIN_GP );
	cbitclose( C6_DPINTOGXYDIV_OR_DIRECT_GP );
}
