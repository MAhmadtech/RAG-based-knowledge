#include	"includes.h"

//#define		DISABLE_Rpull_DATALOGS	YES

// Note: Using non-DSP for this test changed 192-msec test into 227-msec test (single-site, Pent4 3.0GHz ).
//		 Keeping it DSP-enabled.

int HCM_Rdson_pattern( int &DSIndex );	
int RDSon_meas_single( int &DSIndex );

// Test Function: Gate_RDSON
ETS_PRGFLOW_FUNC Gate_RDSON( int DSIndex, LPCTSTR TestLabel )
{
	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );
		
	if( location == PROBETEST )
		return( msSiteStat( MS_ALL ) );

	int				QMS2_GP = CS1O_QMS_GP,
					GLx_output,
					GHx_output,
					Gxy_output,
					site, i;

	double			i_max	= 150,		// mA, spec condition
					pulldown, hyst[NUM_SITES], *awg_array;

	RESULTS_STR results[NUM_SITES], results3[6*NUM_SITES], results4[6*NUM_SITES], results_fall[NUM_SITES], results_rise[NUM_SITES];

	SPU_TYPE	Gate_SPU, VBRG_SPU;

	Gate_SPU = SPU_C_GP;

	gprclosem (	GPM_MPUTOGNDORDIFF_GP,			// Float MPU\HCM lines
				GPM_HCM13TOH_ONLYORH_AND_L_GP,
				GPM_HCM15TOH_ONLYORH_AND_L_GP );

	cbitclose(	C32_QMSTOMUX_OR_MTX_GP, C5_MTXDISC_OR_MPU_HCM_GP, C23_HCMTOCX_OR_SX_GP );
			  
	maton(SPUC_H_MATIN_GP,MPUH_QMS_MTX_MAT_GP, FALSE );
	maton(SPUC_L_MATIN_GP,MPUL_QMS_MTX_MAT_GP, FALSE );

	gprclosek(  GPK_SPUCTOGNDORDIFF_GP,
				GPK_QMS2TOGNDORDIFF_GP);

	lwait(3 MSEC);	// for CBIT relays

	apu12setcapload( VREG_APU_GP, APU12_FV, VREG_VQUIET, APU12_30V, APU12_100MA, 1.5*Tramp( VREG_VQUIET, 100, 2.3), APU12_PIN_TO_VI );

	//////////////////////////////////////
	// Power-up the DUT
	if( product == A491061 )
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	}

	lwait( 1 MS );

	Disable_QnA_WD();

	custMap.Mask0.frame.fields.content = 0xFFF;	//mask all faults
	custMap.Mask1.frame.fields.content = 0xFFF; //mask all faults
	custMap.Mask2.frame.fields.content = 0xFFF; //mask all faults
	custMap.SOFault0.frame.fields.content = 0;	//do not stop on fault
	custMap.SOFault1.frame.fields.content = 0;	//do not stop on fault

	custMap.config7.bcom.THF = 0;//15;
	custMap.config7.bcom.THR = 0;//15;
	custMap.config10.bcom.TLF = 0;//15;
	custMap.config10.bcom.TLR = 0;//15;
	custMap.config5.bcom.CPM = 3;
	custMap.config8.bcom.IHF1 = 0;
	custMap.config8.bcom.IHR1 = 0;
	custMap.config9.bcom.IHF2 = 0;
	custMap.config9.bcom.IHR2 = 0;

	serial.write( custMap.Mask0 );
	serial.write( custMap.Mask1 );
	serial.write( custMap.Mask2 );
	serial.write( custMap.SOFault0 );
	serial.write( custMap.SOFault1 );
	serial.write( custMap.config7 );
	serial.write( custMap.config10 );
	serial.write( custMap.config8 );
	serial.write( custMap.config9 );
	serial.write( custMap.config5 );
	serial.run();

	// Old pattern
	if( 0 )
		HCM_Rdson_pattern( DSIndex );
	else
		RDSon_meas_single( DSIndex );

	lwait( 2 MSEC );	

	if( product == A491061 )
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	}

	///////////////////////////////////////
	// Passive Pulldown done at VBB=0
	apu12set(VREG_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_EEPROM, 12, 2.3), APU12_PIN_TO_VI );
	if( product == A491061 )
	{
		apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( OOR_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	}
		
	//discharge Cx
	hcmuxon( MPUX_1_HCM_GP, HCMxA_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// CA
	hcmuxon( MPUX_1_HCM_GP, HCMxB_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// CB
	hcmuxon( MPUX_1_HCM_GP, HCMxC_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// CC
	hcmuxon( MPUX_3_HCM_GP, HCMxD_Relay, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );	// Vreg
	lwait( 5 MS );	//discharge Cx

	apu12set(VREG_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	gpropenm (	GPM_MPUTOGNDORDIFF_GP,			// Float MPU\HCM lines
				GPM_HCM13TOH_ONLYORH_AND_L_GP,
				GPM_HCM15TOH_ONLYORH_AND_L_GP );

	cbitopen(	C32_QMSTOMUX_OR_MTX_GP, 
				C5_MTXDISC_OR_MPU_HCM_GP, 
				C19_APUTOGHA_OR_HA_GP, 
				C20_APUTOGHC_TO_HC_GP,
				C1_VREGCPCAPTODISCHARGE_OR_VREGCP_GP, 
				C2_VCPCPCAPTODISCHARGE_OR_VCPCP_GP );

	matoff(SPUC_H_MATIN_GP,MPUH_QMS_MTX_MAT_GP, FALSE );
	matoff(SPUC_L_MATIN_GP,MPUL_QMS_MTX_MAT_GP, FALSE );

	gpropenk( GPK_SPUCTOGNDORDIFF_GP,
			  GPK_QMS2TOGNDORDIFF_GP );	

	//hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
	lwait( 1 MS );
	apu12set(VREG_APU_GP, APU12_FV, 0.1, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	////////////////////////////////////////
	//	GHx Output, Passive Pull-down @ 0.1V
	apu12set( APU_GXY_GP, APU12_FV, 0.1, APU12_10V, APU12_100UA , APU12_PIN_TO_VI );
	lwait( 100 MSEC );
	apu12mi( APU_GXY_GP, APU12_MI_10X , 21 , 13.0 );

	groupgetresults(results3, 6*NUM_SITES);

	apu12set( APU_GXY_GP, APU12_FV, 0.00, APU12_10V, APU12_100UA , APU12_PIN_TO_VI );
	lwait( 1 MS );
	apu12set( APU_GXY_GP, APU12_OFF, 0.0, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );
	apu12set(VREG_APU_GP, APU12_OFF, 0.1, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	FOR_EACH_SITE(site)
	{
		for( Gxy_output = 0; Gxy_output < 6; ++Gxy_output )
		{
			if (results3[Gxy_output + 6*site].value < 1E-9)	// 1 pA
				results3[Gxy_output + 6*site].value = 1E-9;
			pulldown = (0.10 / results3[Gxy_output + 6*site].value)*1E-3;	//change to MegaOhms
#if !defined(DISABLE_Rpull_DATALOGS) || !DISABLE_Rpull_DATALOGS
			msLogResult( site, (DSIndex + Gxy_output), pulldown );
#endif
		}
	}
	DSIndex+=6;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if (fastBin()) return( msSiteStat( MS_ALL ) );

	apu12set(VBB_APU_GP, APU12_FV, 0.8, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set(VREG_APU_GP, APU12_FV, 0.8, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	/////////////////////////////////
	//	GHx Output, Passive Pull-down @ 500uA
	apu12set( APU_GXY_GP, APU12_FI, 0.5, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
	lwait( 15 MSEC );
	apu12mv( APU_GXY_GP, 21, 13.0 );
	groupgetresults( results3, 6*NUM_SITES );

	apu12set( APU_GXY_GP, APU12_FV, 0.00, APU12_10V, APU12_1MA , APU12_PIN_TO_VI );
	lwait( 1 MS );
	apu12set( APU_GXY_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	FOR_EACH_SITE(site)
	{
		for( Gxy_output = 0; Gxy_output < 6; ++Gxy_output )
		{
			pulldown = results3[Gxy_output + 6*site].value / 0.5 ;
#if !defined(DISABLE_Rpull_DATALOGS) || !DISABLE_Rpull_DATALOGS
			msLogResult( site, (DSIndex + Gxy_output), pulldown );
#endif
		}
	}
	DSIndex+=6;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if (fastBin()) return( msSiteStat( MS_ALL ) );

	//cbitclose( C27_SPUDISC_OR_CX_SX_GP );//SPU on Cx

	lwait( T_RELAY_CLOSE );
	//Note: We might need to use APU to force S pin to ground if Opto is too much IR
	apu12set(VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set(VREG_APU_GP, APU12_FV, 4.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	lwait( 2 MSEC );

	//sp100set( SPU_B_GP, SP_FV, 3.0, SP_10V, SP_2MA );	//CA
	//sp100set( SPU_C_GP, SP_FV, 3.0, SP_10V, SP_2MA );	//CB
	//sp100set( SPU_D_GP, SP_FV, 3.0, SP_10V, SP_2MA );	//CC

	lwait( 2 MSEC );

	/////////////////////////////////
	//	GHx Output, Active Pulldown
	apu12set( APU_GXY_GP, APU12_FI, 1, APU12_3p6V, APU12_1MA , APU12_PIN_TO_VI );
	lwait( 15 MSEC );
	apu12mv( APU_GXY_GP, 4000, 13.0 );
	groupgetresults( results3, 6*NUM_SITES );

	apu12set( APU_GXY_GP, APU12_FV, 0.00, APU12_3p6V, APU12_1MA , APU12_PIN_TO_VI );
	lwait( 1 MS );
	apu12set( APU_GXY_GP, APU12_OFF, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	FOR_EACH_SITE(site)
	{
		for( Gxy_output = 0; Gxy_output < 6; ++Gxy_output )
		{
			pulldown = results3[Gxy_output + 6*site].value / (1.0*1E-3) ;	//convert mA to A since dlog is in Ohms
#if !defined(DISABLE_Rpull_DATALOGS) || !DISABLE_Rpull_DATALOGS
			msLogResult( site, (DSIndex + Gxy_output), pulldown );
#endif
		}
	}
	DSIndex+=6;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	if (fastBin()) return( msSiteStat( MS_ALL ) );
	
	apu12set(VREG_APU_GP, APU12_OFF, 2.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	cbitclose( 	C1_VREGCPCAPTODISCHARGE_OR_VREGCP_GP, 
				C2_VCPCPCAPTODISCHARGE_OR_VCPCP_GP  );
	lwait( 3 MS );
	//sp100set( SPU_B_GP, SP_OFF, 2.0, SP_10V, SP_2MA );	//CA
	//sp100set( SPU_C_GP, SP_OFF, 2.0, SP_10V, SP_2MA );	//CB
	//sp100set( SPU_D_GP, SP_OFF, 2.0, SP_10V, SP_2MA );	//CC
	
	//cbitopen( C27_SPUDISC_OR_CX_SX_GP );//SPU on Cx

//mcumode( MCU_CH0, MCU_CLK, 500, MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
//dpinperiod( 5 );

	///////////////////////////////////////////////////
	// clean up
	///////////////////////////////////////////////////

	apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );
	apu12set(VREG_APU_GP, APU12_FV, 14.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	if( product == A491061 )
	{
		apu12set( OOR_APU_GP, APU12_FV, 3.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	}

	lwait( 1 MS );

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

	if( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		///////////////////////////////////////////////////
		// VBRG Open Threshold
		///////////////////////////////////////////////////
		apu12set( RESETN_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set(VREG_APU_GP, APU12_OFF, 14.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
		apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );
		cbitclose( C49_VBRGTOVBB_OR_DISC_GP, C14_APUTOEPAD_OR_SDO_GP );
		maton(SPUC_H_MATIN_GP,VBRG_MTX_MAT_GP, FALSE );
		lwait( 1 MS );

		VBRG_SPU = SPU_C_GP;
		
		apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );
		sp100set( VBRG_SPU, SP_FV, VBB_NOM, SP_30V, SP_100MA );
		apu12set(VREG_APU_GP, APU12_FV, 14.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
		dpinviset( "GHx", DPIN_LOAD, DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source
		apu12set( SDO_APU_GP, APU12_FI, -0.01, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	//for capture

		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

		lwait( 1 MS );
		Test_Mode_Key();	// unlock the test mode registers
		lwait( 1 MS );

		for( i=0; i<4; i++ )
		{
			tmMap.dtmux.b.tmux_sel = MON_VBRG_UV;
			serial.write( tmMap.dtmux );

			custMap.config4.b7.VTB = i;
			serial.write( custMap.config4 );
			
			serial.run();

			switch( i )
			{
			case 0:
				sp100set( VBRG_SPU, SP_FVAWG, VBRG_6V_AWG_Data[0], SP_30V, SP_100MA );
				sp100awgselect( VBRG_SPU, VBRG_6V_AWG );
				awg_array = VBRG_6V_AWG_Data;
				break;
			case 1:
				sp100set( VBRG_SPU, SP_FVAWG, VBRG_7V_AWG_Data[0], SP_30V, SP_100MA );
				sp100awgselect( VBRG_SPU, VBRG_7V_AWG );
				awg_array = VBRG_7V_AWG_Data;
				break;
			case 2:
				sp100set( VBRG_SPU, SP_FVAWG, VBRG_8V_AWG_Data[0], SP_30V, SP_100MA );
				sp100awgselect( VBRG_SPU, VBRG_8V_AWG );
				awg_array = VBRG_8V_AWG_Data;
				break;
			case 3:
				sp100set( VBRG_SPU, SP_FVAWG, VBRG_9V_AWG_Data[0], SP_30V, SP_100MA );
				sp100awgselect( VBRG_SPU, VBRG_9V_AWG );
				awg_array = VBRG_9V_AWG_Data;	
				break;
			}

			apu12setwhereat(SDO_APU_GP , 1, 280, 1.5, APU12_ABOVE_THRESH, 281, 560, 1.5, APU12_BELOW_THRESH );
			mcuconnect( MCU_CH0, "GROUP%d, GROUP%d", VBRG_SPU, SDO_APU_GP );
		
			mcurun( VBRG_SEQ, MCU_NODIGITAL );

			apu12getwhereat( SDO_APU_GP, APU12_THRESHOLD1 );
			groupgetresults( results_fall, NUM_SITES );

			apu12getwhereat( SDO_APU_GP, APU12_THRESHOLD2 );
			groupgetresults( results_rise, NUM_SITES );

			FOR_EACH_SITE( site )
			{
				if( results_fall[site].value >0 && results_fall[site].value < 280 )
					results_fall[site].value = awg_array[ (int) results_fall[site].value ];
				else
					results_fall[site].value = -1;

				if( results_rise[site].value >281 && results_rise[site].value < 560 )
					results_rise[site].value = awg_array[ (int) results_rise[site].value ];
				else
					results_rise[site].value = -1;

				hyst[site] = (results_rise[site].value - results_fall[site].value)*1E3;

			}

			msLogResultAll( DSIndex++, results_fall );
			if (fastBin()) return( msSiteStat( MS_ALL ) );

			msLogResultAll( DSIndex++, results_rise );
			if (fastBin()) return( msSiteStat( MS_ALL ) );

			FOR_EACH_SITE( site )
			{
				msLogResult( site, DSIndex, hyst[site] );
			}
			DSIndex++;
			if (fastBin()) return( msSiteStat( MS_ALL ) );

			apu12setwhereat(SDO_APU_GP , -1, -1, 1.5, APU12_ABOVE_THRESH, -1, -1, 1.5, APU12_BELOW_THRESH );
			mcuconnect( MCU_CHLOFF, "GROUP%d, GROUP%d", VBRG_SPU, SDO_APU_GP );

		}
			
		dpinviset( "GHx", DPIN_OFF, DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source
		apu12set( SDO_APU_GP, APU12_OFF, -0.01, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );	//for capture
		apu12set(VREG_APU_GP, APU12_OFF, 14.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
		sp100setcapload( VBRG_SPU, SP_FV, 0.0, SP_30V, SP_100MA, 2 );
		apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );
		lwait( 1 MS );
		cbitopen( C49_VBRGTOVBB_OR_DISC_GP, C14_APUTOEPAD_OR_SDO_GP );
		matoff(SPUC_H_MATIN_GP,VBRG_MTX_MAT_GP, FALSE );
		lwait( 1 MS );

		VBRG_SPU = SPU_C_GP;
		
		apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 12, 2.3), APU12_PIN_TO_VI );
		apu12set(VREG_APU_GP, APU12_FV, 14.5, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		
		lwait( 1 MS );
		Test_Mode_Key();	// unlock the test mode registers
		lwait( 1 MS );

	}

	return( msSiteStat( MS_ALL ) );
} // END_ETS_PRGFLOW_FUNC

int HCM_Rdson_pattern( int &DSIndex )	
{

	int				QMS2_GP = CS1O_QMS_GP,
					GLx_output,
					GHx_output,
					Gxy_output,
					site, i;

	double			i_max	= 150,		// mA, spec condition
					pulldown, hyst[NUM_SITES], *awg_array;

	SPU_TYPE		Gate_SPU, VBRG_SPU;

	Gate_SPU = SPU_C_GP;

	RESULTS_STR results[NUM_SITES], results3[6*NUM_SITES], results4[6*NUM_SITES], results_fall[NUM_SITES], results_rise[NUM_SITES];

//	dspmode( Gate_SPU, DSP_SP100, SP100_ON );
//mcumode( MCU_CH0, MCU_CLK, 1000, MCU_CLKA, MCU_TRIGNORMAL, 0.0 );
//dpinperiod( 10 );

	hcmuxon( MPUH_2_HCM_GP, HCM_GLA_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	hcmuxon( MPUX_3_HCM_GP, HCM_LSSA_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );

	mcuconnect( MCU_CH0, "GROUP%d, GROUP%d",Gate_SPU, QMS2_GP );
	mcuconnect( MCU_CH5, "HCMUX" );

	sp100set( Gate_SPU, SP_FIAWG, 0.0, SP_10V, SP_200MA );
	lwait (5 MSEC);

	qmsset( QMS2_GP, QMS_5V, QMS_400KHZ );
	qmsadcmode( QMS2_GP, QMS_ADC16 );

	sp100awgselect( Gate_SPU, RDSON_HCM_AWG1 );
	hcmuxacpselect( "PATTERN1ACP" , 0, 0, 0 );
//	sp100adcmode( Gate_SPU , SP_MV_1X, SP_MI_1X, 1 );
//	sp100clamp( Gate_SPU, 40, 40, SP_NOCLAMP, SP_NOCLAMP );

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
	lwait( 2 MS );

	// Expect clamp and overrange alarms between capture points...ignore these
	alarmset( ALARM_CLAMP, OFF );
	alarmset( ALARM_OVERRANGE, OFF );
/*
	hcmuxon( MPUH_2_HCM_GP, HCM_GLA_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	hcmuxon( MPUX_3_HCM_GP, HCM_LSSA_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	hcmuxoff( MPUH_2_HCM_GP, HCM_GLA_RELAY, HCMUX_WAIT_OFF);
	hcmuxoff( MPUX_3_HCM_GP, HCM_LSSA_RELAY, HCMUX_WAIT_OFF);

*/
	mcurun( RDSON_HCM_SEQ, "Rdson1" );
	namearray( "Rdson1 Capt", NAMEARRAY_QMS_DSP, QMS2_GP, 1 );
//	namearray( "Rdson1 vSPU", NAMEARRAY_SP100_VADC_DSP, Gate_SPU, 1 );
//	namearray( "Rdson1 iSPU", NAMEARRAY_SP100_IADC_DSP, Gate_SPU, 1 );

	if( drv.Which_Plot(	PLOT_RDSON) )
	{
		namearray( RDSON_HCM_AWG1, NAMEARRAY_SP100_AWG, Gate_SPU, 1 );
		plotoverlay( RDSON_HCM_AWG1, ADD_OVERLAY );
		dsp_dsptohost( "Rdson1 Capt", "Rdson1 Capt", 1, 1200 );
		plotoverlay( "Rdson1 Capt", SHOW_OVERLAY );
	}

	hcmuxclr(  );
	hcmuxon( MPUH_2_HCM_GP, HCM_GLA_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	hcmuxon( MPUX_3_HCM_GP, HCM_VREG_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	
	sp100awgselect( Gate_SPU, RDSON_HCM_AWG2 );
	sp100set( Gate_SPU, SP_FIAWG, 0.0, SP_10V, SP_200MA );
	hcmuxacpselect( "PATTERN2ACP" , 0, 0, 0 );

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "010000", DIG_HI, DIG_LO, MS_ALL );
	lwait( 2 MS );
	cbitclose( C23_HCMTOCX_OR_SX_GP );
	lwait( 2 MSEC );
	
	mcurun( RDSON_HCM_SEQ, "Rdson2" );

	namearray( "Rdson2 Capt", NAMEARRAY_QMS_DSP, QMS2_GP, 1 );
//	namearray( "Rdson2 SPU", NAMEARRAY_SP100_VADC_DSP, Gate_SPU, 1 );


	if( drv.Which_Plot(	PLOT_RDSON) )
	{
		namearray( RDSON_HCM_AWG2, NAMEARRAY_SP100_AWG, Gate_SPU, 1 );
		plotoverlay( RDSON_HCM_AWG2, ADD_OVERLAY );
		dsp_dsptohost( "Rdson2 Capt", "Rdson2 Capt", 1, 1200 );
		plotoverlay( "Rdson2 Capt", SHOW_OVERLAY );
	}
	
	mcuconnect( MCU_CHLOFF, "GROUP%d, GROUP%d",Gate_SPU, QMS2_GP );
	mcuconnect( MCU_CHLOFF, "HCMUX" );

	for( GLx_output = 0; GLx_output < 3; GLx_output++) 
	{
		dspaverage( "Rdson1 Capt", 104+GLx_output*200, 110+GLx_output*200 );
		groupgetresults( results, NUM_SITES);
		msScaleDataAll( 1e3, results, NUM_SITES );
		msLogResultAll( DSIndex++, results );	//Output V
		if(fastBin()) 
			return( msSiteStat( MS_ALL ) );
		
		dspaverage( "Rdson1 Capt", 161+GLx_output*200, 175+GLx_output*200 );
		groupgetresults( results, NUM_SITES);
		msScaleDataAll( 1E3/i_max, results, NUM_SITES );
		msLogResultAll( DSIndex++, results );	//Rdson
		if(fastBin()) 
			return( msSiteStat( MS_ALL ) );
	}
	
	for( GLx_output = 0; GLx_output < 3; GLx_output++) 
	{
		dspaverage( "Rdson2 Capt", 104+GLx_output*200, 110+GLx_output*200 );
		groupgetresults( results, NUM_SITES);
		msScaleDataAll( 1e3, results, NUM_SITES );
		msLogResultAll( DSIndex++, results );	//Output V
		if(fastBin()) 
			return( msSiteStat( MS_ALL ) );
		
		dspaverage( "Rdson2 Capt", 161+GLx_output*200, 175+GLx_output*200 );
		groupgetresults( results, NUM_SITES);
		msScaleDataAll( -1E3/i_max, results, NUM_SITES );
		msLogResultAll( DSIndex++, results );	//Rdson
		if(fastBin()) 
			return( msSiteStat( MS_ALL ) );
		
	}
	
	for( GHx_output = 0; GHx_output < 3; GHx_output++) 
	{
		dspaverage( "Rdson2 Capt", 704+GHx_output*200, 710+GHx_output*200 );
		groupgetresults( results, NUM_SITES);
		msScaleDataAll( 1e3, results, NUM_SITES );
		msLogResultAll( DSIndex++, results );	//Output V
		if(fastBin()) 
			return( msSiteStat( MS_ALL ) );
		
		dspaverage( "Rdson2 Capt", 761+GHx_output*200, 775+GHx_output*200 );
		groupgetresults( results, NUM_SITES);
		msScaleDataAll( 1E3/i_max, results, NUM_SITES );
		msLogResultAll( DSIndex++, results );	//Rdson
		if(fastBin()) 
			return( msSiteStat( MS_ALL ) );
		
	}
	
	for( GHx_output = 0; GHx_output < 3; GHx_output++) 
	{
		dspaverage( "Rdson1 Capt", 704+GHx_output*200, 710+GHx_output*200 );
		groupgetresults( results, NUM_SITES);
		msScaleDataAll( 1e3, results, NUM_SITES );
		msLogResultAll( DSIndex++, results );	//Output V
		if(fastBin()) 
			return( msSiteStat( MS_ALL ) );
		
		dspaverage( "Rdson1 Capt", 761+GHx_output*200, 775+GHx_output*200 );
		groupgetresults( results, NUM_SITES);
		msScaleDataAll( -1E3/i_max, results, NUM_SITES );
		msLogResultAll( DSIndex++, results );	//Rdson
		if(fastBin()) 
			return( msSiteStat( MS_ALL ) );
	}

	alarmset( ALARM_CLAMP, ON );
	alarmset( ALARM_OVERRANGE, ON );

	dpinforce("GATE_CONTROL_ALL", "------", DIG_HI, DIG_LO, MS_ALL );
	sp100set(Gate_SPU,SP_OFF, 0.0, SP_10V, SP_20UA );
//	sp100clamp( Gate_SPU, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP );
//	sp100adcmode( Gate_SPU , SP_MV_OFF, SP_MI_OFF, 1 );

	cbitopen( C23_HCMTOCX_OR_SX_GP );
	hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
	mcuconnect( MCU_CHLOFF, "GROUP%d, GROUP%d",Gate_SPU, QMS2_GP );

	qmsset( QMS2_GP, QMS_OFF, QMS_100KHZ );
	qmsadcmode( QMS2_GP, QMS_ADC_OFF );

//	dspmode( Gate_SPU, DSP_SP100, SP100_OFF );

	return SUCCESS;

}

int RDSon_meas_single( int &DSIndex )
{
	int				QMS2_GP = CS1O_QMS_GP,
					GLx_output,
					GHx_output,
					site;

	double			i_max = 150,			// mA, spec condition
					rdson[NUM_SITES];

	char			buff[50],
					*rdson_resp[11],
					*ph[] = {"A","B","C"},
					*up_dn[] = {"up","down"};

	RESULTS_STR		results[NUM_SITES];
	SPU_TYPE		Gate_SPU, VBRG_SPU;

	Gate_SPU = SPU_C_GP;

	// Initial condition for HCM
	hcmuxon( MPUH_2_HCM_GP, HCM_GLA_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	
	hcmuxon( MPUX_3_HCM_GP, HCM_LSSA_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
	lwait( 2 MS );

	// Expect clamp and overrange alarms between capture points...ignore these
	alarmset( ALARM_CLAMP, OFF );
	alarmset( ALARM_OVERRANGE, OFF );

	mcuconnect	(MCU_CH0, "GROUP%d, GROUP%d", Gate_SPU, QMS2_GP );

	sp100set( Gate_SPU, SP_FIAWG, 0.0, SP_10V, SP_200MA );
	lwait (5 MSEC);

	qmsset( QMS2_GP, QMS_5V, QMS_400KHZ );
	qmsadcmode( QMS2_GP, QMS_ADC16 );

	////////////////////////////////////////
	//	LOW SIDE (GLx) PULL DOWN first
	////////////////////////////////////////
	for( GLx_output = 0; GLx_output < 3; GLx_output++) 
	{
		switch (GLx_output)
		{
			case 0:	
				*rdson_resp = RDSON_GLA_POS_V;
			break;
			
			case 1:	
				hcmuxon( MPUH_2_HCM_GP, HCM_GLB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
				hcmuxon( MPUX_3_HCM_GP, HCM_LSSB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );

				*rdson_resp = RDSON_GLB_POS_V;
			break;
			
			case 2:	
				hcmuxon( MPUH_2_HCM_GP, HCM_GLC_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
				hcmuxon( MPUX_3_HCM_GP, HCM_LSSC_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
				
				*rdson_resp = RDSON_GLC_POS_V;
			break;
		}
		lwait(2 MS);
		//////////////
		// VOL @ 10 uA
		//////////////
		sp100set( Gate_SPU, SP_FIAWG, 0.01, SP_10V, SP_2MA );
		lwait(2 MS);
		qmsmv( QMS2_GP, QMS_PREC, 21, 11.0 );
		groupgetresults ( results, NUM_SITES );
	
		msScaleDataAll(1e3, results, NUM_SITES );
		msLogResultAll (DSIndex++, results );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		//////////////
		// RDSON
		//////////////
		sp100set(Gate_SPU, SP_FIAWG, 0.0, SP_10V, SP_200MA );
		sp100awgselect(Gate_SPU, RDSON_POS_AWG );

		mcurun		( RDSON_HCM_SINGLE_SEQ, MCU_NODIGITAL, 1 );

		//if (!Online)
		//	alarmset( ALARM_OVERRANGE, OFF );
		
		namearray	( *rdson_resp, NAMEARRAY_QMS_DSP, QMS2_GP, 1 );
		
		if( drv.Which_Plot(	PLOT_RDSON) )
		{
			namearray( RDSON_POS_AWG, NAMEARRAY_SP100_AWG, Gate_SPU, 1 );
			plotoverlay	( RDSON_POS_AWG, ADD_OVERLAY );
			sprintf				( buff, "RDS(on) Pull-%s GL%s", up_dn[1],ph[GLx_output]);	
			plotoverlaytitles	( buff, "Time");
			dsp_dsptohost(*rdson_resp,*rdson_resp,1,(sizeof(RDSON_POS_AWG_Data)/sizeof(double)));
			plotoverlay	( *rdson_resp, SHOW_OVERLAY);
		} 
		dspaverage(*rdson_resp, RDSON_SEG1+30, RDSON_SEG1+RDSON_SEG2-2);
		groupgetresults(results, NUM_SITES);

		sp100set(Gate_SPU, SP_OFF, 0.0, SP_10V, SP_200MA );
		lwait(5 MSEC);

		FOR_EACH_SITE(site)
		{
			rdson[site] = 1000 * results[site].value / i_max; // V/A, i_max is in mA
			msLogResult(site, DSIndex, rdson[site]);
		}
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if (fastBin()) return( msSiteStat( MS_ALL ) );	

		switch (GLx_output)
		{
			case 0:	
				hcmuxoff( MPUH_2_HCM_GP, HCM_GLA_RELAY, HCMUX_WAIT_OFF );	
				hcmuxoff( MPUX_3_HCM_GP, HCM_LSSA_RELAY, HCMUX_WAIT_OFF );
			break;
			case 1:	
				hcmuxoff( MPUH_2_HCM_GP, HCM_GLB_RELAY, HCMUX_WAIT_OFF );	
				hcmuxoff( MPUX_3_HCM_GP, HCM_LSSB_RELAY, HCMUX_WAIT_OFF );
			break;

			case 2:	
				hcmuxoff( MPUH_2_HCM_GP, HCM_GLC_RELAY, HCMUX_WAIT_OFF );	
				hcmuxoff( MPUX_3_HCM_GP, HCM_LSSC_RELAY, HCMUX_WAIT_OFF );
			break;
		}

		if (fastBin()) return( msSiteStat( MS_ALL ) );	
	}	// end GLx_output pulldown loop


	////////////////////////////////////////
	//	LOW SIDE (GLx) PULL UP
	////////////////////////////////////////
	for( GLx_output = 0; GLx_output < 3; GLx_output++)
	{
		switch (GLx_output)
		{
			case 0:	
				//hcmuxclr();
				hcmuxon( MPUH_2_HCM_GP, HCM_GLA_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
				hcmuxon( MPUX_3_HCM_GP, HCM_VREG_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
				
				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "010000", DIG_HI, DIG_LO, MS_ALL );
				
				*rdson_resp = RDSON_GLA_NEG_V;
			break;
			
			case 1:	
				//hcmuxclr();
				hcmuxon( MPUH_2_HCM_GP, HCM_GLB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
				//hcmuxon( MPUX_3_HCM_GP, HCM_VREG_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
				
				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "000100", DIG_HI, DIG_LO, MS_ALL );

				*rdson_resp = RDSON_GLB_NEG_V;
			break;
			
			case 2:	
				//hcmuxclr();
				hcmuxon( MPUH_2_HCM_GP, HCM_GLC_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
				//hcmuxon( MPUX_3_HCM_GP, HCM_VREG_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
				
				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "000001", DIG_HI, DIG_LO, MS_ALL );

				*rdson_resp = RDSON_GLC_NEG_V;
			break;
		}
		lwait(2 MS);
		//////////////
		// VOH @ -10 uA
		//////////////
		sp100set( Gate_SPU, SP_FIAWG, -0.01, SP_10V, SP_2MA );
		lwait(2 MS);
		qmsmv( QMS2_GP, QMS_PREC, 21, 11.0 );
		groupgetresults ( results, NUM_SITES );
	
		msScaleDataAll(1e3, results, NUM_SITES );
		msLogResultAll (DSIndex++, results );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		//////////////
		// RDSON
		//////////////
		sp100set(Gate_SPU, SP_FIAWG, 0.0, SP_10V, SP_200MA );
		sp100awgselect(Gate_SPU, RDSON_NEG_AWG );

		mcurun		( RDSON_HCM_SINGLE_SEQ, MCU_NODIGITAL, 1 );

		namearray	( *rdson_resp, NAMEARRAY_QMS_DSP, QMS2_GP, 1 );

		if( drv.Which_Plot(	PLOT_RDSON) )
		{
			namearray( RDSON_NEG_AWG, NAMEARRAY_SP100_AWG, Gate_SPU, 1 );
			plotoverlay	( RDSON_NEG_AWG,ADD_OVERLAY);
			sprintf				( buff, "RDS(on) Pull-%s GL%s", up_dn[0],ph[GLx_output]);	
			plotoverlaytitles	( buff, "Time");
			dsp_dsptohost(*rdson_resp,*rdson_resp,1,(sizeof(RDSON_NEG_AWG_Data)/sizeof(double)));
			plotoverlay	( *rdson_resp, SHOW_OVERLAY);
		} 
		dspaverage( *rdson_resp, RDSON_SEG1+30, RDSON_SEG1+RDSON_SEG2-2);
		groupgetresults( results, NUM_SITES );

		sp100set( Gate_SPU, SP_OFF, 0.0, SP_10V, SP_200MA );

		FOR_EACH_SITE(site)
		{
			rdson[site] = -1000 * results[site].value / i_max; // V/A, i_max is in mA
			msLogResult(site, DSIndex, rdson[site]);
		}
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if (fastBin()) return( msSiteStat( MS_ALL ) );	

		switch (GLx_output)
		{
			case 0:	
				hcmuxoff( MPUH_2_HCM_GP, HCM_GLA_RELAY, HCMUX_WAIT_OFF );
			break;
			case 1:	
				hcmuxoff( MPUH_2_HCM_GP, HCM_GLB_RELAY, HCMUX_WAIT_OFF );
			break;

			case 2:	
				hcmuxoff( MPUH_2_HCM_GP, HCM_GLC_RELAY, HCMUX_WAIT_OFF );
				hcmuxoff( MPUX_3_HCM_GP, HCM_VREG_RELAY, HCMUX_WAIT_OFF );
			break;
		}


	}	// end GLx_output pullup loop

	hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_ON );
	lwait( 2 MS );

	////////////////////////////////
	//	HIGH SIDE (GHx) PULL DOWN 
	////////////////////////////////

	//qmsset		( QMS2_GP, QMS_5V, QMS_10KHZ );
	//qmsadcmode	( QMS2_GP, QMS_ADC16 );
	//lwait (5 MSEC);

	for( GHx_output = 0; GHx_output < 3; GHx_output++)
	{
		switch (GHx_output)
		{
			case 0:	
				hcmuxon( MPUH_0_HCM_GP, HCM_GHA_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
				hcmuxon( MPUX_1_HCM_GP, HCM_CA_OR_SA_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
							
				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

				*rdson_resp = RDSON_GHA_POS_V;
			break;
			
			case 1:	
				hcmuxon( MPUH_0_HCM_GP, HCM_GHB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
				hcmuxon( MPUX_1_HCM_GP, HCM_CB_OR_SB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
				
				*rdson_resp = RDSON_GHB_POS_V;
			break;
			
			case 2:	
				hcmuxon( MPUH_0_HCM_GP, HCM_GHC_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
				hcmuxon( MPUX_1_HCM_GP, HCM_CC_OR_SC_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
				
				*rdson_resp = RDSON_GHC_POS_V;
			break;
		}
		lwait(2 MS);
		//////////////
		// VOL @ 10 uA
		//////////////
		sp100set( Gate_SPU, SP_FIAWG, 0.01, SP_10V, SP_2MA );
		lwait(2 MS);
		qmsmv( QMS2_GP, QMS_PREC, 4000 /*21*/, 11.0 );
		groupgetresults ( results, NUM_SITES );
	
		msScaleDataAll(1e3, results, NUM_SITES );
		msLogResultAll (DSIndex++, results );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		//////////////
		// RDSON
		//////////////
		sp100set(Gate_SPU, SP_FIAWG, 0.0, SP_10V, SP_200MA );
		sp100awgselect(Gate_SPU, RDSON_POS_AWG );

		mcurun		( RDSON_HCM_SINGLE_SEQ, MCU_NODIGITAL, 1 );

		namearray	( *rdson_resp, NAMEARRAY_QMS_DSP, QMS2_GP, 1 );
	
		if( drv.Which_Plot(	PLOT_RDSON) )
		{
			namearray( RDSON_POS_AWG, NAMEARRAY_SP100_AWG, Gate_SPU, 1 );
			plotoverlay	( RDSON_POS_AWG,ADD_OVERLAY);
			sprintf				( buff, "RDS(on) Pull-%s GH%s", up_dn[1],ph[GHx_output]);	
			plotoverlaytitles	( buff, "Time");
			dsp_dsptohost(*rdson_resp,*rdson_resp,1, (sizeof(RDSON_POS_AWG_Data)/sizeof(double)));
			plotoverlay	( *rdson_resp, SHOW_OVERLAY);
		} 
		dspaverage(*rdson_resp, RDSON_SEG1+30, RDSON_SEG1+RDSON_SEG2-2);
		groupgetresults(results, NUM_SITES);

		sp100set(Gate_SPU, SP_OFF, 0.0, SP_10V, SP_200MA );

		FOR_EACH_SITE(site)
		{
			rdson[site] = 1000 * results[site].value / i_max; // V/A, i_max is in mA
			msLogResult(site, DSIndex, rdson[site]);
		}
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if (fastBin()) return( msSiteStat( MS_ALL ) );	

		switch (GHx_output)
		{
			case 0:	
				hcmuxoff( MPUH_0_HCM_GP, HCM_GHA_RELAY, HCMUX_WAIT_OFF );
				hcmuxoff( MPUX_1_HCM_GP, HCM_CA_OR_SA_RELAY, HCMUX_WAIT_OFF );
			break;
			case 1:	
				hcmuxoff( MPUH_0_HCM_GP, HCM_GHB_RELAY, HCMUX_WAIT_OFF );
				hcmuxoff( MPUX_1_HCM_GP, HCM_CB_OR_SB_RELAY, HCMUX_WAIT_OFF );
			break;

			case 2:	
				hcmuxoff( MPUH_0_HCM_GP, HCM_GHC_RELAY, HCMUX_WAIT_OFF );
				hcmuxoff( MPUX_1_HCM_GP, HCM_CC_OR_SC_RELAY, HCMUX_WAIT_OFF );
			break;
		}
	}	// end GHx_output loop
	
	hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_ON );
	cbitopen(	C23_HCMTOCX_OR_SX_GP );
	lwait (5 MSEC);

	////////////////////////////////////////
	//	HIGH SIDE (GHx) PULL UP
	////////////////////////////////////////
	namearray( RDSON_NEG_AWG, NAMEARRAY_SP100_AWG, Gate_SPU, 1 );
	for( GHx_output = 0; GHx_output < 3; GHx_output++)
	{
		switch (GHx_output)
		{
			case 0:	
				hcmuxon( MPUH_0_HCM_GP, HCM_GHA_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
				hcmuxon( MPUX_1_HCM_GP, HCM_CA_OR_SA_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
							
				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "100000", DIG_HI, DIG_LO, MS_ALL );

				*rdson_resp = RDSON_GHA_NEG_V;
			break;
			
			case 1:	
				hcmuxon( MPUH_0_HCM_GP, HCM_GHB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
				hcmuxon( MPUX_1_HCM_GP, HCM_CB_OR_SB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
				
				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "001000", DIG_HI, DIG_LO, MS_ALL );

				*rdson_resp = RDSON_GHB_NEG_V;
			break;
			case 2:	
				hcmuxon( MPUH_0_HCM_GP, HCM_GHC_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
				hcmuxon( MPUX_1_HCM_GP, HCM_CC_OR_SC_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
				
				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "000010", DIG_HI, DIG_LO, MS_ALL );
			
				*rdson_resp = RDSON_GHC_NEG_V;
			break;
		}
		lwait (2 MS);
		//////////////
		// VOL @ 10 uA
		//////////////
		sp100set( Gate_SPU, SP_FIAWG, -0.01, SP_10V, SP_2MA );
		lwait(2 MS);
		qmsmv( QMS2_GP, QMS_PREC, 21, 11.0 );
		groupgetresults ( results, NUM_SITES );
	
		msScaleDataAll(1e3, results, NUM_SITES );
		msLogResultAll (DSIndex++, results );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		//////////////
		// RDSON
		//////////////
		sp100set(Gate_SPU, SP_FIAWG, 0.0, SP_10V, SP_200MA );
		sp100awgselect(Gate_SPU, RDSON_NEG_AWG );

		mcurun		( RDSON_HCM_SINGLE_SEQ, MCU_NODIGITAL, 1 );

		namearray	( *rdson_resp, NAMEARRAY_QMS_DSP, QMS2_GP, 1 );

		if( drv.Which_Plot(	PLOT_RDSON) )
		{
			namearray( RDSON_NEG_AWG, NAMEARRAY_SP100_AWG, Gate_SPU, 1 );
			plotoverlay	( RDSON_NEG_AWG,ADD_OVERLAY);
			sprintf				( buff, "RDS(on) Pull-%s GH%s", up_dn[0],ph[GHx_output]);	
			plotoverlaytitles	( buff, "Time");
			dsp_dsptohost(*rdson_resp,*rdson_resp,1, (sizeof(RDSON_NEG_AWG_Data)/sizeof(double)));
			plotoverlay	( *rdson_resp, SHOW_OVERLAY);
		} 

		sp100set(Gate_SPU, SP_OFF, 0.0, SP_10V, SP_200MA );

		dspaverage(*rdson_resp, RDSON_SEG1+30, RDSON_SEG1+RDSON_SEG2-2);
		groupgetresults(results, NUM_SITES);

		FOR_EACH_SITE(site)
		{
			rdson[site] = -1000 * results[site].value / i_max; // V/A, i_max is in mA
			msLogResult(site, DSIndex, rdson[site]);
		}
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if (fastBin()) return( msSiteStat( MS_ALL ) );	

		switch (GHx_output)
		{
			case 0:	
				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
				lwait( 100 );

				hcmuxoff( MPUH_0_HCM_GP, HCM_GHA_RELAY, HCMUX_WAIT_OFF );
				hcmuxoff( MPUX_1_HCM_GP, HCM_CA_OR_SA_RELAY, HCMUX_WAIT_OFF );
			break;
			case 1:	
				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
				lwait( 100 );

				hcmuxoff( MPUH_0_HCM_GP, HCM_GHB_RELAY, HCMUX_WAIT_OFF );
				hcmuxoff( MPUX_1_HCM_GP, HCM_CB_OR_SB_RELAY, HCMUX_WAIT_OFF );
			break;

			case 2:	
				//////////////////////////////////////
				//	                           H H H
				//	                           A B C
				//	                           |L|L|L
				//							   |A|B|C
				dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
				lwait( 100 );

				hcmuxoff( MPUH_0_HCM_GP, HCM_GHC_RELAY, HCMUX_WAIT_OFF );
				hcmuxoff( MPUX_1_HCM_GP, HCM_CC_OR_SC_RELAY, HCMUX_WAIT_OFF );
			break;
		}
	}	// end GHx_output loop

	alarmset( ALARM_CLAMP, ON );
	alarmset( ALARM_OVERRANGE, ON );

	dpinforce("GATE_CONTROL_ALL", "------", DIG_HI, DIG_LO, MS_ALL );
	sp100set(Gate_SPU,SP_OFF, 0.0, SP_10V, SP_20UA );

	cbitopen( C23_HCMTOCX_OR_SX_GP );
	hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_OFF );
	mcuconnect( MCU_CHLOFF, "GROUP%d, GROUP%d",Gate_SPU, QMS2_GP );

	qmsset( QMS2_GP, QMS_OFF, QMS_100KHZ );
	qmsadcmode( QMS2_GP, QMS_ADC_OFF );

	return SUCCESS;
}
