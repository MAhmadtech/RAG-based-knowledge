#include	"includes.h"

void contact_FT_ForceI_06( int &DSIndex );
void contact_FT_ForceI_07( int &DSIndex );
void contact_PR_ForceI_06( int &DSIndex, bool firstToLast );
void contact_PR_ForceI_07( int &DSIndex, bool firstToLast );
void contact_PR_ForceV_06( int &DSIndex );
void contact_PR_ForceV_07( int &DSIndex );
void contact_FT_ForceV_06( int &DSIndex );
void contact_FT_ForceV_07( int &DSIndex );
void contact_FT_ForceV_06_wOM( int &DSIndex );
void contact_FT_ForceV_07_wOM( int &DSIndex );
void testGateLeakage( int &DSIndex );
void OM_delta_datalog( int &DSIndex );
void zapCxPins();


// Test Function: Continuity
ETS_PRGFLOW_FUNC Continuity( int DSIndex, LPCTSTR TestLabel )
{
	const int	dsIndexAdder06Pr	= 52,	// Gate leaakage datalogs start 52 rows after end of 06 Probe datalogs
				dsIndexAdder07Pr	= 1,	// Gate leaakage datalogs start 1 row after end of 07 Probe datalogs
				dsIndexAdder06FT	= 147,	// Gate leaakage datalogs start 147 rows after end of 06 Final Test datalogs
				dsIndexAdder07FT	= 103;	// Gate leaakage datalogs start 103 rows after end of 07 Final Test datalogs

	const bool	zapCx = false;

	int dsIndexAdder;


	alarmset( ALARM_OVERRANGE, OFF );
	alarmset( ALARM_CLAMP, OFF );
	//alarmset( ALARM_TEMPERATURE, OFF );

	if( location ==PROBETEST)
		if( product == A491061 )
		{
			DSIndex += 92;
			dsIndexAdder = dsIndexAdder06Pr;
			SetTestNumber( TestNmbr[DSIndex] );
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			contact_PR_ForceI_06( DSIndex, false );
		}
		else
		{
			DSIndex += 143;
			dsIndexAdder = dsIndexAdder07Pr;
			SetTestNumber( TestNmbr[DSIndex] );
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			contact_PR_ForceI_07( DSIndex, false );
		}
	else
		if( product == A491061 )
		{
			dsIndexAdder = dsIndexAdder06FT;
			SetTestNumber( TestNmbr[DSIndex] );
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			contact_FT_ForceI_06( DSIndex );
		}
		else
		{
			DSIndex += 48;
			dsIndexAdder = dsIndexAdder07FT;
			SetTestNumber( TestNmbr[DSIndex] );
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			contact_FT_ForceI_07( DSIndex );
		}

	DSIndex += dsIndexAdder;
	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	//testGateLeakage( DSIndex );

	alarmset( ALARM_ALL, ON );
	//alarmset( ALARM_TEMPERATURE, OFF );

	if (zapCx) zapCxPins();

    return( msSiteStat( MS_ALL ) ); // Return w/status

} // END_ETS_PRGFLOW_FUNC

void ftlContact()
{
	int lDSIndex;

	const int	skip61 = 108,
				skip71 = 159;


	alarmset( ALARM_OVERRANGE, OFF );
	alarmset( ALARM_CLAMP, OFF );

	if( product == A491061 )
	{
		lDSIndex = skip61;
		contact_PR_ForceI_06( lDSIndex, true );
	}
	else
	{
		lDSIndex = skip71;
		contact_PR_ForceI_07( lDSIndex, true );
	}

	alarmset( ALARM_ALL, ON );
}

void contact_FT_ForceI_06( int &DSIndex )
{
	const double	APUTestCurrents_pass1[] = {
					/*	VREG	CP3		CP5		DIAG	VIO		OOR		CS1O	CS2O	CS3O	SB	*/
						-4.0,	2.0,	-2.0,	-2.0,	-2.0,	-2.0,	-2.0,	-2.0,	-2.0,	2.0	
					},
					APUTestCurrents_pass2[] = {
					/*	GHA		CP4		CP2		CP1		CP6		LSSC	GLC		SC		GHC		LSSB	GLB		GHB		LSSA	GLA		SA		PAD	*/
						2.0,	2.0,	2.0,	2.0,	-2.0,	2.0,	2.0,	2.0,	2.0,	2.0,	2.0,	2.0,	2.0,	2.0,	2.0,	0.02
					};

	const double	dPinCurrent		= -2.0,
					CSxInputCurrent	= -2.0,
					SPUTestCurrent	= -2.0;

	const int	numAPUPins_pass1 = 10,
				numSPUPins_pass1 = 4,
				numDPINs_pass1 = 11,
				numAPUPins_pass2 = 16,
				numCSInputs = 3;

	ACCUMULATOR_STR APUTestCurrents_pass1_accum[40],
					APUTestCurrents_pass2_accum[64];

	int pinPointer, sitePointer;

	RESULTS_STR APUPinsVoltage_pass1[40],
				SPUPinsVoltage_pass1[16],
				DPINsVoltage_pass1[44],
				APUPinsVoltage_pass2[64],
				CSxPInputPinsVoltage[12],
				CSxMInputPinsVoltage[12];



	// Make sure decoupling capacitors are disconnected.
	cbitopen ( CAPACITORDISCONNECTS_GP );

	// Pass 1.

	// Set up connections for continuity tests.
	cbitclose ( C40_APUTOCSXM_OR_CP3_SB_CP5_GP,	C24_APUDISC_OR_SX_GP,
				C13_APUDISC_OR_DIAG_GP,			C18_DPINDISC_OR_HX_LX_GP,		C27_SPUDISC_OR_CX_SX_GP  );	
	gprclosem ( GPM_UP4_APU_GP, GPM_UP3_APU_GP, GPM_UP1_APU_GP );
	maton( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, FALSE );
	hcmuxon( MPUH_2_HCM_GP, HCM_VBB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	lwait( T_MIXED_CLOSE );

	// Force 0 V on specific pins.
	mpuset( VBB_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_40MA, 0.0, 0.04, -0.04 );
	
	// Force test currents.
	for ( pinPointer = 0; pinPointer < numAPUPins_pass1; ++pinPointer )
		for ( sitePointer = 0; sitePointer < NUM_SITES; ++sitePointer )
			APUTestCurrents_pass1_accum[pinPointer + numAPUPins_pass1*sitePointer].value1 = APUTestCurrents_pass1[pinPointer];

	apu12kelvinmode( CONTFI1APUTEST_06_GP, APU12_KELVIN_ON );
	groupsetaccumulator( APUTestCurrents_pass1_accum, numAPUPins_pass1*NUM_SITES );
	apu12set( CONTFI1APUTEST_06_GP, APU12_FI, USE_ACCUM, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

	apu12kelvinmode( CSPINPUTS_DRIVE_GP, APU12_KELVIN_ON );
	apu12set( CSPINPUTS_DRIVE_GP, APU12_FI, CSxInputCurrent, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	sp100set( CONTFI1SPUTEST_06_GP, SP_FI, SPUTestCurrent, SP_10V, SP_20MA );	

	dpinviset( "CONTFI1DPINTEST", DPIN_FI, dPinCurrent, DPIN_10V, DPIN_8MA, 2, -2, MS_ALL );	

	// Measure pin voltages.
	/*	VREG	CP3		CP5		DIAG	VIO		OOR		CS1O	CS2O	CS3O	SB	*/
	apu12mv( CONTFI1APUTEST_06_GP, 21, 11 );
	groupgetresults( APUPinsVoltage_pass1, numAPUPins_pass1*NUM_SITES );

	/*	CS1P	CS2P	CS3P	*/
	apu12mv( CSPINPUTS_DRIVE_GP, 21, 11 );
	groupgetresults( CSxPInputPinsVoltage, numCSInputs*NUM_SITES );

	/*	VCP		CC		CB		CA	*/
	sp100mv( CONTFI1SPUTEST_06_GP, SP_MV_1X, SP_MI_1X, 21, 11 );
	groupgetresults( SPUPinsVoltage_pass1, numSPUPins_pass1*NUM_SITES );

	/* ENABLE	HA	LA	HB	LB	HC	LC	SDO	SDI	SCK	STRn */
	dpinmv( "CONTFI1DPINTEST", 21, 11 );
	groupgetresults( DPINsVoltage_pass1, numDPINs_pass1*NUM_SITES );

	// Remove test currents.
	apu12kelvinmode( CONTFI1APUTEST_06_GP, APU12_KELVIN_OFF );
	apu12kelvinmode( CSPINPUTS_DRIVE_GP, APU12_KELVIN_OFF );
	apu12set( CONTFI1APUTEST_06_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( CSPINPUTS_DRIVE_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( CONTFI1SPUTEST_06_GP, SP_FV, 0.0, SP_10V, SP_20MA );
	dpinviset( "CONTFI1DPINTEST", DPIN_FV, 0.0, DPIN_10V, DPIN_8MA, 2, -2, MS_ALL );

	// Discharge any capacitance.
	lwait( 5 MSEC );

	apu12set( CONTFI1APUTEST_06_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( CSPINPUTS_DRIVE_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( CONTFI1SPUTEST_06_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
	dpinviset( "CONTFI1DPINTEST", DPIN_OFF, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	// Reset relays.
	matoff( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, FALSE );
	gpropenm( GPM_UP3_APU_GP, GPM_UP1_APU_GP );
	cbitopen(	C40_APUTOCSXM_OR_CP3_SB_CP5_GP, C13_APUDISC_OR_DIAG_GP, C18_DPINDISC_OR_HX_LX_GP );

	lwait( T_MIXED_OPEN );

	// Pass 2.

	// Set up relays for continuity tests.
	cbitclose(	C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP, C41_APUTOCSXO_OR_CP2_CP6_SC_GP, C3_EPADTOGND_OR_APU_GP );

	lwait( T_MIXED_CLOSE );

	// Force 0 V on specific pins.
	apu12set( VREG_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( CONTFI2SPUFORCE_GP, SP_FV, 0.0, SP_10V, SP_20MA );

	// Force test currents.
	for ( pinPointer = 0; pinPointer < numAPUPins_pass2; ++pinPointer )
		for ( sitePointer = 0; sitePointer < NUM_SITES; ++sitePointer )
			APUTestCurrents_pass2_accum[pinPointer + numAPUPins_pass2*sitePointer].value1 = APUTestCurrents_pass2[pinPointer];

	apu12kelvinmode( CONTFI2APUTEST_06_GP, APU12_KELVIN_ON );
	groupsetaccumulator( APUTestCurrents_pass2_accum, numAPUPins_pass2*NUM_SITES );
	apu12set( CONTFI2APUTEST_06_GP, APU12_FI, USE_ACCUM, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

	apu12kelvinmode( CSMINPUTS_DRIVE_GP, APU12_KELVIN_ON );
	apu12set( CSMINPUTS_DRIVE_GP, APU12_FI, CSxInputCurrent, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	// Measure pin voltages.
	/*	GHA		CP4		CP2		CP1		CP6		LSSC	GLC		SC		GHC		LSSB	GLB		GHB		LSSA	GLA		SA		PAD	*/
	apu12mv( CONTFI2APUTEST_06_GP, 21, 11 );
	groupgetresults( APUPinsVoltage_pass2, numAPUPins_pass2*NUM_SITES );

	/*	CS1M	CS2M	CS3M	*/
	apu12mv( CSMINPUTS_DRIVE_GP, 21, 11 );
	groupgetresults( CSxMInputPinsVoltage, numCSInputs*NUM_SITES );

	// Remove test currents.
	apu12kelvinmode( CONTFI2APUTEST_06_GP, APU12_KELVIN_OFF );
	apu12kelvinmode( CSMINPUTS_DRIVE_GP, APU12_KELVIN_OFF );
	apu12set( CONTFI2APUTEST_06_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( CSMINPUTS_DRIVE_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 5 MSEC );
	apu12set( CONTFI2APUTEST_06_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( CSMINPUTS_DRIVE_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

	// Disconnect voltage sources.
	apu12set( VREG_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( CONTFI2SPUFORCE_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
	mpuset( VBB_MPU_GP, MPU_OFF, MPU_10V_40MA, 0.0, 0.04, -0.04 );


	// Reset relays.
	hcmuxoff( MPUH_2_HCM_GP, HCM_VBB_RELAY, HCMUX_RESET_ON);
	matoff( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, FALSE );
	gpropenm( GPM_UP4_APU_GP );
	cbitopen(	C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP,	C27_SPUDISC_OR_CX_SX_GP,		C24_APUDISC_OR_SX_GP,
				C41_APUTOCSXO_OR_CP2_CP6_SC_GP,			C40_APUTOCSXM_OR_CP3_SB_CP5_GP, C3_EPADTOGND_OR_APU_GP );
	//cbitclose ( CAPACITORDISCONNECTS_GP );

	// Datalog results.
	
	/*	VREG	CP3		CP5		DIAG	VIO		OOR		CS1O	CS2O	CS3O	SB	*/
	for ( pinPointer = 0; pinPointer < numAPUPins_pass1; ++pinPointer )
	{
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, APUPinsVoltage_pass1, numAPUPins_pass1*NUM_SITES, pinPointer, numAPUPins_pass1 );
	}

	/*	CS1P	CS2P	CS3P	*/
	for ( pinPointer = 0; pinPointer < numCSInputs; ++pinPointer )
	{
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, CSxPInputPinsVoltage, numCSInputs*NUM_SITES, pinPointer, numCSInputs );
	}

	/*	VCP		CC		CB		CA	*/
	for ( pinPointer = 0; pinPointer < numSPUPins_pass1; ++pinPointer )
	{
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, SPUPinsVoltage_pass1, numSPUPins_pass1*NUM_SITES, pinPointer, numSPUPins_pass1 );
	}

	/* ENABLE	HA	LA	HB	LB	HC	LC	SDO	SDI	SCK	STRn */
	for ( pinPointer = 0; pinPointer < numDPINs_pass1; ++pinPointer )
	{
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, DPINsVoltage_pass1, numDPINs_pass1*NUM_SITES, pinPointer*NUM_SITES, 1 );
	}

	/*	GHA		CP4		CP2		CP1		CP6		LSSC	GLC		SC		GHC		LSSB	GLB		GHB		LSSA	GLA		SA		PAD	*/
	for ( pinPointer = 0; pinPointer < numAPUPins_pass2; ++pinPointer )
	{
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, APUPinsVoltage_pass2, numAPUPins_pass2*NUM_SITES, pinPointer, numAPUPins_pass2 );
	}

	/*	CS1M	CS2M	CS3M	*/
	for ( pinPointer = 0; pinPointer < numCSInputs; ++pinPointer )
	{
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, CSxMInputPinsVoltage, numCSInputs*NUM_SITES, pinPointer, numCSInputs );
	}

}

void contact_FT_ForceI_07( int &DSIndex )
{
	const double APUTestCurrents_pass1[] = {
					/*	VREG	CP3		CP5		DIAG	NC1		RESETn	POK		SAL		SBL		SB		GHB	*/
						-4.0,	2.0,	-2.0,	-2.0,	2.0,	-2.0,	-2.0,	-2.0,	-2.0,	2.0,	2.0
		},
				APUTestCurrents_pass2[] = {
					/*	GHA		CP4		CP2		CP1		CP6		SCL		LSSC	GLC		SC		GHC		LSSB	GLB		LSSA	GLA		SA		PAD	*/
						2.0,	2.0,	2.0,	2.0,	-2.0,	-2.0,	2.0,	2.0,	2.0,	2.0,	2.0,	2.0,	2.0,	2.0,	2.0,	0.02
		};

	const double	dPinCurrent		= -2.0,
					VbrgTestCurrent	= 2.0,
					VcpTestCurrent	= -4.0,
					CxTestCurrent	= -2.0;

	const int	numAPUPins_pass1	= 11,
				numSPUPins_pass1	= 3,
				numDPINs_pass1		= 11,
				numAPUPins_pass2	= 16,
				numSPUPins_pass2	= 2;

	ACCUMULATOR_STR APUTestCurrents_pass1_accum[44],
					APUTestCurrents_pass2_accum[64];

	int pinPointer, sitePointer;

	RESULTS_STR APUPinsVoltage_pass1[44],
				SPUPinsVoltage_pass1[12],
				DPINsVoltage_pass1[44],
				APUPinsVoltage_pass2[64],
				SPUPinsVoltage_pass2[8];



	// Make sure decoupling capacitors are disconnected.
	cbitopen ( CAPACITORDISCONNECTS_GP );

	// Pass 1.

	// Set up connections for continuity tests.
	cbitclose ( C40_APUTOCSXM_OR_CP3_SB_CP5_GP,	C13_APUDISC_OR_DIAG_GP,
				C18_DPINDISC_OR_HX_LX_GP,		C27_SPUDISC_OR_CX_SX_GP,	C24_APUDISC_OR_SX_GP );	
	gprclosem ( GPM_UP4_APU_GP, GPM_UP3_APU_GP, GPM_UP1_APU_GP );
	maton( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, FALSE );
	hcmuxon( MPUH_2_HCM_GP, HCM_VBB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	lwait( T_MIXED_CLOSE );

	// Force 0 V on specific pins.
	mpuset( VBB_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_40MA, 0.0, 0.04, -0.04 );

	sp100set( CB_SPU_GP, SP_FV, 0.0, SP_10V, SP_20MA );

	
	// Force test currents.
	for ( pinPointer = 0; pinPointer < numAPUPins_pass1; ++pinPointer )
		for ( sitePointer = 0; sitePointer < NUM_SITES; ++sitePointer )
			APUTestCurrents_pass1_accum[pinPointer + numAPUPins_pass1*sitePointer].value1 = APUTestCurrents_pass1[pinPointer];

	apu12kelvinmode( CONTFI1APUTEST_07_GP, APU12_KELVIN_ON );
	groupsetaccumulator( APUTestCurrents_pass1_accum, numAPUPins_pass1*NUM_SITES );
	apu12set( CONTFI1APUTEST_07_GP, APU12_FI, USE_ACCUM, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

	// CONTFISPUTEST_07_GP
	sp100set( VCP_SPU_GP, SP_FI, VcpTestCurrent, SP_10V, SP_20MA );
	sp100set( CA_SPU_GP, SP_FI, CxTestCurrent, SP_10V, SP_20MA );
	sp100set( CC_SPU_GP, SP_FI, CxTestCurrent, SP_10V, SP_20MA );	


	dpinviset( "CONTFI1DPINTEST", DPIN_FI, dPinCurrent, DPIN_10V, DPIN_8MA, 2, -2, MS_ALL );	

	// Measure pin voltages.
	/*	VREG	CP3		CP5		DIAG	NC1		RESETn	POK		SAL		SBL		SB	GHB	*/
	apu12mv( CONTFI1APUTEST_07_GP, 21, 11 );
	groupgetresults( APUPinsVoltage_pass1, numAPUPins_pass1*NUM_SITES );

	/*	VCP		CC		CA	*/
	sp100mv( CONTFISPUTEST_07_GP, SP_MV_1X, SP_MI_1X, 21, 11 );
	groupgetresults( SPUPinsVoltage_pass1, numSPUPins_pass1*NUM_SITES );

	/* ENABLE	HA	LA	HB	LB	HC	LC	SDO	SDI	SCK	STRn */
	dpinmv( "CONTFI1DPINTEST", 21, 11 );
	groupgetresults( DPINsVoltage_pass1, numDPINs_pass1*NUM_SITES );

	// Remove test currents.
	apu12kelvinmode( CONTFI1APUTEST_07_GP, APU12_KELVIN_OFF );
	apu12set( CONTFI1APUTEST_07_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( CONTFISPUTEST_07_GP, SP_FV, 0.0, SP_10V, SP_20MA );
	dpinviset( "CONTFI1DPINTEST", DPIN_FV, 0.0, DPIN_10V, DPIN_8MA, 2, -2, MS_ALL );

	// Discharge any capacitance.
	lwait( 5 MSEC );

	apu12set( CONTFI1APUTEST_07_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( CONTFISPUTEST_07_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
	dpinviset( "CONTFI1DPINTEST", DPIN_OFF, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	// Disconnect voltage sources.
	sp100set( CB_SPU_GP, SP_OFF, 0.0, SP_10V, SP_20MA );

	mpuset( VBB_MPU_GP, MPU_OFF, MPU_10V_40MA, 0.0, 0.04, -0.04 );

	// Reset relays.
	hcmuxoff( MPUH_2_HCM_GP, HCM_VBB_RELAY, HCMUX_WAIT_OFF );
	matoff( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, FALSE );
	gpropenm( GPM_UP3_APU_GP, GPM_UP1_APU_GP );
	cbitopen(	C40_APUTOCSXM_OR_CP3_SB_CP5_GP, C13_APUDISC_OR_DIAG_GP,	C18_DPINDISC_OR_HX_LX_GP );

	lwait( T_MIXED_OPEN );

	// Pass 2.

	// Set up relays for continuity tests.
	cbitclose(	C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP,	C5_MTXDISC_OR_MPU_HCM_GP,	C49_VBRGTOVBB_OR_DISC_GP,
				C41_APUTOCSXO_OR_CP2_CP6_SC_GP, C3_EPADTOGND_OR_APU_GP);
	maton( SPUA_H_MATIN_GP, VBRG_MTX_MAT_GP, FALSE );
	hcmuxon( MPUH_0_HCM_GP, HCM_VCP_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	lwait( T_MIXED_CLOSE );

	// Force 0 V on specific pins.
	mpuset( VCP_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_40MA, 0.0, 0.04, -0.04 );	/* VCP */
	apu12set( VREG_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
	sp100set( CONTFI2SPUFORCE_07_GP, SP_FV, 0.0, SP_10V, SP_20MA );

	// Force test currents.
	for ( pinPointer = 0; pinPointer < numAPUPins_pass2; ++pinPointer )
		for ( sitePointer = 0; sitePointer < NUM_SITES; ++sitePointer )
			APUTestCurrents_pass2_accum[pinPointer + numAPUPins_pass2*sitePointer].value1 = APUTestCurrents_pass2[pinPointer];

	apu12kelvinmode( CONTFI2APUTEST_07_GP, APU12_KELVIN_ON );
	groupsetaccumulator( APUTestCurrents_pass2_accum, numAPUPins_pass2*NUM_SITES );
	apu12set( CONTFI2APUTEST_07_GP, APU12_FI, USE_ACCUM, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

	sp100set( SPU_A_SPU_GP, SP_FI, VbrgTestCurrent, SP_10V, SP_20MA );	// VBRG

	sp100set( CB_SPU_GP, SP_FI, CxTestCurrent, SP_10V, SP_20MA );

	// Measure pin voltages.
	/*	GHA		CP4		CP2		CP1		CP6		SCL		LSSC	GLC		SC		GHC		LSSB	GLB		LSSA	GLA		SA		PAD	*/
	apu12mv( CONTFI2APUTEST_07_GP, 21, 11 );
	groupgetresults( APUPinsVoltage_pass2, numAPUPins_pass2*NUM_SITES );

	/* VBRG	CB	*/
	sp100mv( CONTFI2SPUTEST_GP, SP_MV_1X, SP_MI_1X, 21, 11 );
	groupgetresults( SPUPinsVoltage_pass2, numSPUPins_pass2*NUM_SITES );

	// Remove test currents.
	apu12kelvinmode( CONTFI2APUTEST_07_GP, APU12_KELVIN_OFF );
	apu12set( CONTFI2APUTEST_07_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( CONTFI2SPUTEST_GP, SP_FV, 0.0, SP_10V, SP_20MA );
	lwait( 5 MSEC );
	apu12set( CONTFI2APUTEST_07_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( CONTFI2SPUTEST_GP, SP_OFF, 0.0, SP_10V, SP_20MA );

	// Disconnect voltage sources.
	sp100set( CONTFI2SPUFORCE_07_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
	apu12set( VREG_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	mpuset( VCP_MPU_GP, MPU_OFF, MPU_10V_40MA, 0.0, 0.04, -0.04 );	/* VCP */

	// Reset relays.
	hcmuxoff( MPUH_0_HCM_GP, HCM_VCP_RELAY, HCMUX_RESET_ON );
	matoff( SPUA_H_MATIN_GP, VBRG_MTX_MAT_GP, FALSE );
	gpropenm( GPM_UP4_APU_GP );
	cbitopen(	C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP,	C27_SPUDISC_OR_CX_SX_GP,		C5_MTXDISC_OR_MPU_HCM_GP,	C49_VBRGTOVBB_OR_DISC_GP,
				C24_APUDISC_OR_SX_GP,					C41_APUTOCSXO_OR_CP2_CP6_SC_GP, C3_EPADTOGND_OR_APU_GP );
	//cbitclose ( CAPACITORDISCONNECTS_GP );

	// Datalog results.
	
	/*	VREG	CP3		CP5		DIAG	NC1		RESETn	POK		SAL		SBL		SB	GHB	*/
	for ( pinPointer = 0; pinPointer < numAPUPins_pass1; ++pinPointer )
	{
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, APUPinsVoltage_pass1, numAPUPins_pass1*NUM_SITES, pinPointer, numAPUPins_pass1 );
	}

	/*	VCP		CC		CA	*/
	for ( pinPointer = 0; pinPointer < numSPUPins_pass1; ++pinPointer )
	{
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, SPUPinsVoltage_pass1, numSPUPins_pass1*NUM_SITES, pinPointer, numSPUPins_pass1 );
	}

	/* ENABLE	HA	LA	HB	LB	HC	LC	SDO	SDI	SCK	STRn */
	for ( pinPointer = 0; pinPointer < numDPINs_pass1; ++pinPointer )
	{
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, DPINsVoltage_pass1, numDPINs_pass1*NUM_SITES, pinPointer*NUM_SITES, 1 );
	}

	/*	GHA		CP4		CP2		CP1		CP6		SCL		LSSC	GLC		SC		GHC		LSSB	GLB		LSSA	GLA		SA		PAD	*/
	for ( pinPointer = 0; pinPointer < numAPUPins_pass2; ++pinPointer )
	{
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, APUPinsVoltage_pass2, numAPUPins_pass2*NUM_SITES, pinPointer, numAPUPins_pass2 );
	}

	/* VBRG	CB	*/
	for ( pinPointer = 0; pinPointer < numSPUPins_pass2; ++pinPointer )
	{
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, SPUPinsVoltage_pass2, numSPUPins_pass2*NUM_SITES, pinPointer, numSPUPins_pass2 );
	}

}

void contact_PR_ForceI_06( int &DSIndex, bool firstToLast )
{
	const double	APUTestCurrents_pass1[] = {
					/*	CP3		CP5		DIAG	CS1O	CS2O	CS3O	SB	*/
						2.0,	-2.0,	-2.0,	-2.0,	-2.0,	-2.0,	2.0
					},
					APUTestCurrents_pass2[] = {
					/*	GHA		KGND	CP4		CP2		CP1		CP6		VIO		OOR		LSSC	GLC		SC		GHC		LSSB	GLB		GHB		LSSA	GLA		SA	*/
						2.0,	-2.0,	2.0,	2.0,	2.0,	-2.0,	-2.0,	-2.0,	2.0,	2.0,	2.0,	2.0,	2.0,	2.0,	2.0,	2.0,	2.0,	2.0	
					};

	const double	dPinCurrent		= -2.0,
					CSxInputCurrent	= -2.0,
					PgndCurrent		= -2.0,
					VbrgCurrent		= 2.0,
					SPUTestCurrent	= -2.0,
					VregCurrent		= -4.0;

	const int	numAPUPins_pass1 = 7,
				numSPUPins_pass1 = 4,
				numDPINs_pass1 = 11,
				numAPUPins_pass2 = 18,
				numCSInputs = 3;

	ACCUMULATOR_STR APUTestCurrents_pass1_accum[28],
					APUTestCurrents_pass2_accum[72];

	int pinPointer, sitePointer, site;

	int ftlIndex = 0;

	RESULTS_STR APUPinsVoltage_pass1[28],
				SPUPinsVoltage_pass1[16],
				DPINsVoltage_pass1[44],
				APUPinsVoltage_pass2[72],
				VBRGVoltage[NUM_SITES],
				PGndVoltage[NUM_SITES],
				CSxPInputPinsVoltage[12],
				CSxMInputPinsVoltage[12],
				enableVoltage[NUM_SITES],
				VREGVoltage[NUM_SITES],
				Vreg_sns_voltage[NUM_SITES];



	// Make sure decoupling capacitors are disconnected.
	cbitopen ( CAPACITORDISCONNECTS_GP );

	// Pass 1.

	// Set up connections for continuity tests.
	cbitclose ( C49_VBRGTOVBB_OR_DISC_GP );	
	maton( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, FALSE );
	hcmuxon( MPUH_2_HCM_GP, HCM_VBB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	lwait( T_MIXED_CLOSE );

	// Force 0 V on specific pins.
	mpuset( VBB_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_40MA, 0.0, 0.04, -0.04 );	
	
	// Force test currents.
	for ( pinPointer = 0; pinPointer < numAPUPins_pass1; ++pinPointer )
		for ( sitePointer = 0; sitePointer < NUM_SITES; ++sitePointer )
			APUTestCurrents_pass1_accum[pinPointer + numAPUPins_pass1*sitePointer].value1 = APUTestCurrents_pass1[pinPointer];

	apu12kelvinmode( CSPINPUTS_DRIVE_GP, APU12_KELVIN_ON );
	apu12set( CSPINPUTS_DRIVE_GP, APU12_FI, CSxInputCurrent, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	
	/*	CS1P	CS2P	CS3P	*/
	apu12mv( CSPINPUTS_DRIVE_GP, 21, 11 );
	groupgetresults( CSxPInputPinsVoltage, numCSInputs*NUM_SITES );
	
	apu12kelvinmode( CSPINPUTS_DRIVE_GP, APU12_KELVIN_OFF );
	apu12set( CSPINPUTS_DRIVE_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	
	// Discharge any capacitance.
	lwait( 5 MSEC );
	
	cbitclose ( C40_APUTOCSXM_OR_CP3_SB_CP5_GP,	C24_APUDISC_OR_SX_GP,		C49_VBRGTOVBB_OR_DISC_GP,
				C13_APUDISC_OR_DIAG_GP,			C18_DPINDISC_OR_HX_LX_GP,	C27_SPUDISC_OR_CX_SX_GP,
				C3_EPADTOGND_OR_APU_GP,			C6_DPINTOGXYDIV_OR_DIRECT_GP );	
	lwait(3 MS );
	
	apu12kelvinmode( CONTFI1APUTEST_06_PR_GP, APU12_KELVIN_ON );
	groupsetaccumulator( APUTestCurrents_pass1_accum, numAPUPins_pass1*NUM_SITES );
	
	apu12set( CONTFI1APUTEST_06_PR_GP, APU12_FI, USE_ACCUM, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

	sp100set( CONTFI1SPUTEST_06_GP, SP_FI, SPUTestCurrent, SP_10V, SP_20MA );	
	dpinviset( "CONTFI1DPINTEST_PR", DPIN_FI, dPinCurrent, DPIN_10V, DPIN_8MA, 2, -2, MS_ALL );	

	// Measure pin voltages.
	/*	CP3		CP5		DIAG	CS1O	CS2O	CS3O	SB	*/
	apu12mv( CONTFI1APUTEST_06_PR_GP, 21, 11 );
	groupgetresults( APUPinsVoltage_pass1, numAPUPins_pass1*NUM_SITES );

	/*	VCP		CC		CB		CA	*/
	sp100mv( CONTFI1SPUTEST_06_GP, SP_MV_1X, SP_MI_1X, 21, 11 );
	groupgetresults( SPUPinsVoltage_pass1, numSPUPins_pass1*NUM_SITES );

	/* VREG_SNS HA	LA	HB	LB	HC	LC	SDO	SDI	SCK	STRn */
	dpinmv( "CONTFI1DPINTEST_PR", 21, 11 );
	groupgetresults( DPINsVoltage_pass1, numDPINs_pass1*NUM_SITES );

	// Remove test currents.
	apu12kelvinmode( CONTFI1APUTEST_06_PR_GP, APU12_KELVIN_OFF );
	apu12set( CONTFI1APUTEST_06_PR_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( CONTFI1SPUTEST_06_GP, SP_FV, 0.0, SP_10V, SP_20MA );
	dpinviset( "CONTFI1DPINTEST_PR", DPIN_FV, 0.0, DPIN_10V, DPIN_8MA, 2, -2, MS_ALL );

	// Discharge any capacitance.
	lwait( 5 MSEC );

	apu12set( CONTFI1APUTEST_06_PR_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( CSPINPUTS_DRIVE_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( CONTFI1SPUTEST_06_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
	dpinviset( "CONTFI1DPINTEST_PR", DPIN_OFF, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	// Reset relays.
	matoff( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, FALSE );
	cbitopen( C40_APUTOCSXM_OR_CP3_SB_CP5_GP, C49_VBRGTOVBB_OR_DISC_GP, C13_APUDISC_OR_DIAG_GP,
				C6_DPINTOGXYDIV_OR_DIRECT_GP );

	lwait( T_MIXED_OPEN );

	// Pass 2.

	// Set up relays for continuity tests.
	cbitclose(	C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP,	C14_APUTOEPAD_OR_SDO_GP,	C41_APUTOCSXO_OR_CP2_CP6_SC_GP, C3_EPADTOGND_OR_APU_GP );
	gprclosem(	GPM_UP3_APU_GP, GPM_UP1_APU_GP, GPM_UP4_APU_GP );

	lwait( T_MIXED_CLOSE );

	// Force 0 V on specific pins.
	apu12set( VREG_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( CONTFI2SPUFORCE_GP, SP_FV, 0.0, SP_10V, SP_20MA );

	// Force test currents.
	for ( pinPointer = 0; pinPointer < numAPUPins_pass2; ++pinPointer )
		for ( sitePointer = 0; sitePointer < NUM_SITES; ++sitePointer )
			APUTestCurrents_pass2_accum[pinPointer + numAPUPins_pass2*sitePointer].value1 = APUTestCurrents_pass2[pinPointer];

	apu12kelvinmode( CONTFI2APUTEST_06_PR_GP, APU12_KELVIN_ON );
	groupsetaccumulator( APUTestCurrents_pass2_accum, numAPUPins_pass2*NUM_SITES );
	apu12set( CONTFI2APUTEST_06_PR_GP, APU12_FI, USE_ACCUM, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

	apu12kelvinmode( CSMINPUTS_DRIVE_GP, APU12_KELVIN_ON );
	apu12set( CSMINPUTS_DRIVE_GP, APU12_FI, CSxInputCurrent, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	dpinviset( "Enable", DPIN_FI, dPinCurrent, DPIN_10V, DPIN_8MA, 2, -2, MS_ALL );

	// Measure pin voltages.
	/*	GHA		KGND	CP4		CP2		CP1		CP6		VIO		OOR		LSSC	GLC		SC		GHC		LSSB	GLB		GHB		LSSA	GLA		SA	*/
	apu12mv( CONTFI2APUTEST_06_PR_GP, 21, 11 );
	groupgetresults( APUPinsVoltage_pass2, numAPUPins_pass2*NUM_SITES );

	/*	CS1M	CS2M	CS3M	*/
	apu12mv( CSMINPUTS_DRIVE_GP, 21, 11 );
	groupgetresults( CSxMInputPinsVoltage, numCSInputs*NUM_SITES );

	/* ENABLE */
	dpinmv( "Enable", 21, 11 );
	groupgetresults( enableVoltage, NUM_SITES );

	// Remove test currents.
	apu12kelvinmode( CONTFI2APUTEST_06_PR_GP, APU12_KELVIN_OFF );
	apu12kelvinmode( CSMINPUTS_DRIVE_GP, APU12_KELVIN_OFF );
	apu12set( CONTFI2APUTEST_06_PR_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( CSMINPUTS_DRIVE_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	dpinviset( "Enable", DPIN_FV, 0.0, DPIN_10V, DPIN_8MA, 2, -2, MS_ALL );
	lwait( 5 MSEC );
	apu12set( CONTFI2APUTEST_06_PR_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( CSMINPUTS_DRIVE_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	dpinviset( "Enable", DPIN_OFF, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	// Disconnect voltage sources.
	apu12set( VREG_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( CONTFI2SPUFORCE_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
	mpuset( VBB_MPU_GP, MPU_OFF, MPU_10V_40MA, 0.0, 0.04, -0.04 );


	// Reset relays.
	hcmuxoff( MPUH_2_HCM_GP, HCM_VBB_RELAY, HCMUX_RESET_ON);
	gpropenm( GPM_UP3_APU_GP,	GPM_UP1_APU_GP );
	cbitopen(	C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP,	C14_APUTOEPAD_OR_SDO_GP,	C18_DPINDISC_OR_HX_LX_GP,
				C27_SPUDISC_OR_CX_SX_GP,				C24_APUDISC_OR_SX_GP,		C41_APUTOCSXO_OR_CP2_CP6_SC_GP );


	// Pass 3

	// Set up relays for continuity tests.
	cbitclose( C49_VBRGTOVBB_OR_DISC_GP, C6_DPINTOGXYDIV_OR_DIRECT_GP );
	maton( SPUC_H_MATIN_GP, VBRG_MTX_MAT_GP );
	maton( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP );

	lwait( T_MIXED_CLOSE );

	// Force 0 V on specific pins.
	sp100set( VCP_SPU_GP, SP_FV, 0.0, SP_10V, SP_20MA );

	// Force test currents.
	sp100set( SPU_C_SPU_GP, SP_FI, VbrgCurrent, SP_10V, SP_20MA );
	apu12kelvinmode( PGND_APU_GP, APU12_KELVIN_ON );
	apu12kelvinmode( VREG_APU_GP, APU12_KELVIN_ON );
	apu12set( PGND_APU_GP, APU12_FI, PgndCurrent, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( VREG_APU_GP, APU12_FI, VregCurrent, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	//dpinviset( "GLx", DPIN_FI, dPinCurrent, DPIN_10V, DPIN_8MA, 2, -2, MS_ALL );			// Vreg_sns uses the same DPIN as GLx

	// Measure pin voltages.
	/* VBRG */
	sp100mv( SPU_C_SPU_GP, SP_MV_1X, SP_MI_1X, 21, 11.0 );
	groupgetresults( VBRGVoltage, NUM_SITES );

	/* PGND */
	apu12mv( PGND_APU_GP, 21, 11.0 );
	groupgetresults( PGndVoltage, NUM_SITES );

	/* VREG */
	apu12mv( VREG_APU_GP, 21, 11.0 );
	groupgetresults( VREGVoltage, NUM_SITES );

	/* Vreg_sns */
	//dpinmv( "GLx", 21, 11 );
	//groupgetresults( Vreg_sns_voltage, NUM_SITES );
	
	// Remove test currents.
	sp100set( SPU_C_SPU_GP, SP_FV, 0.0, SP_10V, SP_20MA );
	apu12kelvinmode( PGND_APU_GP, APU12_KELVIN_OFF );
	apu12kelvinmode( VREG_APU_GP, APU12_KELVIN_OFF );
	apu12set( PGND_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( VREG_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	//dpinviset( "GLx", DPIN_FV, 0.0, DPIN_10V, DPIN_8MA, 2, -2, MS_ALL );			// Vreg_sns uses the same DPIN as GLx
	lwait( 5 MSEC );
	sp100set( SPU_C_SPU_GP, SP_OFF, 2.0, SP_10V, SP_20MA );
	apu12set( PGND_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( VREG_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	//dpinviset( "GLx", DPIN_OFF, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );			// Vreg_sns uses the same DPIN as GLx
	
	// Disconnect voltage sources.
	sp100set( VCP_SPU_GP, SP_OFF, 0.0, SP_10V, SP_20MA );

	// Reset relays.
	cbitopen( C49_VBRGTOVBB_OR_DISC_GP, C3_EPADTOGND_OR_APU_GP, C6_DPINTOGXYDIV_OR_DIRECT_GP );
	matoff( SPUC_H_MATIN_GP, VBRG_MTX_MAT_GP );
	matoff( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP );
	gpropenm( GPM_UP4_APU_GP );

	cbitclose ( CAPACITORDISCONNECTS_GP );
	// Datalog results.
	
	/* VREG */
	if ( firstToLast )
		drv.compare( VREGVoltage, ftlIndex++, DLogDesc[DSIndex++] );
	else
		msLogResultAll( DSIndex++, VREGVoltage, NUM_SITES );

	/*	CP3		CP5		DIAG	CS1O	CS2O	CS3O	SB	*/
	for ( pinPointer = 0; pinPointer < numAPUPins_pass1; ++pinPointer )
	{
		if ( firstToLast )
		{
			FOR_EACH_SITE ( site )
				drv.compare( APUPinsVoltage_pass1[pinPointer + site*numAPUPins_pass1].value, ftlIndex, site, DLogDesc[DSIndex] );
			ftlIndex++;
			DSIndex++;
		}
		else
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, APUPinsVoltage_pass1, numAPUPins_pass1*NUM_SITES, pinPointer, numAPUPins_pass1 );
		}
	}

	/*	CS1P	CS2P	CS3P	*/
	for ( pinPointer = 0; pinPointer < numCSInputs; ++pinPointer )
	{
		if ( firstToLast )
		{
			FOR_EACH_SITE ( site )
				drv.compare( CSxPInputPinsVoltage[pinPointer + site*numCSInputs].value, ftlIndex, site, DLogDesc[DSIndex] );
			ftlIndex++;
			DSIndex++;
		}
		else
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, CSxPInputPinsVoltage, numCSInputs*NUM_SITES, pinPointer, numCSInputs );
		}
	}

	/*	VCP		CC		CB		CA	*/
	for ( pinPointer = 0; pinPointer < numSPUPins_pass1; ++pinPointer )
	{
		if ( firstToLast )
		{
			FOR_EACH_SITE ( site )
				drv.compare( SPUPinsVoltage_pass1[pinPointer + site*numSPUPins_pass1].value, ftlIndex, site, DLogDesc[DSIndex] );
			ftlIndex++;
			DSIndex++;
		}
		else
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, SPUPinsVoltage_pass1, numSPUPins_pass1*NUM_SITES, pinPointer, numSPUPins_pass1 );
		}
	}

	///* VREG_SNS */
	//if ( firstToLast )
	//	drv.compare( Vreg_sns_voltage, ftlIndex++, DLogDesc[DSIndex++] );
	//else
	//	msLogResultAll( DSIndex++, Vreg_sns_voltage, NUM_SITES );


	/* Vreg_SNS HA LA	HB	LB	HC	LC	SDO	SDI	SCK	STRn */
	for ( pinPointer = 0; pinPointer < numDPINs_pass1; ++pinPointer )
	{
		if ( firstToLast )
		{
			FOR_EACH_SITE ( site )
				drv.compare( DPINsVoltage_pass1[pinPointer*NUM_SITES + site].value, ftlIndex, site, DLogDesc[DSIndex] );
			ftlIndex++;
			DSIndex++;
		}
		else
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, DPINsVoltage_pass1, numDPINs_pass1*NUM_SITES, pinPointer*NUM_SITES, 1 );
		}
	}

	/*	GHA		KGND	CP4		CP2		CP1		CP6		VIO		OOR		LSSC	GLC		SC		GHC		LSSB	GLB		GHB		LSSA	GLA		SA	*/
	for ( pinPointer = 0; pinPointer < numAPUPins_pass2; ++pinPointer )
	{
		if ( firstToLast )
		{
			FOR_EACH_SITE ( site )
				drv.compare( APUPinsVoltage_pass2[pinPointer + site*numAPUPins_pass2].value, ftlIndex, site, DLogDesc[DSIndex] );
			ftlIndex++;
			DSIndex++;
		}
		else
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, APUPinsVoltage_pass2, numAPUPins_pass2*NUM_SITES, pinPointer, numAPUPins_pass2 );
		}
	}

	/*	CS1M	CS2M	CS3M	*/
	for ( pinPointer = 0; pinPointer < numCSInputs; ++pinPointer )
	{
		if ( firstToLast )
		{
			FOR_EACH_SITE ( site )
				drv.compare( CSxMInputPinsVoltage[pinPointer + site*numCSInputs].value, ftlIndex, site, DLogDesc[DSIndex] );
			ftlIndex++;
			DSIndex++;
		}
		else
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, CSxMInputPinsVoltage, numCSInputs*NUM_SITES, pinPointer, numCSInputs );
		}
	}

	if ( firstToLast )
	{
		drv.compare( enableVoltage, ftlIndex++, DLogDesc[DSIndex++] );
		drv.compare( VBRGVoltage, ftlIndex++, DLogDesc[DSIndex++] );
		drv.compare( PGndVoltage, ftlIndex++, DLogDesc[DSIndex++] );
	}
	else
	{
		msLogResultAll( DSIndex++, enableVoltage, NUM_SITES );
		msLogResultAll( DSIndex++, VBRGVoltage, NUM_SITES );
		msLogResultAll( DSIndex++, PGndVoltage, NUM_SITES );
	}

}

void contact_PR_ForceI_07( int &DSIndex, bool firstToLast )
{
	const double	APUTestCurrents_pass1[] = {
					/*	PGND	VREG	CP3		CP5		DIAG	RESET	SAL		SBL		CS2O	CS3O	SB	*/
						-2.0,	-4.0,	2.0,	-2.0,	-2.0,	-2.0,	-2.0,	-2.0,	-2.0,	-2.0,	2.0
					},
					APUTestCurrents_pass2[] = {
					/*	GHA		KGND	CP4		CP2		CP1		CP6		VIO		ENABLE	POK		SCL		CS3M	LSSC	GLC		SC		GHC		LSSB	GLB		GHB		LSSA	GLA		SA	*/
						2.0,	-2.0,	2.0,	2.0,	2.0,	-2.0,	-2.0,	-2.0,	-2.0,	-2.0,	-0.01,	2.0,	2.0,	2.0,	2.0,	2.0,	2.0,	2.0,	2.0,	2.0,	2.0	
					};

	const double	dPinCurrent		= -2.0,
					SPUTestCurrent	= -2.0;

	const int	numAPUPins_pass1 = 11,
				numSPUPins_pass1 = 4,
				numDPINs_pass1 = 11,
				numAPUPins_pass2 = 21;

	ACCUMULATOR_STR APUTestCurrents_pass1_accum[44],
					APUTestCurrents_pass2_accum[84];

	int pinPointer, sitePointer, site;

	int ftlIndex = 0;

	RESULTS_STR APUPinsVoltage_pass1[44],
				SPUPinsVoltage_pass1[16],
				DPINsVoltage_pass1[44],
				APUPinsVoltage_pass2[84],
				VBRGVoltage[NUM_SITES],
				CS3PVoltage[NUM_SITES],
				ENABLEPADVoltage[NUM_SITES];



	// Make sure decoupling capacitors are disconnected.
	cbitopen ( CAPACITORDISCONNECTS_GP );

	// Pass 1.

	// Set up connections for continuity tests.
	cbitclose ( C3_EPADTOGND_OR_APU_GP,		C6_DPINTOGXYDIV_OR_DIRECT_GP,	C40_APUTOCSXM_OR_CP3_SB_CP5_GP,
				C24_APUDISC_OR_SX_GP,		C13_APUDISC_OR_DIAG_GP,			C18_DPINDISC_OR_HX_LX_GP,
				C27_SPUDISC_OR_CX_SX_GP );	
	gprclosem ( GPM_UP4_APU_GP );
	maton( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, FALSE );
	hcmuxon( MPUH_2_HCM_GP, HCM_VBB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	lwait( T_MIXED_CLOSE );

	// Force 0 V on specific pins.
	mpuset( VBB_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_40MA, 0.0, 0.04, -0.04 );	
	
	// Force test currents.
	for ( pinPointer = 0; pinPointer < numAPUPins_pass1; ++pinPointer )
		for ( sitePointer = 0; sitePointer < NUM_SITES; ++sitePointer )
			APUTestCurrents_pass1_accum[pinPointer + numAPUPins_pass1*sitePointer].value1 = APUTestCurrents_pass1[pinPointer];

	apu12kelvinmode( CONTFI1APUTEST_07_PR_GP, APU12_KELVIN_ON );
	groupsetaccumulator( APUTestCurrents_pass1_accum, numAPUPins_pass1*NUM_SITES );
	apu12set( CONTFI1APUTEST_07_PR_GP, APU12_FI, USE_ACCUM, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );


	sp100set( CONTFI1SPUTEST_06_GP, SP_FI, SPUTestCurrent, SP_10V, SP_20MA );	

	dpinviset( "CONTFI1DPINTEST_PR", DPIN_FI, dPinCurrent, DPIN_10V, DPIN_8MA, 2, -2, MS_ALL );	

	// Measure pin voltages.
	/*	PGND	VREG	CP3		CP5		DIAG	RESET	SAL		SBL		CS2O	CS3O	SB	*/
	apu12mv( CONTFI1APUTEST_07_PR_GP, 21, 11 );
	groupgetresults( APUPinsVoltage_pass1, numAPUPins_pass1*NUM_SITES );

	/*	VCP		CC		CB		CA	*/
	sp100mv( CONTFI1SPUTEST_06_GP, SP_MV_1X, SP_MI_1X, 21, 11 );
	groupgetresults( SPUPinsVoltage_pass1, numSPUPins_pass1*NUM_SITES );

	/* VREG_SNS	HA	LA	HB	LB	HC	LC	SDO	SDI	SCK	STRn */
	dpinmv( "CONTFI1DPINTEST_PR", 21, 11 );
	groupgetresults( DPINsVoltage_pass1, numDPINs_pass1*NUM_SITES );

	// Remove test currents.
	apu12kelvinmode( CONTFI1APUTEST_07_PR_GP, APU12_KELVIN_OFF );
	apu12set( CONTFI1APUTEST_07_PR_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( CONTFI1SPUTEST_06_GP, SP_FV, 0.0, SP_10V, SP_20MA );
	dpinviset( "CONTFI1DPINTEST_PR", DPIN_FV, 0.0, DPIN_10V, DPIN_8MA, 2, -2, MS_ALL );

	// Discharge any capacitance.
	lwait( 5 MSEC );

	apu12set( CONTFI1APUTEST_07_PR_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( CONTFI1SPUTEST_06_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
	dpinviset( "CONTFI1DPINTEST_PR", DPIN_OFF, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	// Reset relays.
	matoff( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, FALSE );
	cbitopen(	C6_DPINTOGXYDIV_OR_DIRECT_GP,	C40_APUTOCSXM_OR_CP3_SB_CP5_GP,	C13_APUDISC_OR_DIAG_GP );
	matoff( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, FALSE );

	lwait( T_MIXED_OPEN );

	// Pass 2.

	// Set up relays for continuity tests.
	cbitclose(	C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP, C14_APUTOEPAD_OR_SDO_GP,
				C41_APUTOCSXO_OR_CP2_CP6_SC_GP,		C49_VBRGTOVBB_OR_DISC_GP );

	gprclosem(	GPM_UP3_APU_GP, GPM_UP1_APU_GP );

	lwait( T_MIXED_CLOSE );

	// Force 0 V on specific pins.
	apu12set( VREG_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( CONTFI2SPUFORCE_GP, SP_FV, 0.0, SP_10V, SP_20MA );

	// Force test currents.
	for ( pinPointer = 0; pinPointer < numAPUPins_pass2; ++pinPointer )
		for ( sitePointer = 0; sitePointer < NUM_SITES; ++sitePointer )
			APUTestCurrents_pass2_accum[pinPointer + numAPUPins_pass2*sitePointer].value1 = APUTestCurrents_pass2[pinPointer];

	apu12kelvinmode( CONTFI2APUTEST_07_PR_GP, APU12_KELVIN_ON );
	groupsetaccumulator( APUTestCurrents_pass2_accum, numAPUPins_pass2*NUM_SITES );
	apu12set( CONTFI2APUTEST_07_PR_GP, APU12_FI, USE_ACCUM, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

	dpinviset( "Enable", DPIN_FI, dPinCurrent, DPIN_10V, DPIN_8MA, 2, -2, MS_ALL );

	// Measure pin voltages.
	/*	GHA		KGND	CP4		CP2		CP1		CP6		VIO		ENABLE	POK		SCL		CS3M	LSSC	GLC		SC		GHC		LSSB	GLB		GHB		LSSA	GLA		SA	*/
	apu12mv( CONTFI2APUTEST_07_PR_GP, 21, 11 );
	groupgetresults( APUPinsVoltage_pass2, numAPUPins_pass2*NUM_SITES );

	/* ENABLE Pad */
	dpinmv( "Enable", 21, 11 );
	groupgetresults( ENABLEPADVoltage, NUM_SITES );

	// Remove test currents.
	apu12kelvinmode( CONTFI2APUTEST_07_PR_GP, APU12_KELVIN_OFF );
	apu12set( CONTFI2APUTEST_07_PR_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	dpinviset( "Enable", DPIN_FV, 0.0, DPIN_10V, DPIN_8MA, 2, -2, MS_ALL );
	lwait( 5 MSEC );
	apu12set( CONTFI2APUTEST_07_PR_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	dpinviset( "Enable", DPIN_OFF, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	// Disconnect voltage sources.
	apu12set( VREG_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( CONTFI2SPUFORCE_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
	mpuset( VBB_MPU_GP, MPU_OFF, MPU_10V_40MA, 0.0, 0.04, -0.04 );


	// Reset relays.
	hcmuxoff( MPUH_2_HCM_GP, HCM_VBB_RELAY, HCMUX_RESET_ON);
	gpropenm( GPM_UP4_APU_GP,	GPM_UP3_APU_GP,	GPM_UP1_APU_GP );
	cbitopen(	C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP,	C14_APUTOEPAD_OR_SDO_GP,				C18_DPINDISC_OR_HX_LX_GP,	C27_SPUDISC_OR_CX_SX_GP,
				C24_APUDISC_OR_SX_GP,					C41_APUTOCSXO_OR_CP2_CP6_SC_GP,			C3_EPADTOGND_OR_APU_GP );


	// Pass 3

	// Set up relays for continuity tests.
	cbitclose( C49_VBRGTOVBB_OR_DISC_GP );
	maton( SPUC_H_MATIN_GP, VBRG_MTX_MAT_GP );
	maton( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP );

	lwait( T_MIXED_CLOSE );

	// Force 0 V on specific pins.
	sp100set( VCP_SPU_GP, SP_FV, 0.0, SP_10V, SP_20MA );

	// Force test currents.
	sp100set( VBRG_SPU_GP, SP_FI, 2.0, SP_10V, SP_20MA );
	apu12kelvinmode( CS3P_APU_GP, APU12_KELVIN_ON );
	apu12set( CS3P_APU_GP, APU12_FI, -2.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );

	// Measure pin voltages.
	/* VBRG */
	sp100mv( VBRG_SPU_GP, SP_MV_1X, SP_MI_1X, 21, 11.0 );
	groupgetresults( VBRGVoltage, NUM_SITES );

	/* CS3P Pad */
	apu12mv( CS3P_APU_GP, 21, 11.0 );
	groupgetresults( CS3PVoltage, NUM_SITES );

	// Remove test currents.
	sp100set( VBRG_SPU_GP, SP_FV, 0.0, SP_10V, SP_20MA );
	apu12kelvinmode( CS3P_APU_GP, APU12_KELVIN_OFF );
	apu12set( CS3P_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	lwait( 5 MSEC );
	sp100set( VBRG_SPU_GP, SP_OFF, 2.0, SP_10V, SP_20MA );
	apu12set( CS3P_APU_GP, APU12_OFF, -2.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	
	// Disconnect voltage sources.
	sp100set( VCP_SPU_GP, SP_OFF, 0.0, SP_10V, SP_20MA );

	// Reset relays.
	cbitopen( C49_VBRGTOVBB_OR_DISC_GP );
	matoff( SPUC_H_MATIN_GP, VBRG_MTX_MAT_GP );
	matoff( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP );

	cbitclose ( CAPACITORDISCONNECTS_GP );

	// Datalog results.
	
	/*	PGND	VREG	CP3		CP5		DIAG	RESET	SAL		SBL		CS2O	CS3O	SB	*/
	for ( pinPointer = 0; pinPointer < numAPUPins_pass1; ++pinPointer )
	{
		if ( firstToLast )
		{
			FOR_EACH_SITE ( site )
				drv.compare( APUPinsVoltage_pass1[pinPointer + site*numAPUPins_pass1].value, ftlIndex, site, DLogDesc[DSIndex] );
			ftlIndex++;
			DSIndex++;
		}
		else
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, APUPinsVoltage_pass1, numAPUPins_pass1*NUM_SITES, pinPointer, numAPUPins_pass1 );
		}
	}

	/*	VCP		CC		CB		CA	*/
	for ( pinPointer = 0; pinPointer < numSPUPins_pass1; ++pinPointer )
	{
		if ( firstToLast )
		{
			FOR_EACH_SITE ( site )
				drv.compare( SPUPinsVoltage_pass1[pinPointer + site*numSPUPins_pass1].value, ftlIndex, site, DLogDesc[DSIndex] );
			ftlIndex++;
			DSIndex++;
		}
		else
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, SPUPinsVoltage_pass1, numSPUPins_pass1*NUM_SITES, pinPointer, numSPUPins_pass1 );
		}
	}

	/* VREG_SNS	HA	LA	HB	LB	HC	LC	SDO	SDI	SCK	STRn */
	for ( pinPointer = 0; pinPointer < numDPINs_pass1; ++pinPointer )
	{
		if ( firstToLast )
		{
			FOR_EACH_SITE ( site )
				drv.compare( DPINsVoltage_pass1[pinPointer*NUM_SITES + site].value, ftlIndex, site, DLogDesc[DSIndex] );
			ftlIndex++;
			DSIndex++;
		}
		else
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, DPINsVoltage_pass1, numDPINs_pass1*NUM_SITES, pinPointer*NUM_SITES, 1 );
		}
	}

	/*	GHA		KGND	CP4		CP2		CP1		CP6		VIO		ENABLE	POK		SCL		CS3M	LSSC	GLC		SC		GHC		LSSB	GLB		GHB		LSSA	GLA		SA	*/
	for ( pinPointer = 0; pinPointer < numAPUPins_pass2; ++pinPointer )
	{
		if ( firstToLast )
		{
			FOR_EACH_SITE ( site )
				drv.compare( APUPinsVoltage_pass2[pinPointer + site*numAPUPins_pass2].value, ftlIndex, site, DLogDesc[DSIndex] );
			ftlIndex++;
			DSIndex++;
		}
		else
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, APUPinsVoltage_pass2, numAPUPins_pass2*NUM_SITES, pinPointer, numAPUPins_pass2 );
		}
	}

	if ( firstToLast )
	{
		drv.compare( ENABLEPADVoltage, ftlIndex++, DLogDesc[DSIndex++] );
		drv.compare( VBRGVoltage, ftlIndex++, DLogDesc[DSIndex++] );
		drv.compare( CS3PVoltage, ftlIndex++, DLogDesc[DSIndex++] );
	}
	else
	{
		msLogResultAll( DSIndex++, ENABLEPADVoltage );
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		msLogResultAll( DSIndex++, VBRGVoltage );
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		msLogResultAll( DSIndex++, CS3PVoltage );
	}
	
	if( !firstToLast )
		cbitclose(	C50_PROBEA_GP,
					C51_PROBEB_GP,
					C52_PROBEC_GP );
	

}
// Test Function: PostContinuity
ETS_PRGFLOW_FUNC PostContinuity( int DSIndex, LPCTSTR TestLabel )
{
	const int	dsIndexAdder06Pr	= 114,	// Gate leaakage datalogs start 114 rows after end of 06 Probe datalogs
				dsIndexAdder07Pr	= 5,	// Gate leaakage datalogs start 1 row after end of 07 Probe datalogs
				dsIndexAdder06FT	= 304,	// Gate leaakage datalogs start 304 rows after end of 06 Final Test datalogs
				dsIndexAdder07FT	= 215;	// Gate leaakage datalogs start 215 rows after end of 07 Final Test datalogs

	int dsIndexAdder;

     
 	alarmset( ALARM_OVERRANGE, OFF );
	alarmset( ALARM_CLAMP, OFF );

	if( location ==PROBETEST)
		if( product == A491061 )
		{
			DSIndex += 186;
			dsIndexAdder = dsIndexAdder06Pr;
			SetTestNumber( TestNmbr[DSIndex] );
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			contact_PR_ForceV_06( DSIndex );
		}
		else
		{
			DSIndex += 295;
			dsIndexAdder = dsIndexAdder07Pr;
			SetTestNumber( TestNmbr[DSIndex] );
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			contact_PR_ForceV_06( DSIndex );
		}
	else
		if( product == A491061 )
		{
			dsIndexAdder = dsIndexAdder06FT;
			SetTestNumber( TestNmbr[DSIndex] );
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			contact_FT_ForceV_06( DSIndex );
		}
		else
		{
			DSIndex += 97;
			dsIndexAdder = dsIndexAdder07FT;
			SetTestNumber( TestNmbr[DSIndex] );
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			contact_FT_ForceV_07( DSIndex );
		}

	DSIndex += dsIndexAdder;
	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	testGateLeakage( DSIndex );

	alarmset( ALARM_ALL, ON );
    //             hvmatclr();
     
    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

void contact_PR_ForceV_06( int &DSIndex )
{
	const double	vForce[] = { 0.1, -0.1 };

	const unsigned int	numEvenAPUPinsPass1	= 11,
						numEvenSPUPinsPass1	= 2,
						numEvenDPINsPass1 = 6,
						numOddAPUPinsPass1 = 11,
						numOddSPUPinsPass1 = 2,
						numOddDPINsPass1 = 6,
						numEvenAPUPinsPass2 = 5,
						numOddAPUPinsPass2 = 4;

	unsigned int	evenOddPointer,
					vForcePointer,
					pinPointer;

	bool			forcingHighV;

	RESULTS_STR		evenAPUPinsHighCurrent_Pass1[44],
					evenAPUPinsLowCurrent_Pass1[48],
					evenSPUPinsHighCurrent_Pass1[8],
					evenSPUPinsLowCurrent_Pass1[8],
					evenDPINsHighCurrent_Pass1[24],
					evenDPINsLowCurrent_Pass1[24],
					oddAPUPinsHighCurrent_Pass1[44],
					oddAPUPinsLowCurrent_Pass1[44],
					oddSPUPinsHighCurrent_Pass1[8],
					oddSPUPinsLowCurrent_Pass1[8],
					oddDPINsHighCurrent_Pass1[24],
					oddDPINsLowCurrent_Pass1[24],
					VBBHighCurrent[NUM_SITES],
					VBBLowCurrent[NUM_SITES],
					evenAPUPinsHighCurrent_Pass2[20],
					evenAPUPinsLowCurrent_Pass2[20],
					CAHighCurrent[NUM_SITES],
					CALowCurrent[NUM_SITES],
					oddAPUPinsHighCurrent_Pass2[16],
					oddAPUPinsLowCurrent_Pass2[16],
					CS3PHighCurrent[NUM_SITES],
					CS3PLowCurrent[NUM_SITES];


	// This is the last test so bring all pins down from the default state.
	apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( OOR_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( VREG_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	lwait( 5 MSEC );	// Discharge capacitors.

	apu12set( VIO_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( OOR_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( VREG_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( VBB_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	dpindisconnect( MS_ALL, NULL );

	cbitopen(	C0_VBBCAPTODISCHARGE_OR_VBB_GP,		C1_VREGCPCAPTODISCHARGE_OR_VREGCP_GP,
				C2_VCPCPCAPTODISCHARGE_OR_VCPCP_GP,	C6_DPINTOGXYDIV_OR_DIRECT_GP,
				C16_SDOTODPIN_OR_BUFFER_GP,			C18_DPINDISC_OR_HX_LX_GP,
				C19_APUTOSA_OR_ENABLE_GP,			C20_APUTOGLB_OR_LB_GP,
				C38_CSXP_CSXM_DISC_OR_COMMON_GP,	C49_VBRGTOVBB_OR_DISC_GP,
				C57_GNDDISC_OR_SX_GP,				C59_GNDDISC_OR_LSSX_GP,
				C60_GNDDISC_OR_CSXM_GP
			);

	cbitopen( C50_PROBEA_GP,
			  C51_PROBEB_GP,
			  C52_PROBEC_GP);

	gpropenm( GPM_UP2_APU_GP );

	// Pass 1

	cbitclose(	C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP,	C3_EPADTOGND_OR_APU_GP,			/*C14_APUTOEPAD_OR_SDO_GP,*/
				C6_DPINTOGXYDIV_OR_DIRECT_GP,			C40_APUTOCSXM_OR_CP3_SB_CP5_GP, C41_APUTOCSXO_OR_CP2_CP6_SC_GP,
				C49_VBRGTOVBB_OR_DISC_GP,				C25_SPUDISC_OR_VBRG_SX_GP,		C13_APUDISC_OR_DIAG_GP,
				C18_DPINDISC_OR_HX_LX_GP,				C27_SPUDISC_OR_CX_SX_GP,		C24_APUDISC_OR_SX_GP
				);

	gprclosem( GPM_UP4_APU_GP, GPM_UP3_APU_GP, GPM_UP1_APU_GP );

	maton( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, FALSE );

	hcmuxon( MPUH_2_HCM_GP, HCM_VBB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	
	lwait( T_MIXED_CLOSE );

	for( evenOddPointer = 0; evenOddPointer < 2; evenOddPointer++ )
	{
		//if( evenOddPointer == 0 )	// Force 0V on odd pins
		//{
		//	apu12set( FV1_ODD_APU_06_PR_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
		//	sp100set( FV1_ODD_SPU_06_PR_GP, SP_FV, 0.0, SP_10V, SP_20MA );
		//	dpinviset( "FV1_ODD_DPINS_06_PR", DPIN_FV, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
		//	mpuset( VBB_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_40MA, 0.0, 0.04, -0.04 );
		//}
		//else						// Force 0V on even pins
		//{
		//	apu12set( FV1_EVEN_APU_06_PR_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
		//	sp100set( FV1_EVEN_SPU_06_PR_GP, SP_FV, 0.0, SP_10V, SP_20MA );
		//	dpinviset( "FV1_EVEN_DPINS_06_PR", DPIN_FV, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
		//}

		for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
		{
			// Force test voltage
			if( evenOddPointer == 0 )	// Force even pins
			{
				apu12set( FV1_EVEN_APU_06_PR_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				sp100set( FV1_EVEN_SPU_06_PR_GP, SP_FV, vForce[vForcePointer], SP_10V, SP_20MA );
				dpinviset( "FV1_EVEN_DPINS_06_PR", DPIN_FV, vForce[vForcePointer], DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

				lwait( 100 MSEC );

				/*	GHA	CP3 CP1 CP6 DIAG VIO LSSC GHC GLB SB LSSA	*/
				apu12mi( FV1_EVEN_APU_06_PR_GP, APU12_MI_10X, 21, 11 );
				groupgetresults( (forcingHighV = (vForcePointer == 0)) ? evenAPUPinsHighCurrent_Pass1 : evenAPUPinsLowCurrent_Pass1, numEvenAPUPinsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? evenAPUPinsHighCurrent_Pass1 : evenAPUPinsLowCurrent_Pass1, numEvenAPUPinsPass1*NUM_SITES );

				/*	VBRG CC	*/
				sp100mi( FV1_EVEN_SPU_06_PR_GP, SP_MV_1X, SP_MI_100X, 21, 11 );
				groupgetresults( forcingHighV ? evenSPUPinsHighCurrent_Pass1 : evenSPUPinsLowCurrent_Pass1, numEvenSPUPinsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? evenSPUPinsHighCurrent_Pass1 : evenSPUPinsLowCurrent_Pass1, numEvenSPUPinsPass1*NUM_SITES );

				/*	VREG_SNS HA	HB	HC	SDO	SCK	*/
				dpinmi( "FV1_EVEN_DPINS_06_PR", 21, 11, MS_ALL );
				groupgetresults( forcingHighV ? evenDPINsHighCurrent_Pass1 : evenDPINsLowCurrent_Pass1, numEvenDPINsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? evenDPINsHighCurrent_Pass1 : evenDPINsLowCurrent_Pass1, numEvenDPINsPass1*NUM_SITES );
				
				apu12set( FV1_EVEN_APU_06_PR_GP, APU12_OFF, vForce[vForcePointer], APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				sp100set( FV1_EVEN_SPU_06_PR_GP, SP_OFF, vForce[vForcePointer], SP_10V, SP_20MA );
				dpinviset( "FV1_EVEN_DPINS_06_PR", DPIN_OFF, vForce[vForcePointer], DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
			}
			else						// Force odd pins
			{
				apu12set( FV1_ODD_APU_06_PR_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				sp100set( FV1_ODD_SPU_06_PR_GP, SP_FV, vForce[vForcePointer], SP_10V, SP_20MA );
				dpinviset( "FV1_ODD_DPINS_06_PR", DPIN_FV, vForce[vForcePointer], DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
				mpuset( VBB_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_40MA, vForce[vForcePointer], 0.04, -0.04 );

				lwait( 5 MSEC );

				/*	VREG CP4 CP2 CP5 OOR GLC SC LSSB GHB GLA SA	*/
				apu12mi( FV1_ODD_APU_06_PR_GP, APU12_MI_10X, 21, 11 );
				groupgetresults( (forcingHighV = (vForcePointer == 0)) ? oddAPUPinsHighCurrent_Pass1 : oddAPUPinsLowCurrent_Pass1, numOddAPUPinsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? oddAPUPinsHighCurrent_Pass1 : oddAPUPinsLowCurrent_Pass1, numOddAPUPinsPass1*NUM_SITES );

				/*	VCP	CB	*/
				sp100mi( FV1_ODD_SPU_06_PR_GP, SP_MV_1X, SP_MI_100X, 21, 11 );
				groupgetresults( forcingHighV ? oddSPUPinsHighCurrent_Pass1: oddSPUPinsLowCurrent_Pass1, numOddSPUPinsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? oddSPUPinsHighCurrent_Pass1: oddSPUPinsLowCurrent_Pass1, numOddSPUPinsPass1*NUM_SITES );

				/*	ENABLE	LA	LB	LC	SDI	STRn	*/
				dpinmi( "FV1_ODD_DPINS_06_PR", 21, 11, MS_ALL );
				groupgetresults( forcingHighV ? oddDPINsHighCurrent_Pass1 : oddDPINsLowCurrent_Pass1, numOddDPINsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? oddDPINsHighCurrent_Pass1 : oddDPINsLowCurrent_Pass1, numOddDPINsPass1*NUM_SITES );

				/* VBB	*/
				mpumi( VBB_MPU_GP, 21, 11 );
				groupgetresults( forcingHighV ? VBBHighCurrent : VBBLowCurrent, NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? VBBHighCurrent : VBBLowCurrent, NUM_SITES );		
				
				apu12set( FV1_ODD_APU_06_PR_GP, APU12_OFF, vForce[vForcePointer], APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				sp100set( FV1_ODD_SPU_06_PR_GP, SP_OFF, vForce[vForcePointer], SP_10V, SP_20MA );
				dpinviset( "FV1_ODD_DPINS_06_PR", DPIN_OFF, vForce[vForcePointer], DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
				mpuset( VBB_MPU_GP, MPU_OFF, MPU_10V_40MA, vForce[vForcePointer], 0.04, -0.04 );
	
			}
		}
	}

	// Power down and disconnect everything.

	apu12set( FV1_ODD_APU_06_PR_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( FV1_ODD_SPU_06_PR_GP, SP_FV, 0.0, SP_10V, SP_20MA );
	dpinviset( "FV1_ODD_DPINS_06_PR", DPIN_FV, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	mpuset( VBB_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_40MA, 0.0, 0.04, -0.04 );

	lwait( 1 MSEC );

	apu12set( FV1_ODD_APU_06_PR_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( FV1_ODD_SPU_06_PR_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
	dpinviset( "FV1_ODD_DPINS_06_PR", DPIN_OFF, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	mpuset( VBB_MPU_GP, MPU_OFF, MPU_10V_40MA, 0.0, 0.04, -0.04 );
	apu12set( FV1_EVEN_APU_06_PR_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( FV1_EVEN_SPU_06_PR_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
	dpinviset( "FV1_EVEN_DPINS_06_PR", DPIN_OFF, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	hcmuxoff( MPUH_2_HCM_GP, HCM_VBB_RELAY, HCMUX_RESET_ON);

	matoff( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, FALSE );

	gpropenm( GPM_UP3_APU_GP );

	cbitopen(	C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP,	C14_APUTOEPAD_OR_SDO_GP,
				C6_DPINTOGXYDIV_OR_DIRECT_GP,			C40_APUTOCSXM_OR_CP3_SB_CP5_GP,
				C41_APUTOCSXO_OR_CP2_CP6_SC_GP,			C49_VBRGTOVBB_OR_DISC_GP,
				C25_SPUDISC_OR_VBRG_SX_GP,				C13_APUDISC_OR_DIAG_GP,
				C18_DPINDISC_OR_HX_LX_GP,				C24_APUDISC_OR_SX_GP
				);

	// Pass 2

	// Connect resources

	cbitclose( C24_APUDISC_OR_SX_GP );

	// Force 0 V on static resources.
	//apu12set( FV2_STATIC_APU_06_PR_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	
	for( evenOddPointer = 0; evenOddPointer < 2; evenOddPointer++ )
	{
		//if( evenOddPointer == 0 )	// Force 0V on odd pins
		//	apu12set( FV2_ODD_APU_06_PR_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
		//else						// Force 0V on even pins
		//{
		//	apu12set( FV2_EVEN_APU_06_PR_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
		//	sp100set( SPU_A_SPU_GP, SP_FV, 0.0, SP_10V, SP_20MA );
		//}

		for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
		{
			// Force test voltage
			if( evenOddPointer == 0 )	// Force even pins
			{
				apu12set( FV2_EVEN_APU_06_PR_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				sp100set( SPU_B_SPU_GP, SP_FV, vForce[vForcePointer], SP_10V, SP_20MA );

				lwait( 5 MSEC );

				/*	Pgnd CS1P CS1O CS2M CS3O */
				apu12mi( FV2_EVEN_APU_06_PR_GP, APU12_MI_10X, 21, 11 );
				groupgetresults( (forcingHighV = (vForcePointer == 0)) ? evenAPUPinsHighCurrent_Pass2 : evenAPUPinsLowCurrent_Pass2, numEvenAPUPinsPass2*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? evenAPUPinsHighCurrent_Pass2 : evenAPUPinsLowCurrent_Pass2, numEvenAPUPinsPass2*NUM_SITES );

				/*	CA	*/
				sp100mi( SPU_B_SPU_GP, SP_MV_1X, SP_MI_100X, 21, 11 );
				groupgetresults( forcingHighV ? CAHighCurrent : CALowCurrent, NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? CAHighCurrent : CALowCurrent, NUM_SITES );
				
				apu12set( FV2_EVEN_APU_06_PR_GP, APU12_OFF, vForce[vForcePointer], APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				sp100set( SPU_A_SPU_GP, SP_OFF, vForce[vForcePointer], SP_10V, SP_20MA );

			}
			else						// Force odd pins
			{
				apu12set( FV2_ODD_APU_06_PR_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

				lwait( 5 MSEC );

				/*	CS1M CS2P CS2O CS3M	*/
				apu12mi( FV2_ODD_APU_06_PR_GP, APU12_MI_10X, 21, 11 );
				groupgetresults( (forcingHighV = (vForcePointer == 0)) ? oddAPUPinsHighCurrent_Pass2 : oddAPUPinsLowCurrent_Pass2, numOddAPUPinsPass2*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? oddAPUPinsHighCurrent_Pass2 : oddAPUPinsLowCurrent_Pass2, numOddAPUPinsPass2*NUM_SITES );
				
				apu12set( FV2_ODD_APU_06_PR_GP, APU12_OFF, vForce[vForcePointer], APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
			}
		}
	}

	// Power down and disconnect everything.

	apu12set( FV2_ODD_APU_06_PR_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

	lwait( 1 MSEC );
	
	apu12set( FV2_ODD_APU_06_PR_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( FV2_EVEN_APU_06_PR_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( SPU_B_SPU_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
	apu12set( FV2_STATIC_APU_06_PR_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

	gpropenm( GPM_UP4_APU_GP, GPM_UP1_APU_GP );

	cbitopen( C24_APUDISC_OR_SX_GP, C3_EPADTOGND_OR_APU_GP, C27_SPUDISC_OR_CX_SX_GP );

	// Pass 3

	// Connect resources

	// Force 0 V on static resources.
	//apu12set( FV3_STATIC_APU_06_PR_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		// Force test voltage
		apu12set( CS3P_APU_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

		lwait( 5 MSEC );

		/*	CS3P	*/
		apu12mi( CS3P_APU_GP, APU12_MI_10X, 21, 11 );
		groupgetresults( (forcingHighV = (vForcePointer == 0)) ? CS3PHighCurrent : CS3PLowCurrent, NUM_SITES );
		msScaleDataAll( 1.0E3, forcingHighV ? CS3PHighCurrent : CS3PLowCurrent, NUM_SITES );
		
		apu12set( CS3P_APU_GP, APU12_OFF, vForce[vForcePointer], APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	}

	// Power down and disconnect everything.

	apu12set( CS3P_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

	lwait( 1 MSEC );

	apu12set( CS3P_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( FV3_STATIC_APU_06_PR_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				
	// Datalog everything

	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		/*	VREG CP4 CP2 CP5 OOR GLC SC LSSB GHB GLA SA	*/
		for ( pinPointer = 0; pinPointer < numOddAPUPinsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, (forcingHighV = (vForcePointer == 0)) ? oddAPUPinsHighCurrent_Pass1 : oddAPUPinsLowCurrent_Pass1, numOddAPUPinsPass1*NUM_SITES, pinPointer, numOddAPUPinsPass1 );
		}

		/*	VCP	CB	*/
		for ( pinPointer = 0; pinPointer < numOddSPUPinsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, forcingHighV ? oddSPUPinsHighCurrent_Pass1 :oddSPUPinsLowCurrent_Pass1, numOddSPUPinsPass1*NUM_SITES, pinPointer, numOddSPUPinsPass1 );
		}

		/*	ENABLE	LA	LB	LC	SDI	STRn	*/
		for ( pinPointer = 0; pinPointer < numOddDPINsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, forcingHighV ? oddDPINsHighCurrent_Pass1 : oddDPINsLowCurrent_Pass1, numOddDPINsPass1*NUM_SITES, pinPointer*NUM_SITES, 1 );
		}

		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, forcingHighV ? VBBHighCurrent : VBBLowCurrent, NUM_SITES );
	}

	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		/*	GHA	CP3 CP1 CP6 DIAG VIO LSSC GHC GLB SB LSSA	*/
		for ( pinPointer = 0; pinPointer < numEvenAPUPinsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, (forcingHighV = (vForcePointer == 0)) ? evenAPUPinsHighCurrent_Pass1 : evenAPUPinsLowCurrent_Pass1, numEvenAPUPinsPass1*NUM_SITES, pinPointer, numEvenAPUPinsPass1 );
		}

		/*	VBRG CC	*/
		for ( pinPointer = 0; pinPointer < numEvenSPUPinsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, forcingHighV ? evenSPUPinsHighCurrent_Pass1 :evenSPUPinsLowCurrent_Pass1, numEvenSPUPinsPass1*NUM_SITES, pinPointer, numEvenSPUPinsPass1 );
		}

		/*	VREG_SNS HA	HB	HC	SDO	SCK	*/
		for ( pinPointer = 0; pinPointer < numEvenDPINsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, forcingHighV ? evenDPINsHighCurrent_Pass1 : evenDPINsLowCurrent_Pass1, numEvenDPINsPass1*NUM_SITES, pinPointer*NUM_SITES, 1 );
		}
	}

	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		/*	CS1M CS2P CS2O CS3M	*/
		for ( pinPointer = 0; pinPointer < numOddAPUPinsPass2; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, (forcingHighV = (vForcePointer == 0)) ? oddAPUPinsHighCurrent_Pass2 : oddAPUPinsLowCurrent_Pass2, numOddAPUPinsPass2*NUM_SITES, pinPointer, numOddAPUPinsPass2 );
		}
	}

	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		/*	Pgnd CS1P CS1O CS2M CS3O */
		for ( pinPointer = 0; pinPointer < numEvenAPUPinsPass2; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, (vForcePointer == 0) ? evenAPUPinsHighCurrent_Pass2 : evenAPUPinsLowCurrent_Pass2, numEvenAPUPinsPass2*NUM_SITES, pinPointer, numEvenAPUPinsPass2 );
		}

		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, forcingHighV ? CAHighCurrent : CALowCurrent, NUM_SITES );
	}

	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, (vForcePointer == 0) ? CS3PHighCurrent : CS3PLowCurrent, NUM_SITES );
	}
}

void contact_FT_ForceV_06( int &DSIndex )
{

	const double	vForce[] = { 0.1, -0.1 };

	const unsigned int	numOddAPUPinsPass1	= 9,
						numEvenAPUPinsPass1	= 11,
						numOddDPINsPass1	= 6,
						numEvenDPINsPass1	= 5,
						numOddSPUPinsPass1	= 3,
						numOddAPUPinsPass2	= 6,
						numEvenAPUPinsPass2	= 5;

	unsigned int	evenOddPointer,
					vForcePointer,
					pinPointer;

	RESULTS_STR		evenAPUPinsHighCurrent_Pass1[44],
					evenDPINsHighCurrent_Pass1[20],
					CBHighCurrent[NUM_SITES],
					VBBHighCurrent[NUM_SITES],
					evenAPUPinsLowCurrent_Pass1[44],
					evenDPINsLowCurrent_Pass1[20],
					CBLowCurrent[NUM_SITES],
					VBBLowCurrent[NUM_SITES],
					oddAPUPinsHighCurrent_Pass1[36],
					oddDPINsHighCurrent_Pass1[24],
					oddSPUPinsHighCurrent_Pass1[12],
					oddAPUPinsLowCurrent_Pass1[36],
					oddDPINsLowCurrent_Pass1[24],
					oddSPUPinsLowCurrent_Pass1[12],
					evenAPUPinsHighCurrent_Pass2[20],
					evenAPUPinsLowCurrent_Pass2[20],
					oddAPUPinsHighCurrent_Pass2[24],
					oddAPUPinsLowCurrent_Pass2[24],
					SBHighCurrent[NUM_SITES],
					SBLowCurrent[NUM_SITES]
					;

	bool			forcingHighV;



	// This is the last test so bring all pins down from the default state.
	apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( OOR_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( VREG_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	lwait( 5 MSEC );	// Discharge capacitors.

	apu12set( VIO_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( OOR_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( VREG_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( VBB_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	dpindisconnect( MS_ALL, NULL );

	cbitopen(	C0_VBBCAPTODISCHARGE_OR_VBB_GP,		C1_VREGCPCAPTODISCHARGE_OR_VREGCP_GP,
				C2_VCPCPCAPTODISCHARGE_OR_VCPCP_GP,	C6_DPINTOGXYDIV_OR_DIRECT_GP,
				C16_SDOTODPIN_OR_BUFFER_GP,			C18_DPINDISC_OR_HX_LX_GP,
				C19_APUTOSA_OR_ENABLE_GP,			C20_APUTOGLB_OR_LB_GP,
				C38_CSXP_CSXM_DISC_OR_COMMON_GP,	C49_VBRGTOVBB_OR_DISC_GP,
				C57_GNDDISC_OR_SX_GP,				C59_GNDDISC_OR_LSSX_GP,
				C60_GNDDISC_OR_CSXM_GP
			);

	gpropenm( GPM_UP2_APU_GP );


	// Pass 1

	cbitclose( 	C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP,	C40_APUTOCSXM_OR_CP3_SB_CP5_GP,	C41_APUTOCSXO_OR_CP2_CP6_SC_GP,
				C13_APUDISC_OR_DIAG_GP,					C18_DPINDISC_OR_HX_LX_GP,		C15_SDOBUFFINTOSDO_OR_DPIN_GP,
				C27_SPUDISC_OR_CX_SX_GP,				C24_APUDISC_OR_SX_GP,			C3_EPADTOGND_OR_APU_GP
				);

	maton( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, FALSE );

	hcmuxon( MPUH_2_HCM_GP, HCM_VBB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	
	lwait( T_MIXED_CLOSE );


	for( evenOddPointer = 0; evenOddPointer < 2; evenOddPointer++ )
	{
		if( evenOddPointer == 0 )	// Force 0V on odd pins
		{
			apu12set( FV1_ODD_APU_06_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
			dpinviset( "FV1_ODD_DPIN_06", DPIN_FV, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
			sp100set( FV1_ODD_SPU_06_GP, SP_FV, 0.0, SP_10V, SP_20MA );
		}
		else						// Force 0V on even pins
		{
			apu12set( FV1_EVEN_APU_06_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
			dpinviset( "FV1_EVEN_DPIN_06", DPIN_FV, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
			sp100set( SPU_C_SPU_GP, SP_FV, 0.0, SP_10V, SP_20MA );
			mpuset( VBB_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_40MA, 0.0, 0.04, -0.04 );
		}

		for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
		{
			// Force test voltage
			if( evenOddPointer == 0 )	// Force even pins
			{
				apu12set( FV1_EVEN_APU_06_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				dpinviset( "FV1_EVEN_DPIN_06", DPIN_FV, vForce[vForcePointer], DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
				sp100set( SPU_C_SPU_GP, SP_FV, vForce[vForcePointer], SP_10V, SP_20MA );
				mpuset( VBB_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_40MA, vForce[vForcePointer], 0.04, -0.04 );

				lwait( 100 MSEC );

				/*	CP4	CP2	CP6	DIAG	VIO	GLC	SC	LSSB	GHB	GLA	SA	*/
				apu12mi( FV1_EVEN_APU_06_GP, APU12_MI_10X, 21, 11 );
				groupgetresults( (forcingHighV = (vForcePointer == 0)) ? evenAPUPinsHighCurrent_Pass1 : evenAPUPinsLowCurrent_Pass1, numEvenAPUPinsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? evenAPUPinsHighCurrent_Pass1 : evenAPUPinsLowCurrent_Pass1, numEvenAPUPinsPass1*NUM_SITES );

				/*	HA	HB	HC	SDO	SCK	*/
				dpinmi( "FV1_EVEN_DPIN_06", 21, 11, MS_ALL );
				groupgetresults( forcingHighV ? evenDPINsHighCurrent_Pass1 : evenDPINsLowCurrent_Pass1, numEvenDPINsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? evenDPINsHighCurrent_Pass1 : evenDPINsLowCurrent_Pass1, numEvenDPINsPass1*NUM_SITES );

				/*	CB	*/
				sp100mi( SPU_C_SPU_GP, SP_MV_1X, SP_MI_100X, 21, 11 );
				groupgetresults( forcingHighV ? CBHighCurrent : CBLowCurrent, NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? CBHighCurrent : CBLowCurrent, NUM_SITES );

				/* VBB	*/
				mpumi( VBB_MPU_GP, 21, 11 );
				groupgetresults( forcingHighV ? VBBHighCurrent : VBBLowCurrent, NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? VBBHighCurrent : VBBLowCurrent, NUM_SITES );

			}
			else						// Force odd pins
			{
				apu12set( FV1_ODD_APU_06_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				dpinviset( "FV1_ODD_DPIN_06", DPIN_FV, vForce[vForcePointer], DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
				sp100set( FV1_ODD_SPU_06_GP, SP_FV, vForce[vForcePointer], SP_10V, SP_20MA );

				lwait( 5 MSEC );

				/*	GHA	VREG	CP3	CP1	CP5	OOR	GLB	LSSA	PAD	*/
				apu12mi( FV1_ODD_APU_06_GP, APU12_MI_10X, 21, 11 );
				groupgetresults( (forcingHighV = (vForcePointer == 0)) ? oddAPUPinsHighCurrent_Pass1 : oddAPUPinsLowCurrent_Pass1, numOddAPUPinsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? oddAPUPinsHighCurrent_Pass1 : oddAPUPinsLowCurrent_Pass1, numOddAPUPinsPass1*NUM_SITES );

				/*	ENABLE	LA	LB	LC	SDI	STRn	*/
				dpinmi( "FV1_ODD_DPIN_06", 21, 11, MS_ALL );
				groupgetresults( forcingHighV ? oddDPINsHighCurrent_Pass1 : oddDPINsLowCurrent_Pass1, numOddDPINsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? oddDPINsHighCurrent_Pass1 : oddDPINsLowCurrent_Pass1, numOddDPINsPass1*NUM_SITES );

				/*	VCP	CC	CA	*/
				sp100mi( FV1_ODD_SPU_06_GP, SP_MV_1X, SP_MI_100X, 21, 11 );
				groupgetresults( forcingHighV ? oddSPUPinsHighCurrent_Pass1: oddSPUPinsLowCurrent_Pass1, numOddSPUPinsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? oddSPUPinsHighCurrent_Pass1: oddSPUPinsLowCurrent_Pass1, numOddSPUPinsPass1*NUM_SITES );
			}
		}
	}

	// Power down and disconnect everything.

	apu12set( FV1_ODD_APU_06_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	dpinviset( "FV1_ODD_DPIN_06", DPIN_FV, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	sp100set( FV1_ODD_SPU_06_GP, SP_FV, 0.0, SP_10V, SP_20MA );

	lwait( 1 MSEC );

	apu12set( FV1_ODD_APU_06_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	dpinviset( "FV1_ODD_DPIN_06", DPIN_OFF, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	sp100set( FV1_ODD_SPU_06_GP, SP_OFF, 0.0, SP_10V, SP_20MA );	
	apu12set( FV1_EVEN_APU_06_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	dpinviset( "FV1_EVEN_DPIN_06", DPIN_OFF, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	sp100set( SPU_C_SPU_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
	mpuset( VBB_MPU_GP, MPU_OFF, MPU_10V_40MA, 0.0, 0.04, -0.04 );

	hcmuxoff( MPUH_2_HCM_GP, HCM_VBB_RELAY, HCMUX_RESET_ON);

	matoff( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP , FALSE );

	gpropenm( GPM_UP4_APU_GP, GPM_UP3_APU_GP );

	cbitopen( 	C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP,	C40_APUTOCSXM_OR_CP3_SB_CP5_GP,
				C41_APUTOCSXO_OR_CP2_CP6_SC_GP,			C13_APUDISC_OR_DIAG_GP,
				C18_DPINDISC_OR_HX_LX_GP,				C15_SDOBUFFINTOSDO_OR_DPIN_GP,
				C24_APUDISC_OR_SX_GP,					C3_EPADTOGND_OR_APU_GP
				);

	// Pass 2

	// Connect resources
	cbitclose( C28_SPUTOCX_OR_SX_GP );

	hcmuxon( MPUH_2_HCM_GP, HCM_CB_OR_SB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	
	lwait( T_MIXED_CLOSE );

	// Set static voltages.
	apu12set( FV2_STATIC_APU_06_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

	for( evenOddPointer = 0; evenOddPointer < 2; evenOddPointer++ )
	{
		if( evenOddPointer == 0 )	// Force 0V on odd pins
		{
			apu12set( FV2_ODD_APU_06_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
			sp100set( SPU_C_SPU_GP, SP_FV, 0.0, SP_10V, SP_20MA );
		}
		else						// Force 0V on even pins
			apu12set( FV2_EVEN_APU_06_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

		for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
		{
			// Force test voltage.
			if( evenOddPointer == 0 )	// Force even pins
			{
				apu12set( FV2_EVEN_APU_06_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

				lwait( 5 MSEC );

				/* CS1P	CS1O	CS2M	CS3P	CS30	*/
				apu12mi( FV2_EVEN_APU_06_GP, APU12_MI_10X, 21, 11 );
				groupgetresults( (vForcePointer == 0) ? evenAPUPinsHighCurrent_Pass2 : evenAPUPinsLowCurrent_Pass2, numEvenAPUPinsPass2*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? evenAPUPinsHighCurrent_Pass2 : evenAPUPinsLowCurrent_Pass2, numEvenAPUPinsPass2*NUM_SITES );
			}
			else						// Force odd pins
			{
				apu12set( FV2_ODD_APU_06_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				sp100set( SPU_C_SPU_GP, SP_FV, vForce[vForcePointer], SP_10V, SP_20MA );

				lwait( 5 MSEC );

				/*	CS1M	CS2P	CS2O	CS3M	LSSC	GHC	*/
				apu12mi( FV2_ODD_APU_06_GP, APU12_MI_10X, 21, 11 );
				groupgetresults( (forcingHighV = (vForcePointer == 0)) ? oddAPUPinsHighCurrent_Pass2 : oddAPUPinsLowCurrent_Pass2, numOddAPUPinsPass2*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? oddAPUPinsHighCurrent_Pass2 : oddAPUPinsLowCurrent_Pass2, numOddAPUPinsPass2*NUM_SITES );

				/*	SB	*/
				sp100mi( SPU_C_SPU_GP, SP_MV_1X, SP_MI_100X, 21, 11 );
				groupgetresults( forcingHighV ? SBHighCurrent: SBLowCurrent, NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? SBHighCurrent: SBLowCurrent, NUM_SITES );
			}
		}
	}
	
	// Power down and disconnect

	apu12set( FV2_ODD_APU_06_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( SPU_C_SPU_GP, SP_FV, 0.0, SP_10V, SP_20MA );	

	lwait( 1 MSEC );

	apu12set( FV2_ODD_APU_06_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( SPU_C_SPU_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
	apu12set( FV2_STATIC_APU_06_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( FV2_EVEN_APU_06_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

	hcmuxoff( MPUH_2_HCM_GP, HCM_CB_OR_SB_RELAY, HCMUX_WAIT_OFF);

	gpropenm( GPM_UP1_APU_GP );

	cbitopen( C27_SPUDISC_OR_CX_SX_GP, C28_SPUTOCX_OR_SX_GP );

	// Datalog everything

	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		/*	GHA	VREG	CP3	CP1	CP5	OOR	GLB	LSSA	PAD	*/
		for ( pinPointer = 0; pinPointer < numOddAPUPinsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, (forcingHighV = (vForcePointer == 0)) ? oddAPUPinsHighCurrent_Pass1 : oddAPUPinsLowCurrent_Pass1, numOddAPUPinsPass1*NUM_SITES, pinPointer, numOddAPUPinsPass1 );
		}
		
		/*	ENABLE	LA	LB	LC	SDI	STRn	*/
		for ( pinPointer = 0; pinPointer < numOddDPINsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, forcingHighV ? oddDPINsHighCurrent_Pass1 : oddDPINsLowCurrent_Pass1, numOddDPINsPass1*NUM_SITES, pinPointer*NUM_SITES, 1 );
		}

		/*	VCP	CC	CA	*/
		for ( pinPointer = 0; pinPointer < numOddSPUPinsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, forcingHighV ? oddSPUPinsHighCurrent_Pass1 :oddSPUPinsLowCurrent_Pass1, numOddSPUPinsPass1*NUM_SITES, pinPointer, numOddSPUPinsPass1 );
		}
	}

	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		/*	CP4	CP2	CP6	DIAG	VIO	GLC	SC	LSSB	GHB	GLA	SA	*/
		for ( pinPointer = 0; pinPointer < numEvenAPUPinsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, (forcingHighV = (vForcePointer == 0)) ? evenAPUPinsHighCurrent_Pass1 : evenAPUPinsLowCurrent_Pass1, numEvenAPUPinsPass1*NUM_SITES, pinPointer, numEvenAPUPinsPass1 );
		}

		/*	HA	HB	HC	SDO	SCK	*/
		for ( pinPointer = 0; pinPointer < numEvenDPINsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, forcingHighV ? evenDPINsHighCurrent_Pass1 : evenDPINsLowCurrent_Pass1, numEvenDPINsPass1*NUM_SITES, pinPointer*NUM_SITES, 1 );
		}

		msLogResultAll( DSIndex++, forcingHighV ? CBHighCurrent : CBLowCurrent, NUM_SITES );

		msLogResultAll( DSIndex++, forcingHighV ? VBBHighCurrent : VBBLowCurrent, NUM_SITES );
	}

	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		/*	CS1M	CS2P	CS2O	CS3M	LSSC	GHC	*/
		for ( pinPointer = 0; pinPointer < numOddAPUPinsPass2; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, (forcingHighV = (vForcePointer == 0)) ? oddAPUPinsHighCurrent_Pass2 : oddAPUPinsLowCurrent_Pass2, numOddAPUPinsPass2*NUM_SITES, pinPointer, numOddAPUPinsPass2 );
		}

		msLogResultAll( DSIndex++, forcingHighV ? SBHighCurrent: SBLowCurrent, NUM_SITES );

	}

	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		/* CS1P	CS1O	CS2M	CS3P	CS30	*/
		for ( pinPointer = 0; pinPointer < numEvenAPUPinsPass2; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, (vForcePointer == 0) ? evenAPUPinsHighCurrent_Pass2 : evenAPUPinsLowCurrent_Pass2, numEvenAPUPinsPass2*NUM_SITES, pinPointer, numEvenAPUPinsPass2 );
		}
	}	
}

void contact_FT_ForceV_07( int &DSIndex )
{

	const double	vForce[] = { 0.1, -0.1 };

	const int		numOddAPUPinsPass1	= 12,
					numEvenAPUPinsPass1	= 10,
					numOddDPINsPass1	= 6,
					numEvenDPINsPass1	= 5,
					numOddSPUPinsPass1	= 2,
					numEvenSPUPinsPass1	= 2,
					numOddAPUPinsPass2	= 2,
					numEvenAPUPinsPass2	= 2;

	unsigned int	evenOddPointer,
					vForcePointer,
					pinPointer;

	RESULTS_STR		evenAPUPinsHighCurrent_Pass1[40],
					evenAPUPinsLowCurrent_Pass1[40],
					evenDPINsHighCurrent_Pass1[20],
					evenDPINsLowCurrent_Pass1[20],
					evenSPUPinsHighCurrent_Pass1[8],
					evenSPUPinsLowCurrent_Pass1[8],
					oddAPUPinsHighCurrent_Pass1[48],
					oddAPUPinsLowCurrent_Pass1[48],
					oddDPINsHighCurrent_Pass1[24],
					oddDPINsLowCurrent_Pass1[24],
					oddSPUPinsHighCurrent_Pass1[8],
					oddSPUPinsLowCurrent_Pass1[8],
					VBBHighCurrent[NUM_SITES],
					VBBLowCurrent[NUM_SITES],
					evenAPUPinsHighCurrent_Pass2[8],
					evenAPUPinsLowCurrent_Pass2[8],
					CBHighCurrent[NUM_SITES],
					CBLowCurrent[NUM_SITES],
					oddAPUPinsHighCurrent_Pass2[8],
					oddAPUPinsLowCurrent_Pass2[8],
					SBHighCurrent[NUM_SITES],
					SBLowCurrent[NUM_SITES];

	bool			forcingHighV;


	// This is the last test so bring all pins down from the default state.
	apu12set( VREG_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( RESETN_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	lwait( 5 MSEC );	// Discharge capacitors.

	apu12set( VIO_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( OOR_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( VREG_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( VBB_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	dpindisconnect( MS_ALL, NULL );

	cbitopen(	C0_VBBCAPTODISCHARGE_OR_VBB_GP,		C1_VREGCPCAPTODISCHARGE_OR_VREGCP_GP,
				C2_VCPCPCAPTODISCHARGE_OR_VCPCP_GP,	C6_DPINTOGXYDIV_OR_DIRECT_GP,
				C16_SDOTODPIN_OR_BUFFER_GP,			C18_DPINDISC_OR_HX_LX_GP,
				C19_APUTOSA_OR_ENABLE_GP,			C20_APUTOGLB_OR_LB_GP,
				C38_CSXP_CSXM_DISC_OR_COMMON_GP,	C49_VBRGTOVBB_OR_DISC_GP,
				C57_GNDDISC_OR_SX_GP,				C59_GNDDISC_OR_LSSX_GP,
				C60_GNDDISC_OR_CSXM_GP,				C63_GPMDISABLE_ENABLE_GP );	

	cbitopen(	C21_GHXTOAPU_HCM_OR_DPIN_GP,		C22_GLXTOAPU_HCM_OR_DPIN_GP, C45_CSBUFFERTOCS2_OR_CS1_CS3_GP );

	gprclear();

	// Pass 1

	cbitclose( 	C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP,	C40_APUTOCSXM_OR_CP3_SB_CP5_GP,	C41_APUTOCSXO_OR_CP2_CP6_SC_GP,
				C13_APUDISC_OR_DIAG_GP,					C18_DPINDISC_OR_HX_LX_GP,		C27_SPUDISC_OR_CX_SX_GP,
				C24_APUDISC_OR_SX_GP,					C3_EPADTOGND_OR_APU_GP,			C49_VBRGTOVBB_OR_DISC_GP
				);

	gprclosem(	GPM_UP4_SPUD_GP, GPM_UP1_APU_GP, GPM_UP3_APU_GP );

	maton( SPUC_H_MATIN_GP, VCP_MTX_MAT_GP, FALSE );
	maton( SPUA_H_MATIN_GP, VBRG_MTX_MAT_GP, FALSE );

	hcmuxon( MPUH_2_HCM_GP, HCM_VBB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	
	lwait( T_MIXED_CLOSE );

	for( evenOddPointer = 0; evenOddPointer < 2; evenOddPointer++ )
	{
		if( evenOddPointer == 0 )	// Force 0V on odd pins
		{
			apu12set( FV1_ODD_APU_07_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
			dpinviset( "FV1_ODD_DPIN_07", DPIN_FV, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
			sp100set( FV1_ODD_SPU_07_GP, SP_FV, 0.0, SP_10V, SP_20MA );
			mpuset( VBB_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_40MA, 0.0, 0.04, -0.04 );
		}
		else						// Force 0V on even pins
		{
			apu12set( FV1_EVEN_APU_07_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
			dpinviset( "FV1_EVEN_DPIN_07", DPIN_FV, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
			sp100set( FV1_EVEN_SPU_07_GP, SP_FV, 0.0, SP_10V, SP_20MA );
		}

		for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
		{
			// Force test voltage
			if( evenOddPointer == 0 )	// Force even pins
			{
				apu12set( FV1_EVEN_APU_07_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				dpinviset( "FV1_EVEN_DPIN_07", DPIN_FV, vForce[vForcePointer], DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
				sp100set( FV1_EVEN_SPU_07_GP, SP_FV, vForce[vForcePointer], SP_10V, SP_20MA );

				lwait( (forcingHighV = (vForcePointer == 0)) ? 100 MSEC : 5 MSEC );

				/*	CP4	CP2	CP5	RESETn	GLC	SC	LSSB	GHB	GLA	SA	*/
				apu12mi( FV1_EVEN_APU_07_GP, APU12_MI_10X, 21, 11 );
				groupgetresults( forcingHighV ? evenAPUPinsHighCurrent_Pass1 : evenAPUPinsLowCurrent_Pass1, numEvenAPUPinsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? evenAPUPinsHighCurrent_Pass1 : evenAPUPinsLowCurrent_Pass1, numEvenAPUPinsPass1*NUM_SITES );

				/*	HA	HB	HC	SDO	SCK	*/
				dpinmi( "FV1_EVEN_DPIN_07", 21, 11, MS_ALL );
				groupgetresults( forcingHighV ? evenDPINsHighCurrent_Pass1 : evenDPINsLowCurrent_Pass1, numEvenDPINsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? evenDPINsHighCurrent_Pass1 : evenDPINsLowCurrent_Pass1, numEvenDPINsPass1*NUM_SITES );

				/*	VBRG	VCP	*/
				sp100mi( FV1_EVEN_SPU_07_GP, SP_MV_1X, SP_MI_100X, 21, 11 );
				groupgetresults( forcingHighV ? evenSPUPinsHighCurrent_Pass1 : evenSPUPinsLowCurrent_Pass1, numEvenSPUPinsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? evenSPUPinsHighCurrent_Pass1 : evenSPUPinsLowCurrent_Pass1, numEvenSPUPinsPass1*NUM_SITES );
			}
			else						// Force odd pins
			{
				apu12set( FV1_ODD_APU_07_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				dpinviset( "FV1_ODD_DPIN_07", DPIN_FV, vForce[vForcePointer], DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
				sp100set( FV1_ODD_SPU_07_GP, SP_FV, vForce[vForcePointer], SP_10V, SP_20MA );
				mpuset( VBB_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_40MA, vForce[vForcePointer], 0.04, -0.04 );

				lwait( 5 MSEC );

				/*	GHA	VREG	CP3	CP1	CP6	DIAG	POK	LSSC	GHC	GLB	LSSA	PAD	*/
				apu12mi( FV1_ODD_APU_07_GP, APU12_MI_10X, 21, 11 );
				groupgetresults( (forcingHighV = (vForcePointer == 0)) ? oddAPUPinsHighCurrent_Pass1 : oddAPUPinsLowCurrent_Pass1, numOddAPUPinsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? oddAPUPinsHighCurrent_Pass1 : oddAPUPinsLowCurrent_Pass1, numOddAPUPinsPass1*NUM_SITES );

				/*	LA	LB	LC	SDI	STRn	ENABLE	*/
				dpinmi( "FV1_ODD_DPIN_07", 21, 11, MS_ALL );
				groupgetresults( forcingHighV ? oddDPINsHighCurrent_Pass1 : oddDPINsLowCurrent_Pass1, numOddDPINsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? oddDPINsHighCurrent_Pass1 : oddDPINsLowCurrent_Pass1, numOddDPINsPass1*NUM_SITES );

				/*	CC	CA	*/
				sp100mi( FV1_ODD_SPU_07_GP, SP_MV_1X, SP_MI_100X, 21, 11 );
				groupgetresults( forcingHighV ? oddSPUPinsHighCurrent_Pass1: oddSPUPinsLowCurrent_Pass1, numOddSPUPinsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? oddSPUPinsHighCurrent_Pass1: oddSPUPinsLowCurrent_Pass1, numOddSPUPinsPass1*NUM_SITES );

				/* VBB	*/
				mpumi( VBB_MPU_GP, 21, 11 );
				groupgetresults( forcingHighV ? VBBHighCurrent : VBBLowCurrent, NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? VBBHighCurrent : VBBLowCurrent, NUM_SITES );
			}
		}
	}

	// Power down and disconnect everything.

	apu12set( FV1_ODD_APU_07_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	dpinviset( "FV1_ODD_DPIN_07", DPIN_FV, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	sp100set( FV1_ODD_SPU_07_GP, SP_FV, 0.0, SP_10V, SP_20MA );
	mpuset( VBB_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_40MA, 0.0, 0.04, -0.04 );

	lwait( 1 MSEC );

	apu12set( FV1_ODD_APU_07_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	dpinviset( "FV1_ODD_DPIN_07", DPIN_OFF, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	sp100set( FV1_ODD_SPU_07_GP, SP_OFF, 0.0, SP_10V, SP_20MA );	
	apu12set( FV1_EVEN_APU_07_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	dpinviset( "FV1_EVEN_DPIN_07", DPIN_OFF, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	sp100set( FV1_EVEN_SPU_07_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
	mpuset( VBB_MPU_GP, MPU_OFF, MPU_10V_40MA, 0.0, 0.04, -0.04 );

	hcmuxoff( MPUH_2_HCM_GP, HCM_VBB_RELAY, HCMUX_RESET_ON);

	matoff( SPUC_H_MATIN_GP, VCP_MTX_MAT_GP , FALSE );
	matoff( SPUA_H_MATIN_GP, VBRG_MTX_MAT_GP , FALSE );

	gpropenm( GPM_UP4_SPUD_GP, GPM_UP1_APU_GP );

	cbitopen( 	C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP,	C40_APUTOCSXM_OR_CP3_SB_CP5_GP,
				C41_APUTOCSXO_OR_CP2_CP6_SC_GP,			C13_APUDISC_OR_DIAG_GP,
				C24_APUDISC_OR_SX_GP,					C3_EPADTOGND_OR_APU_GP,
				C49_VBRGTOVBB_OR_DISC_GP
				);

	// Pass 2

	// Connect resources
	cbitclose( C23_HCMTOCX_OR_SX_GP );
	//hcmuxon( MPUH_2_HCM_GP, HCM_CB_OR_SB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	hcmuxon( MPUX_1_HCM_GP, HCM_CB_OR_SB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	

	lwait( T_MIXED_CLOSE );

	// Set static voltages.
	apu12set( FV2_STATIC_APU_07_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	dpinviset( "FV2_STATIC_DPIN_07", DPIN_FV, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	for( evenOddPointer = 0; evenOddPointer < 2; evenOddPointer++ )
	{
		if( evenOddPointer == 0 )	// Force 0V on odd pins
		{
			apu12set( FV2_ODD_APU_07_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
			mpuset( MPU_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_40MA, 0.0, 0.04, -0.04 );
		}
		else						// Force 0V on even pins
		{
			apu12set( FV2_EVEN_APU_07_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
			sp100set( CB_SPU_GP, SP_FV, 0.0, SP_10V, SP_20MA );
		}

		for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
		{
			// Force test voltage.
			if( evenOddPointer == 0 )	// Force even pins
			{
				apu12set( FV2_EVEN_APU_07_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				sp100set( CB_SPU_GP, SP_FV, vForce[vForcePointer], SP_10V, SP_20MA );

				lwait( 5 MSEC );

				/* SBL	NC1	*/
				apu12mi( FV2_EVEN_APU_07_GP, APU12_MI_10X, 21, 11 );
				groupgetresults( (vForcePointer == 0) ? evenAPUPinsHighCurrent_Pass2 : evenAPUPinsLowCurrent_Pass2, numEvenAPUPinsPass2*NUM_SITES );

				/*	CB	*/
				sp100mi( CB_SPU_GP, SP_MV_1X, SP_MI_100X, 21, 11 );
				groupgetresults( forcingHighV ? CBHighCurrent: CBLowCurrent, NUM_SITES );
			}
			else						// Force odd pins
			{
				apu12set( FV2_ODD_APU_07_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
				mpuset( MPU_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_40MA, vForce[vForcePointer], 0.04, -0.04 );

				lwait( 5 MSEC );

				/*	SAL	SCL	*/
				apu12mi( FV2_ODD_APU_07_GP, APU12_MI_10X, 21, 11 );
				groupgetresults( (forcingHighV = (vForcePointer == 0)) ? oddAPUPinsHighCurrent_Pass2 : oddAPUPinsLowCurrent_Pass2, numOddAPUPinsPass2*NUM_SITES );

				/*	SB	*/
				mpumi( MPU_MPU_GP, 21, 11 );
				groupgetresults( forcingHighV ? SBHighCurrent: SBLowCurrent, NUM_SITES );
			}
		}
	}

	// Power down and disconnect

	apu12set( FV2_ODD_APU_07_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	mpuset( MPU_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_40MA, 0.0, 0.04, -0.04 );	

	lwait( 1 MSEC );

	apu12set( FV2_ODD_APU_07_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	mpuset( MPU_MPU_GP, MPU_OFF, MPU_10V_40MA, 0.0, 0.04, -0.04 );
	sp100set( CB_SPU_GP, SP_OFF, 0.0, SP_10V, SP_20MA );
	apu12set( FV2_STATIC_APU_07_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( FV2_EVEN_APU_07_GP, APU12_OFF, vForce[vForcePointer], APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	dpinviset( "FV2_STATIC_DPIN_07", DPIN_OFF, 0.0, DPIN_8V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	hcmuxoff( MPUH_2_HCM_GP, HCM_CB_OR_SB_RELAY, HCMUX_WAIT_OFF);

	gpropenm( GPM_UP3_APU_GP );

	cbitopen( C27_SPUDISC_OR_CX_SX_GP, C23_HCMTOCX_OR_SX_GP, C18_DPINDISC_OR_HX_LX_GP );

	// Datalog everything

	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		/*	GHA	VREG	CP3	CP1	CP6	DIAG	POK	LSSC	GHC	GLB	LSSA	PAD	*/
		for ( pinPointer = 0; pinPointer < numOddAPUPinsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, (forcingHighV = (vForcePointer == 0)) ? oddAPUPinsHighCurrent_Pass1 : oddAPUPinsLowCurrent_Pass1, numOddAPUPinsPass1*NUM_SITES, pinPointer, numOddAPUPinsPass1 );
		}
		
		/*	LA	LB	LC	SDI	STRn	ENABLE	*/
		for ( pinPointer = 0; pinPointer < numOddDPINsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, forcingHighV ? oddDPINsHighCurrent_Pass1 : oddDPINsLowCurrent_Pass1, numOddDPINsPass1*NUM_SITES, pinPointer*NUM_SITES, 1 );
		}

		/*	CC	CA	*/
		for ( pinPointer = 0; pinPointer < numOddSPUPinsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, forcingHighV ? oddSPUPinsHighCurrent_Pass1 :oddSPUPinsLowCurrent_Pass1, numOddSPUPinsPass1*NUM_SITES, pinPointer, numOddSPUPinsPass1 );
		}

		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, forcingHighV ? VBBHighCurrent : VBBLowCurrent, NUM_SITES );
	}

	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		/*	CP4	CP2	CP5	RESETn	GLC	SC	LSSB	GHB	GLA	SA	*/
		for ( pinPointer = 0; pinPointer < numEvenAPUPinsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, (forcingHighV = (vForcePointer == 0)) ? evenAPUPinsHighCurrent_Pass1 : evenAPUPinsLowCurrent_Pass1, numEvenAPUPinsPass1*NUM_SITES, pinPointer, numEvenAPUPinsPass1 );
		}

		/*	HA	HB	HC	SDO	SCK	*/
		for ( pinPointer = 0; pinPointer < numEvenDPINsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, forcingHighV ? evenDPINsHighCurrent_Pass1 : evenDPINsLowCurrent_Pass1, numEvenDPINsPass1*NUM_SITES, pinPointer*NUM_SITES, 1 );
		}

		/*	VBRG	VCP	*/
		for ( pinPointer = 0; pinPointer < numEvenSPUPinsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, forcingHighV ? evenSPUPinsHighCurrent_Pass1 :evenSPUPinsLowCurrent_Pass1, numEvenSPUPinsPass1*NUM_SITES, pinPointer, numEvenSPUPinsPass1 );
		}
	}

	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		/*	SAL	SCL	*/
		for ( pinPointer = 0; pinPointer < numOddAPUPinsPass2; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, (forcingHighV = (vForcePointer == 0)) ? oddAPUPinsHighCurrent_Pass2 : oddAPUPinsLowCurrent_Pass2, numOddAPUPinsPass2*NUM_SITES, pinPointer, numOddAPUPinsPass2 );
		}

		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, forcingHighV ? SBHighCurrent: SBLowCurrent, NUM_SITES );
	}

	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		/* SBL	NC1	*/
		for ( pinPointer = 0; pinPointer < numEvenAPUPinsPass2; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, (vForcePointer == 0) ? evenAPUPinsHighCurrent_Pass2 : evenAPUPinsLowCurrent_Pass2, numEvenAPUPinsPass2*NUM_SITES, pinPointer, numEvenAPUPinsPass2 );
		}

		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, forcingHighV ? CBHighCurrent : CBLowCurrent, NUM_SITES );
	}	
}
// Test Function: ContinuityLeakage
ETS_PRGFLOW_FUNC ContinuityLeakage( int DSIndex, LPCTSTR TestLabel )
{
    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
     
	const int	dsIndexAdder06Pr	= 106,			// Gate leaakage datalogs start 106 rows after end of 06 Probe datalogs
				dsIndexAdder07Pr	= 1,			// Gate leaakage datalogs start 1 row after end of 07 Probe datalogs
				dsIndexAdder06FT	= 300, //304,	// Gate leaakage datalogs start 300 rows after end of 06 Final Test datalogs
				dsIndexAdder07FT	= 215;			// Gate leaakage datalogs start 215 rows after end of 07 Final Test datalogs

	int dsIndexAdder;

     
 	alarmset( ALARM_OVERRANGE, OFF );
	alarmset( ALARM_CLAMP, OFF );

	if( location == PROBETEST && !isPostOM)
	{
		if( product == A491061 )
		{
			DSIndex += 180;	 //186;
			dsIndexAdder = dsIndexAdder06Pr;
			SetTestNumber( TestNmbr[DSIndex] );
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			contact_PR_ForceV_06( DSIndex );
		}
		else
		{
			DSIndex += 289;	//295;
			dsIndexAdder = dsIndexAdder07Pr;
			SetTestNumber( TestNmbr[DSIndex] );
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			contact_PR_ForceV_06( DSIndex );
		}
	}
	else
	{
		if( product == A491061 )
		{
			dsIndexAdder = dsIndexAdder06FT;
			SetTestNumber( TestNmbr[DSIndex] );
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			contact_FT_ForceV_06_wOM( DSIndex );
		}
		else
		{
			DSIndex += 95;	//97
			dsIndexAdder = dsIndexAdder07FT;
			SetTestNumber( TestNmbr[DSIndex] );
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			contact_FT_ForceV_07_wOM( DSIndex );
		}
	}

	DSIndex += dsIndexAdder;
	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );
	testGateLeakage( DSIndex );

	if( isPostOM && location == PACKAGETEST )
		OM_delta_datalog( DSIndex );
	else if ( !isPostOM )
		isPostOM = true;

	alarmset( ALARM_ALL, ON );


     
    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC
void contact_FT_ForceV_06_wOM( int &DSIndex )
{

	const double	vForce[] = { 0.1, -0.1 };

	const unsigned int	numOddAPUPinsPass1	= 4, //9,
						numEvenAPUPinsPass1	= 8, //11,
						numOddDPINsPass1	= 6,
						numEvenDPINsPass1	= 5,
						numOddSPUPinsPass1	= 2, //3,
						numOddAPUPinsPass2	= 6,
						numEvenAPUPinsPass2	= 5;

	unsigned int	evenOddPointer,
					vForcePointer,
					pinPointer,
					CPPointer,
					CP_array[] = { CP1_APU_GP, CP2_APU_GP, CP3_APU_GP, CP4_APU_GP },
					OM_index = 0,
					site;

	RESULTS_STR		evenAPUPinsHighCurrent_Pass1[NUM_SITES * numEvenAPUPinsPass1 ],
					evenDPINsHighCurrent_Pass1[NUM_SITES * numEvenDPINsPass1],
					CBHighCurrent[NUM_SITES],
					VBBHighCurrent[NUM_SITES],
					evenAPUPinsLowCurrent_Pass1[NUM_SITES * numEvenAPUPinsPass1],
					evenDPINsLowCurrent_Pass1[NUM_SITES * numEvenDPINsPass1],
					CBLowCurrent[NUM_SITES],
					VBBLowCurrent[NUM_SITES],
					oddAPUPinsHighCurrent_Pass1[NUM_SITES * numOddAPUPinsPass1],
					oddDPINsHighCurrent_Pass1[NUM_SITES * numOddDPINsPass1],
					oddSPUPinsHighCurrent_Pass1[NUM_SITES * numOddSPUPinsPass1],
					oddAPUPinsLowCurrent_Pass1[NUM_SITES * numOddAPUPinsPass1],
					oddDPINsLowCurrent_Pass1[NUM_SITES * numOddDPINsPass1],
					oddSPUPinsLowCurrent_Pass1[NUM_SITES * numOddSPUPinsPass1],
					evenAPUPinsHighCurrent_Pass2[NUM_SITES * numEvenAPUPinsPass2],
					evenAPUPinsLowCurrent_Pass2[NUM_SITES * numEvenAPUPinsPass2],
					oddAPUPinsHighCurrent_Pass2[NUM_SITES * numOddAPUPinsPass2],
					oddAPUPinsLowCurrent_Pass2[NUM_SITES * numOddAPUPinsPass2],
					SBHighCurrent[NUM_SITES],
					SBLowCurrent[NUM_SITES],
					VREGHighCurrent[NUM_SITES],
					VCPHighCurrent[NUM_SITES],
					VIOHighCurrent[NUM_SITES],
					VOORHighCurrent[NUM_SITES],
					VREGLowCurrent[NUM_SITES],
					VCPLowCurrent[NUM_SITES],
					VIOLowCurrent[NUM_SITES],
					VOORLowCurrent[NUM_SITES],
					CPHighCurrent[4][NUM_SITES],
					CPLowCurrent[4][NUM_SITES]
					;

	bool			forcingHighV;

	if( isPostOM )
	{
		// This is the last test so bring all pins down from the default state.
		apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( OOR_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( VREG_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	    lwait( 5 MSEC );	// Discharge capacitors.

		//lwait( 25 MSEC );	// Discharge capacitors.

		//hcmuxon( MPUX_3_HCM_GP, HCM_VREG_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );				
		//hcmuxon( MPUH_2_HCM_GP, HCM_VBB_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );				
		//hcmuxon( MPUH_0_HCM_GP, HCM_VCP_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );				

		//lwait( 25 MSEC );	// Discharge capacitors.

		//hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_ON );


		apu12set( VIO_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( OOR_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( VREG_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( VBB_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

		dpindisconnect( MS_ALL, NULL );

		cbitopen(	C0_VBBCAPTODISCHARGE_OR_VBB_GP,		C1_VREGCPCAPTODISCHARGE_OR_VREGCP_GP,
					C2_VCPCPCAPTODISCHARGE_OR_VCPCP_GP,	C6_DPINTOGXYDIV_OR_DIRECT_GP,
					C16_SDOTODPIN_OR_BUFFER_GP,			C18_DPINDISC_OR_HX_LX_GP,
					C19_APUTOSA_OR_ENABLE_GP,			C20_APUTOGLB_OR_LB_GP,
					C38_CSXP_CSXM_DISC_OR_COMMON_GP,	C49_VBRGTOVBB_OR_DISC_GP,
					C57_GNDDISC_OR_SX_GP,				C59_GNDDISC_OR_LSSX_GP,
					C60_GNDDISC_OR_CSXM_GP
				);

		gpropenm( GPM_UP2_APU_GP );
	}

	// PrePass 1
	cbitclose( 	C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP,	C40_APUTOCSXM_OR_CP3_SB_CP5_GP,	C41_APUTOCSXO_OR_CP2_CP6_SC_GP );
	gprclosem(	GPM2_APU10_DISC_UP1_GP,					GPM10_APU22_DISC_UP3_GP,		GPM13_APU23_DISC_UP4_GP );

	maton( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, FALSE );
	maton( SPUC_H_MATIN_GP, VBB_MTX_MAT_GP, FALSE );

	lwait( T_MIXED_CLOSE );

	//VBB
	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		forcingHighV = (vForcePointer == 0);

		sp100set( SPU_C_SPU_GP, SP_FV, vForce[vForcePointer], SP_10V, SP_2MA );
		lwait( 50 MS );
		sp100mi( SPU_C_SPU_GP, SP_MV_1X, SP_MI_100X, 21, 11 );
		groupgetresults( forcingHighV ? VBBHighCurrent : VBBLowCurrent, NUM_SITES );
		msScaleDataAll( 1.0E3, forcingHighV ? VBBHighCurrent : VBBLowCurrent, NUM_SITES );
	}
	sp100set( SPU_C_SPU_GP, SP_FV, 0.0, SP_10V, SP_20MA );
	lwait( 1 MS );

	//VREG
	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		forcingHighV = (vForcePointer == 0);

		apu12set( VREG_APU_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		lwait( 25 MS );
		apu12mi( VREG_APU_GP, APU12_MI_10X, 21, 11 );
		groupgetresults( forcingHighV ? VREGHighCurrent : VREGLowCurrent, NUM_SITES );
		msScaleDataAll( 1.0E3, forcingHighV ? VREGHighCurrent : VREGLowCurrent, NUM_SITES );
	}
	apu12set( VREG_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
	sp100set( SPU_A_SPU_GP, SP_FV, 0.0, SP_10V, SP_2MA );
	lwait( 200 MS );

	//VCP
	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		forcingHighV = (vForcePointer == 0);

		sp100set( SPU_A_SPU_GP, SP_FV, vForce[vForcePointer], SP_10V, SP_2MA );
		lwait( 50 MS );
		sp100mi( SPU_A_SPU_GP, SP_MV_1X, SP_MI_100X, 21, 11 );
		groupgetresults( forcingHighV ? VCPHighCurrent : VCPLowCurrent, NUM_SITES );
		msScaleDataAll( 1.0E3, forcingHighV ? VCPHighCurrent : VCPLowCurrent, NUM_SITES );
	}
	sp100set( SPU_A_SPU_GP, SP_FV, 0.0, SP_10V, SP_2MA );
	lwait( 1 MS );

	sp100set( SPU_C_SPU_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
	apu12set( VREG_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	sp100set( SPU_A_SPU_GP, SP_OFF, 0.0, SP_10V, SP_2MA );

	lwait( 1 MS );

	matoff( SPUC_H_MATIN_GP, VBB_MTX_MAT_GP, FALSE );
	lwait( 1 MS );
	maton( SPUA_H_MATIN_GP, VBB_MTX_MAT_GP, FALSE );	//tie VBB and VCP to same SPU to free up resource for later use
	lwait( 1 MS );

	apu12set( VREG_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	sp100set( SPU_A_SPU_GP, SP_FV, 0.0, SP_10V, SP_2MA );
	lwait( 1 MS );

	//VIO
	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		forcingHighV = (vForcePointer == 0);

		apu12set( VIO_APU_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		lwait( 5 MS );
		apu12mi( VIO_APU_GP, APU12_MI_10X, 21, 11 );
		groupgetresults( forcingHighV ? VIOHighCurrent : VIOLowCurrent, NUM_SITES );
		msScaleDataAll( 1.0E3, forcingHighV ? VIOHighCurrent : VIOLowCurrent, NUM_SITES );
	}
	apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	lwait( 1 MS );

	//VOOR
	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		forcingHighV = (vForcePointer == 0);

		apu12set( OOR_APU_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		lwait( 5 MS );
		apu12mi( OOR_APU_GP, APU12_MI_10X, 21, 11 );
		groupgetresults( forcingHighV ? VOORHighCurrent : VOORLowCurrent, NUM_SITES );
		msScaleDataAll( 1.0E3, forcingHighV ? VOORHighCurrent : VOORLowCurrent, NUM_SITES );
	}
	apu12set( OOR_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	lwait( 1 MS );

	//CP1, CP2, CP3, CP4
	for( CPPointer = 0; CPPointer<4; CPPointer++ )
	{
		apu12set( CP_array[CPPointer], APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	}

	for( CPPointer = 0; CPPointer<4; CPPointer++ )
	{
		for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
		{
			forcingHighV = (vForcePointer == 0);

			apu12set( CP_array[CPPointer], APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
			lwait( 5 MS );
			apu12mi( CP_array[CPPointer], APU12_MI_10X, 21, 11 );
			groupgetresults( forcingHighV ? CPHighCurrent[CPPointer] : CPLowCurrent[CPPointer], NUM_SITES );
			msScaleDataAll( 1.0E3, forcingHighV ? CPHighCurrent[CPPointer] : CPLowCurrent[CPPointer], NUM_SITES );
			apu12set( CP_array[CPPointer], APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
			lwait( 1 MS );
		}
	}
	
	for( CPPointer = 0; CPPointer<4; CPPointer++ )
	{
		apu12set( CP_array[CPPointer], APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	}

	lwait( 1 MS );
	
	for( CPPointer = 0; CPPointer<4; CPPointer++ )
	{
		apu12set( CP_array[CPPointer], APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	}

	// Pass 1

	cbitclose( 	C13_APUDISC_OR_DIAG_GP,					C18_DPINDISC_OR_HX_LX_GP,		C15_SDOBUFFINTOSDO_OR_DPIN_GP,
				C27_SPUDISC_OR_CX_SX_GP,				C24_APUDISC_OR_SX_GP
				);

	maton( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, FALSE );

	hcmuxon( MPUH_2_HCM_GP, HCM_VBB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	
	lwait( T_MIXED_CLOSE );


	for( evenOddPointer = 0; evenOddPointer < 2; evenOddPointer++ )
	{
		if( evenOddPointer == 0 )	// Force 0V on odd pins
		{
			apu12set( FV1_ODD_APU_06_OM_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
			dpinviset( "FV1_ODD_DPIN_06_OM", DPIN_FV, 0.0, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
			sp100set( FV1_ODD_SPU_06_OM_GP, SP_FV, 0.0, SP_10V, SP_20MA );
		}
		else						// Force 0V on even pins
		{
			apu12set( FV1_EVEN_APU_06_OM_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
			dpinviset( "FV1_EVEN_DPIN_06_OM", DPIN_FV, 0.0, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
			sp100set( SPU_C_SPU_GP, SP_FV, 0.0, SP_10V, SP_20MA );
		}

		for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
		{
			// Force test voltage
			if( evenOddPointer == 0 )	// Force even pins
			{
				apu12set( FV1_EVEN_APU_06_OM_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
				dpinviset( "FV1_EVEN_DPIN_06_OM", DPIN_FV, vForce[vForcePointer], DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
				sp100set( SPU_C_SPU_GP, SP_FV, vForce[vForcePointer], SP_10V, SP_2MA );

				lwait( 100 MSEC );

				/*	CP6	DIAG	GLC	SC	LSSB	GHB	GLA	SA	*/
				apu12mi( FV1_EVEN_APU_06_OM_GP, APU12_MI_10X, 21, 11 );
				groupgetresults( (forcingHighV = (vForcePointer == 0)) ? evenAPUPinsHighCurrent_Pass1 : evenAPUPinsLowCurrent_Pass1, numEvenAPUPinsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? evenAPUPinsHighCurrent_Pass1 : evenAPUPinsLowCurrent_Pass1, numEvenAPUPinsPass1*NUM_SITES );

				/*	HA	HB	HC	SDO	SCK	*/
				dpinmi( "FV1_EVEN_DPIN_06_OM", 21, 11, MS_ALL );
				groupgetresults( forcingHighV ? evenDPINsHighCurrent_Pass1 : evenDPINsLowCurrent_Pass1, numEvenDPINsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? evenDPINsHighCurrent_Pass1 : evenDPINsLowCurrent_Pass1, numEvenDPINsPass1*NUM_SITES );

				/*	CB	*/
				sp100mi( SPU_C_SPU_GP, SP_MV_1X, SP_MI_100X, 21, 11 );
				groupgetresults( forcingHighV ? CBHighCurrent : CBLowCurrent, NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? CBHighCurrent : CBLowCurrent, NUM_SITES );
			}
			else						// Force odd pins
			{
				apu12set( FV1_ODD_APU_06_OM_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
				dpinviset( "FV1_ODD_DPIN_06_OM", DPIN_FV, vForce[vForcePointer], DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
				sp100set( FV1_ODD_SPU_06_OM_GP, SP_FV, vForce[vForcePointer], SP_10V, SP_2MA );

				lwait( 5 MSEC );

				/*	GHA	CP5	OOR	GLB	LSSA	PAD	*/
				apu12mi( FV1_ODD_APU_06_OM_GP, APU12_MI_10X, 21, 11 );
				groupgetresults( (forcingHighV = (vForcePointer == 0)) ? oddAPUPinsHighCurrent_Pass1 : oddAPUPinsLowCurrent_Pass1, numOddAPUPinsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? oddAPUPinsHighCurrent_Pass1 : oddAPUPinsLowCurrent_Pass1, numOddAPUPinsPass1*NUM_SITES );

				/*	ENABLE	LA	LB	LC	SDI	STRn	*/
				dpinmi( "FV1_ODD_DPIN_06_OM", 21, 11, MS_ALL );
				groupgetresults( forcingHighV ? oddDPINsHighCurrent_Pass1 : oddDPINsLowCurrent_Pass1, numOddDPINsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? oddDPINsHighCurrent_Pass1 : oddDPINsLowCurrent_Pass1, numOddDPINsPass1*NUM_SITES );

				/*	CC	CA	*/
				sp100mi( FV1_ODD_SPU_06_OM_GP, SP_MV_1X, SP_MI_100X, 21, 11 );
				groupgetresults( forcingHighV ? oddSPUPinsHighCurrent_Pass1: oddSPUPinsLowCurrent_Pass1, numOddSPUPinsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? oddSPUPinsHighCurrent_Pass1: oddSPUPinsLowCurrent_Pass1, numOddSPUPinsPass1*NUM_SITES );
			}
		}
	}

	// Power down and disconnect everything.

	apu12set( FV1_ODD_APU_06_OM_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	dpinviset( "FV1_ODD_DPIN_06_OM", DPIN_FV, 0.0, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	sp100set( FV1_ODD_SPU_06_OM_GP, SP_FV, 0.0, SP_10V, SP_2MA );

	lwait( 1 MSEC );

	apu12set( FV1_ODD_APU_06_OM_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	dpinviset( "FV1_ODD_DPIN_06_OM", DPIN_OFF, 0.0, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	sp100set( FV1_ODD_SPU_06_OM_GP, SP_OFF, 0.0, SP_10V, SP_2MA );	
	apu12set( FV1_EVEN_APU_06_OM_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	dpinviset( "FV1_EVEN_DPIN_06_OM", DPIN_OFF, 0.0, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	sp100set( SPU_C_SPU_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
	mpuset( VBB_MPU_GP, MPU_OFF, MPU_10V_40MA, 0.0, 0.04, -0.04 );

	hcmuxoff( MPUH_2_HCM_GP, HCM_VBB_RELAY, HCMUX_RESET_ON);

	matoff( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP , FALSE );

	gpropenm( GPM_UP4_APU_GP, GPM_UP3_APU_GP );

	cbitopen( 	C13_APUDISC_OR_DIAG_GP,
				C18_DPINDISC_OR_HX_LX_GP,
				C15_SDOBUFFINTOSDO_OR_DPIN_GP,
				C24_APUDISC_OR_SX_GP
				//C40_APUTOCSXM_OR_CP3_SB_CP5_GP,		// Added J. Butland to fix FV contact tests
				//C41_APUTOCSXO_OR_CP2_CP6_SC_GP
				);

	// Pass 2

	// Connect resources
	cbitclose( C28_SPUTOCX_OR_SX_GP );

	hcmuxon( MPUH_2_HCM_GP, HCM_CB_OR_SB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	
	lwait( T_MIXED_CLOSE );

	// Set static voltages.
	apu12set( FV2_STATIC_APU_06_OM_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	for( evenOddPointer = 0; evenOddPointer < 2; evenOddPointer++ )
	{
		if( evenOddPointer == 0 )	// Force 0V on odd pins
		{
			apu12set( FV2_ODD_APU_06_OM_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
			sp100set( SPU_C_SPU_GP, SP_FV, 0.0, SP_10V, SP_2MA );
		}
		else						// Force 0V on even pins
			apu12set( FV2_EVEN_APU_06_OM_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

		for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
		{
			// Force test voltage.
			if( evenOddPointer == 0 )	// Force even pins
			{
				apu12set( FV2_EVEN_APU_06_OM_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

				lwait( 5 MSEC );

				/* CS1P	CS1O	CS2M	CS3P	CS30	*/
				apu12mi( FV2_EVEN_APU_06_OM_GP, APU12_MI_10X, 21, 11 );
				groupgetresults( (vForcePointer == 0) ? evenAPUPinsHighCurrent_Pass2 : evenAPUPinsLowCurrent_Pass2, numEvenAPUPinsPass2*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? evenAPUPinsHighCurrent_Pass2 : evenAPUPinsLowCurrent_Pass2, numEvenAPUPinsPass2*NUM_SITES );
			}
			else						// Force odd pins
			{
				apu12set( FV2_ODD_APU_06_OM_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
				sp100set( SPU_C_SPU_GP, SP_FV, vForce[vForcePointer], SP_10V, SP_2MA );

				lwait( 5 MSEC );

				/*	CS1M	CS2P	CS2O	CS3M	LSSC	GHC	*/
				apu12mi( FV2_ODD_APU_06_OM_GP, APU12_MI_10X, 21, 11 );
				groupgetresults( (forcingHighV = (vForcePointer == 0)) ? oddAPUPinsHighCurrent_Pass2 : oddAPUPinsLowCurrent_Pass2, numOddAPUPinsPass2*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? oddAPUPinsHighCurrent_Pass2 : oddAPUPinsLowCurrent_Pass2, numOddAPUPinsPass2*NUM_SITES );

				/*	SB	*/
				sp100mi( SPU_C_SPU_GP, SP_MV_1X, SP_MI_100X, 21, 11 );
				groupgetresults( forcingHighV ? SBHighCurrent: SBLowCurrent, NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? SBHighCurrent: SBLowCurrent, NUM_SITES );
			}
		}
	}
	
	// Power down and disconnect

	apu12set( FV2_ODD_APU_06_OM_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	sp100set( SPU_C_SPU_GP, SP_FV, 0.0, SP_10V, SP_20MA );	

	lwait( 1 MSEC );

	apu12set( FV2_ODD_APU_06_OM_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	sp100set( SPU_C_SPU_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
	apu12set( FV2_STATIC_APU_06_OM_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( FV2_EVEN_APU_06_OM_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	hcmuxoff( MPUH_2_HCM_GP, HCM_CB_OR_SB_RELAY, HCMUX_WAIT_OFF);

	gpropenm( GPM_UP1_APU_GP );

	cbitopen( C27_SPUDISC_OR_CX_SX_GP, C28_SPUTOCX_OR_SX_GP );
	lwait( T_MIXED_CLOSE MS );

	apu12set( VREG_APU_GP,	APU12_OFF,	0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	sp100set( SPU_A_SPU_GP, SP_OFF,		0.0, SP_10V, SP_2MA );
	apu12set( VIO_APU_GP,	APU12_OFF,	0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( OOR_APU_GP,	APU12_OFF,	0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

	lwait ( 1 MS );

	cbitopen( 	C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP,	C40_APUTOCSXM_OR_CP3_SB_CP5_GP,	C41_APUTOCSXO_OR_CP2_CP6_SC_GP );
	gpropenm(	GPM2_APU10_DISC_UP1_GP,					GPM10_APU22_DISC_UP3_GP,		GPM13_APU23_DISC_UP4_GP );
	
	matoff( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, FALSE );
	matoff( SPUA_H_MATIN_GP, VBB_MTX_MAT_GP, FALSE );

	if( !isPostOM )
		cbitclose ( CAPACITORDISCONNECTS_GP );

	lwait( T_MIXED_CLOSE );

	// Datalog everything

	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		forcingHighV = (vForcePointer == 0);
	
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, forcingHighV ? VBBHighCurrent : VBBLowCurrent, NUM_SITES );

		if( forcingHighV )
		{
			FOR_EACH_SITE( site )
			{
				if( isPostOM )
				{
					OM_data_491061[site].Pins[OM_index].pos.pst = VBBHighCurrent[site].value;
					OM_data_491061[site].Pins[OM_index].neg.pst = VBBLowCurrent[site].value;

				}
				else
				{
					OM_data_491061[site].Pins[OM_index].pos.pre = VBBHighCurrent[site].value;
					OM_data_491061[site].Pins[OM_index].neg.pre = VBBLowCurrent[site].value;
				}
			}
			OM_index++;
		}
	
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, forcingHighV ? VREGHighCurrent : VREGLowCurrent, NUM_SITES );

		if( forcingHighV )
		{
			FOR_EACH_SITE( site )
			{
				if( isPostOM )
				{
					OM_data_491061[site].Pins[OM_index].pos.pst = VREGHighCurrent[site].value;
					OM_data_491061[site].Pins[OM_index].neg.pst = VREGLowCurrent[site].value;
				}
				else
				{
					OM_data_491061[site].Pins[OM_index].pos.pre = VREGHighCurrent[site].value;
					OM_data_491061[site].Pins[OM_index].neg.pre = VREGLowCurrent[site].value;
				}
			}
			OM_index++;
		}

		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, forcingHighV ? VCPHighCurrent : VCPLowCurrent, NUM_SITES );

		if( forcingHighV )
		{
			FOR_EACH_SITE( site )
			{
				if( isPostOM )
				{
					OM_data_491061[site].Pins[OM_index].pos.pst = VCPHighCurrent[site].value;
					OM_data_491061[site].Pins[OM_index].neg.pst = VCPLowCurrent[site].value;
				}
				else
				{
					OM_data_491061[site].Pins[OM_index].pos.pre = VCPHighCurrent[site].value;
					OM_data_491061[site].Pins[OM_index].neg.pre = VCPLowCurrent[site].value;
				}
			}
			OM_index++;
		}

		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, forcingHighV ? VIOHighCurrent : VIOLowCurrent, NUM_SITES );

		if( forcingHighV )
		{
			FOR_EACH_SITE( site )
			{
				if( isPostOM )
				{
					OM_data_491061[site].Pins[OM_index].pos.pst = VIOHighCurrent[site].value;
					OM_data_491061[site].Pins[OM_index].neg.pst = VIOLowCurrent[site].value;
				}
				else
				{
					OM_data_491061[site].Pins[OM_index].pos.pre = VIOHighCurrent[site].value;
					OM_data_491061[site].Pins[OM_index].neg.pre = VIOLowCurrent[site].value;
				}
			}
			OM_index++;
		}

		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, forcingHighV ? VOORHighCurrent : VOORLowCurrent, NUM_SITES );

		if( forcingHighV )
		{
			FOR_EACH_SITE( site )
			{
				if( isPostOM )
				{
					OM_data_491061[site].Pins[OM_index].pos.pst = VOORHighCurrent[site].value;
					OM_data_491061[site].Pins[OM_index].neg.pst = VOORLowCurrent[site].value;
				}
				else
				{
					OM_data_491061[site].Pins[OM_index].pos.pre = VOORHighCurrent[site].value;
					OM_data_491061[site].Pins[OM_index].neg.pre = VOORLowCurrent[site].value;
				}
			}
			OM_index++;
		}

		for( CPPointer = 0; CPPointer<4; CPPointer++ )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, forcingHighV ? CPHighCurrent[CPPointer] : CPLowCurrent[CPPointer], NUM_SITES );

			if( forcingHighV )
			{
				FOR_EACH_SITE( site )
				{
					if( isPostOM )
					{
						OM_data_491061[site].Pins[OM_index].pos.pst = CPHighCurrent[CPPointer][site].value;
						OM_data_491061[site].Pins[OM_index].neg.pst = CPLowCurrent[CPPointer][site].value;
					}
					else
					{
						OM_data_491061[site].Pins[OM_index].pos.pre = CPHighCurrent[CPPointer][site].value;
						OM_data_491061[site].Pins[OM_index].neg.pre = CPLowCurrent[CPPointer][site].value;
					}
				}
				OM_index++;
			}
		}
	}


	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		/*	GHA	CP5	GLB	LSSA	*/
		for ( pinPointer = 0; pinPointer < numOddAPUPinsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, (forcingHighV = (vForcePointer == 0)) ? oddAPUPinsHighCurrent_Pass1 : oddAPUPinsLowCurrent_Pass1, numOddAPUPinsPass1*NUM_SITES, pinPointer, numOddAPUPinsPass1 );

			if( forcingHighV )
			{
				FOR_EACH_SITE( site )
				{
					if( isPostOM )
					{
						OM_data_491061[site].Pins[OM_index].pos.pst = oddAPUPinsHighCurrent_Pass1[ pinPointer + numOddAPUPinsPass1*site ].value;
						OM_data_491061[site].Pins[OM_index].neg.pst = oddAPUPinsLowCurrent_Pass1[ pinPointer + numOddAPUPinsPass1*site ].value;
					}
					else
					{
						OM_data_491061[site].Pins[OM_index].pos.pre = oddAPUPinsHighCurrent_Pass1[ pinPointer + numOddAPUPinsPass1*site ].value;
						OM_data_491061[site].Pins[OM_index].neg.pre = oddAPUPinsLowCurrent_Pass1[ pinPointer + numOddAPUPinsPass1*site ].value;
					}
				}
				OM_index++;
			}

		}
		
		/*	ENABLE	LA	LB	LC	SDI	STRn	*/
		for ( pinPointer = 0; pinPointer < numOddDPINsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, forcingHighV ? oddDPINsHighCurrent_Pass1 : oddDPINsLowCurrent_Pass1, numOddDPINsPass1*NUM_SITES, pinPointer*NUM_SITES, 1 );

			if( forcingHighV )
			{
				FOR_EACH_SITE( site )
				{
					if( isPostOM )
					{
						OM_data_491061[site].Pins[OM_index].pos.pst = oddDPINsHighCurrent_Pass1[ pinPointer*NUM_SITES + site ].value;
						OM_data_491061[site].Pins[OM_index].neg.pst = oddDPINsLowCurrent_Pass1[ pinPointer*NUM_SITES + site ].value;
					}
					else
					{
						OM_data_491061[site].Pins[OM_index].pos.pre = oddDPINsHighCurrent_Pass1[ pinPointer*NUM_SITES + site ].value;
						OM_data_491061[site].Pins[OM_index].neg.pre = oddDPINsLowCurrent_Pass1[ pinPointer*NUM_SITES + site ].value;
					}
				}
				OM_index++;
			}
		}

		/*	CC	CA	*/
		for ( pinPointer = 0; pinPointer < numOddSPUPinsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, forcingHighV ? oddSPUPinsHighCurrent_Pass1 :oddSPUPinsLowCurrent_Pass1, numOddSPUPinsPass1*NUM_SITES, pinPointer, numOddSPUPinsPass1 );

			if( forcingHighV )
			{
				FOR_EACH_SITE( site )
				{
					if( isPostOM )
					{
						OM_data_491061[site].Pins[OM_index].pos.pst = oddSPUPinsHighCurrent_Pass1[ pinPointer + numOddSPUPinsPass1*site ].value;
						OM_data_491061[site].Pins[OM_index].neg.pst = oddSPUPinsLowCurrent_Pass1[ pinPointer + numOddSPUPinsPass1*site ].value;
					}
					else
					{
						OM_data_491061[site].Pins[OM_index].pos.pre = oddSPUPinsHighCurrent_Pass1[ pinPointer + numOddSPUPinsPass1*site ].value;
						OM_data_491061[site].Pins[OM_index].neg.pre = oddSPUPinsLowCurrent_Pass1[ pinPointer + numOddSPUPinsPass1*site ].value;
					}
				}
				OM_index++;
			}
		}
	}

	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		/*	CP6	DIAG	GLC	SC	LSSB	GHB	GLA	SA	*/
		for ( pinPointer = 0; pinPointer < numEvenAPUPinsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, (forcingHighV = (vForcePointer == 0)) ? evenAPUPinsHighCurrent_Pass1 : evenAPUPinsLowCurrent_Pass1, numEvenAPUPinsPass1*NUM_SITES, pinPointer, numEvenAPUPinsPass1 );

			if( forcingHighV )
			{
				FOR_EACH_SITE( site )
				{
					if( isPostOM )
					{
						OM_data_491061[site].Pins[OM_index].pos.pst = evenAPUPinsHighCurrent_Pass1[ pinPointer + numEvenAPUPinsPass1*site ].value;
						OM_data_491061[site].Pins[OM_index].neg.pst = evenAPUPinsLowCurrent_Pass1[ pinPointer + numEvenAPUPinsPass1*site ].value;
					}
					else
					{
						OM_data_491061[site].Pins[OM_index].pos.pre = evenAPUPinsHighCurrent_Pass1[ pinPointer + numEvenAPUPinsPass1*site ].value;
						OM_data_491061[site].Pins[OM_index].neg.pre = evenAPUPinsLowCurrent_Pass1[ pinPointer + numEvenAPUPinsPass1*site ].value;
					}
				}
				OM_index++;
			}

		}

		/*	HA	HB	HC	SDO	SCK	*/
		for ( pinPointer = 0; pinPointer < numEvenDPINsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, forcingHighV ? evenDPINsHighCurrent_Pass1 : evenDPINsLowCurrent_Pass1, numEvenDPINsPass1*NUM_SITES, pinPointer*NUM_SITES, 1 );

			if( forcingHighV )
			{
				FOR_EACH_SITE( site )
				{
					if( isPostOM )
					{
						OM_data_491061[site].Pins[OM_index].pos.pst = evenDPINsHighCurrent_Pass1[ pinPointer*NUM_SITES + site ].value;
						OM_data_491061[site].Pins[OM_index].neg.pst = evenDPINsLowCurrent_Pass1[ pinPointer*NUM_SITES + site ].value;
					}
					else
					{
						OM_data_491061[site].Pins[OM_index].pos.pre = evenDPINsHighCurrent_Pass1[ pinPointer*NUM_SITES + site ].value;
						OM_data_491061[site].Pins[OM_index].neg.pre = evenDPINsLowCurrent_Pass1[ pinPointer*NUM_SITES + site ].value;
					}
				}
				OM_index++;
			}
		}

		msLogResultAll( DSIndex++, forcingHighV ? CBHighCurrent : CBLowCurrent, NUM_SITES );

		if( forcingHighV )
		{
			FOR_EACH_SITE( site )
			{
				if( isPostOM )
				{
					OM_data_491061[site].Pins[OM_index].pos.pst = CBHighCurrent[ site ].value;
					OM_data_491061[site].Pins[OM_index].neg.pst = CBLowCurrent[ site ].value;
				}
				else
				{
					OM_data_491061[site].Pins[OM_index].pos.pre = CBHighCurrent[ site ].value;
					OM_data_491061[site].Pins[OM_index].neg.pre = CBLowCurrent[ site ].value;
				}
			}
			OM_index++;
		}
	}

	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		/*	CS1M	CS2P	CS2O	CS3M	LSSC	GHC	*/
		for ( pinPointer = 0; pinPointer < numOddAPUPinsPass2; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, (forcingHighV = (vForcePointer == 0)) ? oddAPUPinsHighCurrent_Pass2 : oddAPUPinsLowCurrent_Pass2, numOddAPUPinsPass2*NUM_SITES, pinPointer, numOddAPUPinsPass2 );

			if( forcingHighV )
			{	
				FOR_EACH_SITE( site )
				{
					if( isPostOM )
					{
						OM_data_491061[site].Pins[OM_index].pos.pst = oddAPUPinsHighCurrent_Pass2[ pinPointer + numOddAPUPinsPass2*site ].value;
						OM_data_491061[site].Pins[OM_index].neg.pst = oddAPUPinsLowCurrent_Pass2[ pinPointer + numOddAPUPinsPass2*site ].value;
					}
					else
					{
						OM_data_491061[site].Pins[OM_index].pos.pre = oddAPUPinsHighCurrent_Pass2[ pinPointer + numOddAPUPinsPass2*site ].value;
						OM_data_491061[site].Pins[OM_index].neg.pre = oddAPUPinsLowCurrent_Pass2[ pinPointer + numOddAPUPinsPass2*site ].value;
					}
				}
				OM_index++;
			}
		}

		msLogResultAll( DSIndex++, forcingHighV ? SBHighCurrent: SBLowCurrent, NUM_SITES );

		if( forcingHighV )
		{
			FOR_EACH_SITE( site )
			{
				if( isPostOM )
				{
					OM_data_491061[site].Pins[OM_index].pos.pst = SBLowCurrent[ site ].value;
					OM_data_491061[site].Pins[OM_index].neg.pst = SBLowCurrent[ site ].value;
				}
				else
				{
					OM_data_491061[site].Pins[OM_index].pos.pre = SBLowCurrent[ site ].value;
					OM_data_491061[site].Pins[OM_index].neg.pre = SBLowCurrent[ site ].value;
				}
			}
			OM_index++;
		}
	}

	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		forcingHighV = (vForcePointer == 0);

		/* CS1P	CS1O	CS2M	CS3P	CS30	*/
		for ( pinPointer = 0; pinPointer < numEvenAPUPinsPass2; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			//msLogResultAll( DSIndex++, (forcingHighV = (vForcePointer == 0)) ? evenAPUPinsHighCurrent_Pass2 : evenAPUPinsLowCurrent_Pass2, numEvenAPUPinsPass2*NUM_SITES, pinPointer, numEvenAPUPinsPass2 );
			msLogResultAll( DSIndex++, (vForcePointer == 0) ? evenAPUPinsHighCurrent_Pass2 : evenAPUPinsLowCurrent_Pass2, numEvenAPUPinsPass2*NUM_SITES, pinPointer, numEvenAPUPinsPass2 );
			if( forcingHighV )
			{
				FOR_EACH_SITE( site )
				{
					if( isPostOM )
					{
						OM_data_491061[site].Pins[OM_index].pos.pst = evenAPUPinsHighCurrent_Pass2[ pinPointer + numEvenAPUPinsPass2*site ].value;
						OM_data_491061[site].Pins[OM_index].neg.pst = evenAPUPinsHighCurrent_Pass2[ pinPointer + numEvenAPUPinsPass2*site ].value;
					}
					else
					{	
						OM_data_491061[site].Pins[OM_index].pos.pre = evenAPUPinsHighCurrent_Pass2[ pinPointer + numEvenAPUPinsPass2*site ].value;
						OM_data_491061[site].Pins[OM_index].neg.pre = evenAPUPinsHighCurrent_Pass2[ pinPointer + numEvenAPUPinsPass2*site ].value;
					}
				}
				OM_index++;
			}
		}
	}
}

void contact_FT_ForceV_07_wOM( int &DSIndex )
{

	const double	vForce[] = { 0.1, -0.1 };

	const int		        numOddAPUPinsPass1	= 8,
							numEvenAPUPinsPass1	= 8,
							numOddDPINsPass1	= 6,
							numEvenDPINsPass1	= 5,
							numOddSPUPinsPass1	= 2,
							numEvenSPUPinsPass1	= 2,
							numOddAPUPinsPass2	= 2,
							numEvenAPUPinsPass2	= 1;

	unsigned int	evenOddPointer,
					vForcePointer,
					pinPointer,
					CPPointer,
					CP_array[] = { CP1_APU_GP, CP2_APU_GP, CP3_APU_GP, CP4_APU_GP },
					OM_index = 0,
					site;

		RESULTS_STR		evenAPUPinsHighCurrent_Pass1[32],
					evenAPUPinsLowCurrent_Pass1[32],
					evenDPINsHighCurrent_Pass1[20],
					evenDPINsLowCurrent_Pass1[20],
					evenSPUPinsHighCurrent_Pass1[8],
					evenSPUPinsLowCurrent_Pass1[8],
					oddAPUPinsHighCurrent_Pass1[32],
					oddAPUPinsLowCurrent_Pass1[32],
					oddDPINsHighCurrent_Pass1[24],
					oddDPINsLowCurrent_Pass1[24],
					oddSPUPinsHighCurrent_Pass1[8],
					oddSPUPinsLowCurrent_Pass1[8],
					VBBHighCurrent[NUM_SITES],
					VBBLowCurrent[NUM_SITES],
					evenAPUPinsHighCurrent_Pass2[NUM_SITES],
					evenAPUPinsLowCurrent_Pass2[NUM_SITES],
					CBHighCurrent[NUM_SITES],
					CBLowCurrent[NUM_SITES],
					oddAPUPinsHighCurrent_Pass2[8],
					oddAPUPinsLowCurrent_Pass2[8],
					SBHighCurrent[NUM_SITES],
					SBLowCurrent[NUM_SITES],
					VREGHighCurrent[NUM_SITES],
					VBRGHighCurrent[NUM_SITES],
					VCPHighCurrent[NUM_SITES],
					VREGLowCurrent[NUM_SITES],
					VBRGLowCurrent[NUM_SITES],
					VCPLowCurrent[NUM_SITES],
					CPHighCurrent[4][NUM_SITES],
					CPLowCurrent[4][NUM_SITES];

	bool			forcingHighV;


	if( isPostOM )
	{
	// This is the last test so bring all pins down from the default state.
		apu12set( VREG_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( RESETN_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

       lwait( 5 MSEC );	// Discharge capacitors.


		//lwait( 25 MSEC );	// Discharge capacitors.

		//hcmuxon( MPUX_3_HCM_GP, HCM_VREG_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );				
		//hcmuxon( MPUH_2_HCM_GP, HCM_VBB_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );				
		//hcmuxon( MPUH_0_HCM_GP, HCM_VCP_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );				

		//lwait( 25 MSEC );	// Discharge capacitors.

		//hcmuxoff( HCMUX_ALL, HCMUX_FS_ALL, HCMUX_WAIT_ON );

		apu12set( VIO_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( OOR_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( VREG_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( VBB_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

		//dpinviset( "GHx", DPIN_OFF, DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

		dpindisconnect( MS_ALL, NULL );

		cbitopen(	C0_VBBCAPTODISCHARGE_OR_VBB_GP,		C1_VREGCPCAPTODISCHARGE_OR_VREGCP_GP,
					C2_VCPCPCAPTODISCHARGE_OR_VCPCP_GP,	C6_DPINTOGXYDIV_OR_DIRECT_GP,
					C16_SDOTODPIN_OR_BUFFER_GP,			C18_DPINDISC_OR_HX_LX_GP,
					C19_APUTOSA_OR_ENABLE_GP,			C20_APUTOGLB_OR_LB_GP,
					C38_CSXP_CSXM_DISC_OR_COMMON_GP,	C49_VBRGTOVBB_OR_DISC_GP,
					C57_GNDDISC_OR_SX_GP,				C59_GNDDISC_OR_LSSX_GP,
					C60_GNDDISC_OR_CSXM_GP,				C63_GPMDISABLE_ENABLE_GP );	
					//C34_QMSDISC_OR_SDO_GP);	

		cbitopen(	C21_GHXTOAPU_HCM_OR_DPIN_GP,		C22_GLXTOAPU_HCM_OR_DPIN_GP, C45_CSBUFFERTOCS2_OR_CS1_CS3_GP );

		gprclear();
	}

	// PrePass 1
	cbitclose( 	C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP,	C40_APUTOCSXM_OR_CP3_SB_CP5_GP,	C41_APUTOCSXO_OR_CP2_CP6_SC_GP, C49_VBRGTOVBB_OR_DISC_GP );
	gprclosem(	GPM13_APU23_DISC_UP4_GP );

	maton( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, FALSE );
	maton( SPUC_H_MATIN_GP, VBRG_MTX_MAT_GP, FALSE );
	
	hcmuxon( MPUH_2_HCM_GP, HCM_VBB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );

	lwait( T_MIXED_CLOSE );

	//VBB
	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		forcingHighV = (vForcePointer == 0);

		mpuset( VBB_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_400UA, vForce[vForcePointer], 0.0004, -0.0004 );
		lwait( 5 MS );
		mpumi( VBB_MPU_GP, 21, 11 );
		groupgetresults( forcingHighV ? VBBHighCurrent : VBBLowCurrent, NUM_SITES );
		msScaleDataAll( 1.0E6, forcingHighV ? VBBHighCurrent : VBBLowCurrent, NUM_SITES );
	}
	mpuset( VBB_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_400UA, 0.0, 0.0004, -0.0004 );
	lwait( 1 MS );

	//VREG
	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		forcingHighV = (vForcePointer == 0);

		apu12set( VREG_APU_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		lwait( 5 MS );
		apu12mi( VREG_APU_GP, APU12_MI_10X, 21, 11 );
		groupgetresults( forcingHighV ? VREGHighCurrent : VREGLowCurrent, NUM_SITES );
		msScaleDataAll( 1.0E3, forcingHighV ? VREGHighCurrent : VREGLowCurrent, NUM_SITES );
	}
	apu12set( VREG_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	lwait( 1 MS );

	//VCP
	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		forcingHighV = (vForcePointer == 0);

		sp100set( SPU_A_SPU_GP, SP_FV, vForce[vForcePointer], SP_10V, SP_2MA );
		lwait( 50 MS );
		sp100mi( SPU_A_SPU_GP, SP_MV_1X, SP_MI_100X, 21, 11 );
		groupgetresults( forcingHighV ? VCPHighCurrent : VCPLowCurrent, NUM_SITES );
		msScaleDataAll( 1.0E3, forcingHighV ? VCPHighCurrent : VCPLowCurrent, NUM_SITES );
	}
	sp100set( SPU_A_SPU_GP, SP_FV, 0.0, SP_10V, SP_2MA );
	lwait( 1 MS );

	//VBRG
	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		forcingHighV = (vForcePointer == 0);

		sp100set( SPU_C_SPU_GP, SP_FV, vForce[vForcePointer], SP_10V, SP_2MA );
		lwait( 5 MS );
		sp100mi( SPU_C_SPU_GP, SP_MV_1X, SP_MI_100X, 21, 11 );
		groupgetresults( forcingHighV ? VBRGHighCurrent : VBRGLowCurrent, NUM_SITES );
		msScaleDataAll( 1.0E3, forcingHighV ? VBRGHighCurrent : VBRGLowCurrent, NUM_SITES );
	}
	sp100set( SPU_C_SPU_GP, SP_FV, 0.0, SP_10V, SP_2MA );
	lwait( 1 MS );

	mpuset( VBB_MPU_GP, MPU_OFF, MPU_10V_400UA, 0.0, 0.0004, -0.0004 );
	sp100set( SPU_C_SPU_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
	apu12set( VREG_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	sp100set( SPU_A_SPU_GP, SP_OFF, 0.0, SP_10V, SP_2MA );

	lwait( 1 MS );

	matoff( SPUC_H_MATIN_GP, VBB_MTX_MAT_GP, FALSE );
	cbitopen( C49_VBRGTOVBB_OR_DISC_GP );
	hcmuxoff( MPUH_2_HCM_GP, HCM_VBB_RELAY, HCMUX_WAIT_OFF );
	lwait( 1 MS );
	maton( SPUA_H_MATIN_GP, VBRG_MTX_MAT_GP, FALSE );	//tie VBB, VBRG, and VCP to same SPU to free up resource for later use
	lwait( 1 MS );

	apu12set( VREG_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	sp100set( SPU_A_SPU_GP, SP_FV, 0.0, SP_10V, SP_2MA );
	lwait( 1 MS );

	//CP1, CP2, CP3, CP4
	for( CPPointer = 0; CPPointer<4; CPPointer++ )
	{
		apu12set( CP_array[CPPointer], APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	}

	for( CPPointer = 0; CPPointer<4; CPPointer++ )
	{
		for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
		{
			forcingHighV = (vForcePointer == 0);

			apu12set( CP_array[CPPointer], APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
			lwait( 5 MS );
			apu12mi( CP_array[CPPointer], APU12_MI_10X, 21, 11 );
			groupgetresults( forcingHighV ? CPHighCurrent[CPPointer] : CPLowCurrent[CPPointer], NUM_SITES );
			msScaleDataAll( 1.0E3, forcingHighV ? CPHighCurrent[CPPointer] : CPLowCurrent[CPPointer], NUM_SITES );
			apu12set( CP_array[CPPointer], APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
			lwait( 1 MS );
		}
	}
	
	for( CPPointer = 0; CPPointer<4; CPPointer++ )
	{
		apu12set( CP_array[CPPointer], APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	}

	lwait( 1 MS );
	
	for( CPPointer = 0; CPPointer<4; CPPointer++ )
	{
		apu12set( CP_array[CPPointer], APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	}


	// Pass 1

	cbitclose( 	C13_APUDISC_OR_DIAG_GP,					
				C18_DPINDISC_OR_HX_LX_GP,		
				C27_SPUDISC_OR_CX_SX_GP,
				C24_APUDISC_OR_SX_GP
				);

	gprclosem(	GPM_UP4_SPUD_GP, GPM_UP1_APU_GP, GPM_UP3_APU_GP );

	lwait( T_MIXED_CLOSE );

	for( evenOddPointer = 0; evenOddPointer < 2; evenOddPointer++ )
	{
		if( evenOddPointer == 0 )	// Force 0V on odd pins
		{
			apu12set( FV1_ODD_APU_07_OM_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
			dpinviset( "FV1_ODD_DPIN_07_OM", DPIN_FV, 0.0, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
			sp100set( FV1_ODD_SPU_07_OM_GP, SP_FV, 0.0, SP_10V, SP_20MA );
		}
		else						// Force 0V on even pins
		{
			apu12set( FV1_EVEN_APU_07_OM_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
			dpinviset( "FV1_EVEN_DPIN_07_OM", DPIN_FV, 0.0, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
		}

		for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
		{
			// Force test voltage
			if( evenOddPointer == 0 )	// Force even pins
			{
				apu12set( FV1_EVEN_APU_07_OM_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
				dpinviset( "FV1_EVEN_DPIN_07_OM", DPIN_FV, vForce[vForcePointer], DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

				lwait( (forcingHighV = (vForcePointer == 0)) ? 100 MSEC : 5 MSEC );

				/*	CP5	RESETn	GLC	SC	LSSB	GHB	GLA	SA	*/
				apu12mi( FV1_EVEN_APU_07_OM_GP, APU12_MI_10X, 21, 11 );
				groupgetresults( forcingHighV ? evenAPUPinsHighCurrent_Pass1 : evenAPUPinsLowCurrent_Pass1, numEvenAPUPinsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? evenAPUPinsHighCurrent_Pass1 : evenAPUPinsLowCurrent_Pass1, numEvenAPUPinsPass1*NUM_SITES );

				/*	HA	HB	HC	SDO	SCK	*/
				dpinmi( "FV1_EVEN_DPIN_07_OM", 21, 11, MS_ALL );
				groupgetresults( forcingHighV ? evenDPINsHighCurrent_Pass1 : evenDPINsLowCurrent_Pass1, numEvenDPINsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? evenDPINsHighCurrent_Pass1 : evenDPINsLowCurrent_Pass1, numEvenDPINsPass1*NUM_SITES );

			}
			else						// Force odd pins
			{
				apu12set( FV1_ODD_APU_07_OM_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
				dpinviset( "FV1_ODD_DPIN_07_OM", DPIN_FV, vForce[vForcePointer], DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
				sp100set( FV1_ODD_SPU_07_OM_GP, SP_FV, vForce[vForcePointer], SP_10V, SP_20MA );
	
				lwait( 5 MSEC );

				/*	GHA	CP6	DIAG	POK	LSSC	GHC	GLB	LSSA	*/
				apu12mi( FV1_ODD_APU_07_OM_GP, APU12_MI_10X, 21, 11 );
				groupgetresults( (forcingHighV = (vForcePointer == 0)) ? oddAPUPinsHighCurrent_Pass1 : oddAPUPinsLowCurrent_Pass1, numOddAPUPinsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? oddAPUPinsHighCurrent_Pass1 : oddAPUPinsLowCurrent_Pass1, numOddAPUPinsPass1*NUM_SITES );

				/*	LA	LB	LC	SDI	STRn	ENABLE	*/
				dpinmi( "FV1_ODD_DPIN_07_OM", 21, 11, MS_ALL );
				groupgetresults( forcingHighV ? oddDPINsHighCurrent_Pass1 : oddDPINsLowCurrent_Pass1, numOddDPINsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? oddDPINsHighCurrent_Pass1 : oddDPINsLowCurrent_Pass1, numOddDPINsPass1*NUM_SITES );

				/*	CC	CA	*/
				sp100mi( FV1_ODD_SPU_07_OM_GP, SP_MV_1X, SP_MI_100X, 21, 11 );
				groupgetresults( forcingHighV ? oddSPUPinsHighCurrent_Pass1: oddSPUPinsLowCurrent_Pass1, numOddSPUPinsPass1*NUM_SITES );
				msScaleDataAll( 1.0E3, forcingHighV ? oddSPUPinsHighCurrent_Pass1: oddSPUPinsLowCurrent_Pass1, numOddSPUPinsPass1*NUM_SITES );

			}
		}
	}

	// Power down and disconnect everything.

	apu12set( FV1_ODD_APU_07_OM_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	dpinviset( "FV1_ODD_DPIN_07_OM", DPIN_FV, 0.0, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	sp100set( FV1_ODD_SPU_07_OM_GP, SP_FV, 0.0, SP_10V, SP_20MA );

	lwait( 1 MSEC );

	apu12set( FV1_ODD_APU_07_OM_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	dpinviset( "FV1_ODD_DPIN_07_OM", DPIN_OFF, 0.0, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );
	sp100set( FV1_ODD_SPU_07_OM_GP, SP_OFF, 0.0, SP_10V, SP_2MA );	
	apu12set( FV1_EVEN_APU_07_OM_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	dpinviset( "FV1_EVEN_DPIN_07_OM", DPIN_OFF, 0.0, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );


	gpropenm( GPM_UP4_SPUD_GP, GPM_UP1_APU_GP );

	cbitopen( 	C13_APUDISC_OR_DIAG_GP,
				C24_APUDISC_OR_SX_GP
				);

	// Pass 2

	// Connect resources
	cbitclose( C23_HCMTOCX_OR_SX_GP );
	//hcmuxon( MPUH_2_HCM_GP, HCM_CB_OR_SB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	hcmuxon( MPUX_1_HCM_GP, HCM_CB_OR_SB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	

	lwait( T_MIXED_CLOSE );

	// Set static voltages.
	apu12set( FV2_STATIC_APU_07_OM_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	dpinviset( "FV2_STATIC_DPIN_07_OM", DPIN_FV, 0.0, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	for( evenOddPointer = 0; evenOddPointer < 2; evenOddPointer++ )
	{
		if( evenOddPointer == 0 )	// Force 0V on odd pins
		{
			apu12set( FV2_ODD_APU_07_OM_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
			mpuset( MPU_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_40MA, 0.0, 0.04, -0.04 );
		}
		else						// Force 0V on even pins
		{
			apu12set( FV2_EVEN_APU_07_OM_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
			sp100set( CB_SPU_GP, SP_FV, 0.0, SP_10V, SP_20MA );
		}

		for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
		{
			// Force test voltage.
			if( evenOddPointer == 0 )	// Force even pins
			{
				apu12set( FV2_EVEN_APU_07_OM_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
				sp100set( CB_SPU_GP, SP_FV, vForce[vForcePointer], SP_10V, SP_20MA );

				lwait( 5 MSEC );

				/* SBL	*/
				apu12mi( FV2_EVEN_APU_07_OM_GP, APU12_MI_10X, 21, 11 );
				groupgetresults( (forcingHighV = (vForcePointer == 0)) ? evenAPUPinsHighCurrent_Pass2 : evenAPUPinsLowCurrent_Pass2, numEvenAPUPinsPass2*NUM_SITES );

	            //groupgetresults( (vForcePointer == 0) ? evenAPUPinsHighCurrent_Pass2 : evenAPUPinsLowCurrent_Pass2, numEvenAPUPinsPass2*NUM_SITES );
				/*	CB	*/
				sp100mi( CB_SPU_GP, SP_MV_1X, SP_MI_100X, 21, 11 );
				groupgetresults( forcingHighV ? CBHighCurrent: CBLowCurrent, NUM_SITES );
			}
			else						// Force odd pins
			{
				apu12set( FV2_ODD_APU_07_OM_GP, APU12_FV, vForce[vForcePointer], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
				mpuset( MPU_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_40MA, vForce[vForcePointer], 0.04, -0.04 );

				lwait( 5 MSEC );

				/*	SAL	SCL	*/
				apu12mi( FV2_ODD_APU_07_OM_GP, APU12_MI_10X, 21, 11 );
				groupgetresults( (forcingHighV = (vForcePointer == 0)) ? oddAPUPinsHighCurrent_Pass2 : oddAPUPinsLowCurrent_Pass2, numOddAPUPinsPass2*NUM_SITES );

				/*	SB	*/
				mpumi( MPU_MPU_GP, 21, 11 );
				groupgetresults( forcingHighV ? SBHighCurrent: SBLowCurrent, NUM_SITES );
			}
		}
	}

	// Power down and disconnect

	apu12set( FV2_ODD_APU_07_OM_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	mpuset( MPU_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_40MA, 0.0, 0.04, -0.04 );	

	lwait( 1 MSEC );

	apu12set( FV2_ODD_APU_07_OM_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	mpuset( MPU_MPU_GP, MPU_OFF, MPU_10V_400UA, 0.0, 0.04, -0.04 );
	sp100set( CB_SPU_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
	apu12set( FV2_STATIC_APU_07_OM_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( FV2_EVEN_APU_07_OM_GP, APU12_OFF, vForce[vForcePointer], APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	dpinviset( "FV2_STATIC_DPIN_07_OM", DPIN_OFF, 0.0, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );

	hcmuxoff( MPUH_2_HCM_GP, HCM_CB_OR_SB_RELAY, HCMUX_WAIT_OFF);

	gpropenm( GPM_UP3_APU_GP );

	cbitopen( C27_SPUDISC_OR_CX_SX_GP, C23_HCMTOCX_OR_SX_GP, C18_DPINDISC_OR_HX_LX_GP );
	lwait( 3 MS );

	apu12set( VREG_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
	sp100set( SPU_A_SPU_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
	lwait( 1 MS );

	cbitopen( 	C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP,	C40_APUTOCSXM_OR_CP3_SB_CP5_GP,	C41_APUTOCSXO_OR_CP2_CP6_SC_GP, C49_VBRGTOVBB_OR_DISC_GP );
	gpropenm(	GPM13_APU23_DISC_UP4_GP );

	matoff( SPUA_H_MATIN_GP, VCP_MTX_MAT_GP, FALSE );
	matoff( SPUC_H_MATIN_GP, VBRG_MTX_MAT_GP, FALSE );
	cbitclose( C49_VBRGTOVBB_OR_DISC_GP );
	matoff( SPUA_H_MATIN_GP, VBRG_MTX_MAT_GP, FALSE );

	if( !isPostOM )
		cbitclose ( CAPACITORDISCONNECTS_GP );

	lwait( T_MIXED_CLOSE );

	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		forcingHighV = (vForcePointer == 0);
	
		//SetSubTestNumber( SubTestNmbr[DSIndex] );
		  SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, forcingHighV ? VBBHighCurrent : VBBLowCurrent, NUM_SITES );

		if( forcingHighV )
		{
			FOR_EACH_SITE( site )
			{
				if( isPostOM )
				{
					OM_data_491071[site].Pins[OM_index].pos.pst = VBBHighCurrent[site].value;
					OM_data_491071[site].Pins[OM_index].neg.pst = VBBLowCurrent[site].value;
				}
				else
				{
					OM_data_491071[site].Pins[OM_index].pos.pre = VBBHighCurrent[site].value;
					OM_data_491071[site].Pins[OM_index].neg.pre = VBBLowCurrent[site].value;
				}
			}
			OM_index++;
		}
		
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, forcingHighV ? VREGHighCurrent : VREGLowCurrent, NUM_SITES );

		if( forcingHighV )
		{
			FOR_EACH_SITE( site )
			{
				if( isPostOM )
				{
					OM_data_491071[site].Pins[OM_index].pos.pst = VREGHighCurrent[site].value;
					OM_data_491071[site].Pins[OM_index].neg.pst = VREGLowCurrent[site].value;
				}
				else
				{
					OM_data_491071[site].Pins[OM_index].pos.pre = VREGHighCurrent[site].value;
					OM_data_491071[site].Pins[OM_index].neg.pre = VREGLowCurrent[site].value;
				}
			}
			OM_index++;
		}

		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, forcingHighV ? VCPHighCurrent : VCPLowCurrent, NUM_SITES );

		if( forcingHighV )
		{
			FOR_EACH_SITE( site )
			{
				if( isPostOM )
				{
					OM_data_491071[site].Pins[OM_index].pos.pst = VCPHighCurrent[site].value;
					OM_data_491071[site].Pins[OM_index].neg.pst = VCPLowCurrent[site].value;
				}
				else
				{
					OM_data_491071[site].Pins[OM_index].pos.pre = VCPHighCurrent[site].value;
					OM_data_491071[site].Pins[OM_index].neg.pre = VCPLowCurrent[site].value;
				}
			}
			OM_index++;
		}

		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, forcingHighV ? VBRGHighCurrent : VBRGLowCurrent, NUM_SITES );

		if( forcingHighV )
		{
			FOR_EACH_SITE( site )
			{
				if( isPostOM )
				{
					OM_data_491071[site].Pins[OM_index].pos.pst = VBRGHighCurrent[site].value;
					OM_data_491071[site].Pins[OM_index].neg.pst = VBRGLowCurrent[site].value;
				}
				else
				{
					OM_data_491071[site].Pins[OM_index].pos.pre = VBRGHighCurrent[site].value;
					OM_data_491071[site].Pins[OM_index].neg.pre = VBRGLowCurrent[site].value;
				}
			}
			OM_index++;
		}

		for( CPPointer = 0; CPPointer<4; CPPointer++ )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, forcingHighV ? CPHighCurrent[CPPointer] : CPLowCurrent[CPPointer], NUM_SITES );

			if( forcingHighV )
			{
				FOR_EACH_SITE( site )
				{
					if( isPostOM )
					{
						OM_data_491071[site].Pins[OM_index].pos.pst = CPHighCurrent[CPPointer][site].value;
						OM_data_491071[site].Pins[OM_index].neg.pst = CPLowCurrent[CPPointer][site].value;
					}
					else
					{
						OM_data_491071[site].Pins[OM_index].pos.pre = CPHighCurrent[CPPointer][site].value;
						OM_data_491071[site].Pins[OM_index].neg.pre = CPLowCurrent[CPPointer][site].value;
					}
				}
				OM_index++;
			}
		}
	}

	// Datalog everything

	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		/*	GHA	CP6	DIAG	POK	LSSC	GHC	GLB	LSSA	*/
		for ( pinPointer = 0; pinPointer < numOddAPUPinsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, (forcingHighV = (vForcePointer == 0)) ? oddAPUPinsHighCurrent_Pass1 : oddAPUPinsLowCurrent_Pass1, numOddAPUPinsPass1*NUM_SITES, pinPointer, numOddAPUPinsPass1 );

			if( forcingHighV )
			{
				FOR_EACH_SITE( site )
				{
					if( isPostOM )
					{
						OM_data_491071[site].Pins[OM_index].pos.pst = oddAPUPinsHighCurrent_Pass1[ pinPointer + numOddAPUPinsPass1*site ].value;
						OM_data_491071[site].Pins[OM_index].neg.pst = oddAPUPinsLowCurrent_Pass1[ pinPointer + numOddAPUPinsPass1*site ].value;
					}
					else
					{
						OM_data_491071[site].Pins[OM_index].pos.pre = oddAPUPinsHighCurrent_Pass1[ pinPointer + numOddAPUPinsPass1*site ].value;
						OM_data_491071[site].Pins[OM_index].neg.pre = oddAPUPinsLowCurrent_Pass1[ pinPointer + numOddAPUPinsPass1*site ].value;
					}
				}
				OM_index++;
			}
		}
		
		/*	LA	LB	LC	SDI	STRn	ENABLE	*/
		for ( pinPointer = 0; pinPointer < numOddDPINsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, forcingHighV ? oddDPINsHighCurrent_Pass1 : oddDPINsLowCurrent_Pass1, numOddDPINsPass1*NUM_SITES, pinPointer*NUM_SITES, 1 );

			if( forcingHighV )
			{
				FOR_EACH_SITE( site )
				{
					if( isPostOM )
					{
						OM_data_491071[site].Pins[OM_index].pos.pst = oddDPINsHighCurrent_Pass1[ pinPointer*NUM_SITES + site ].value;
						OM_data_491071[site].Pins[OM_index].neg.pst = oddDPINsLowCurrent_Pass1[ pinPointer*NUM_SITES + site ].value;
					}
					else
					{
						OM_data_491071[site].Pins[OM_index].pos.pre = oddDPINsHighCurrent_Pass1[ pinPointer*NUM_SITES + site ].value;
						OM_data_491071[site].Pins[OM_index].neg.pre = oddDPINsLowCurrent_Pass1[ pinPointer*NUM_SITES + site ].value;
					}
				}
				OM_index++;
			}
		}

		/*	CC	CA	*/
		for ( pinPointer = 0; pinPointer < numOddSPUPinsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, forcingHighV ? oddSPUPinsHighCurrent_Pass1 :oddSPUPinsLowCurrent_Pass1, numOddSPUPinsPass1*NUM_SITES, pinPointer, numOddSPUPinsPass1 );
			
			if( forcingHighV )
			{
				FOR_EACH_SITE( site )
				{
					if( isPostOM )
					{
						OM_data_491071[site].Pins[OM_index].pos.pst = oddSPUPinsHighCurrent_Pass1[ pinPointer + numOddSPUPinsPass1*site ].value;
						OM_data_491071[site].Pins[OM_index].neg.pst = oddSPUPinsLowCurrent_Pass1[ pinPointer + numOddSPUPinsPass1*site ].value;
					}
					else
					{
						OM_data_491071[site].Pins[OM_index].pos.pre = oddSPUPinsHighCurrent_Pass1[ pinPointer + numOddSPUPinsPass1*site ].value;
						OM_data_491071[site].Pins[OM_index].neg.pre = oddSPUPinsLowCurrent_Pass1[ pinPointer + numOddSPUPinsPass1*site ].value;
					}
				}
				OM_index++;
			}
		}

	}

	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		/*	CP5	RESETn	GLC	SC	LSSB	GHB	GLA	SA	*/
		for ( pinPointer = 0; pinPointer < numEvenAPUPinsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, (forcingHighV = (vForcePointer == 0)) ? evenAPUPinsHighCurrent_Pass1 : evenAPUPinsLowCurrent_Pass1, numEvenAPUPinsPass1*NUM_SITES, pinPointer, numEvenAPUPinsPass1 );

			if( forcingHighV )
			{
				FOR_EACH_SITE( site )
				{
					if( isPostOM )
					{
						OM_data_491071[site].Pins[OM_index].pos.pst = evenAPUPinsHighCurrent_Pass1[ pinPointer + numEvenAPUPinsPass1*site ].value;
						OM_data_491071[site].Pins[OM_index].neg.pst = evenAPUPinsLowCurrent_Pass1[ pinPointer + numEvenAPUPinsPass1*site ].value;
					}
					else
					{
						OM_data_491071[site].Pins[OM_index].pos.pre = evenAPUPinsHighCurrent_Pass1[ pinPointer + numEvenAPUPinsPass1*site ].value;
						OM_data_491071[site].Pins[OM_index].neg.pre = evenAPUPinsLowCurrent_Pass1[ pinPointer + numEvenAPUPinsPass1*site ].value;
					}
				}
				OM_index++;
			}
		}

		/*	HA	HB	HC	SDO	SCK	*/
		for ( pinPointer = 0; pinPointer < numEvenDPINsPass1; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, forcingHighV ? evenDPINsHighCurrent_Pass1 : evenDPINsLowCurrent_Pass1, numEvenDPINsPass1*NUM_SITES, pinPointer*NUM_SITES, 1 );

			if( forcingHighV )
			{
				FOR_EACH_SITE( site )
				{
					if( isPostOM )
					{
						OM_data_491071[site].Pins[OM_index].pos.pst = evenDPINsHighCurrent_Pass1[ pinPointer*NUM_SITES + site ].value;
						OM_data_491071[site].Pins[OM_index].neg.pst = evenDPINsLowCurrent_Pass1[ pinPointer*NUM_SITES + site ].value;
					}
					else
					{
						OM_data_491071[site].Pins[OM_index].pos.pre = evenDPINsHighCurrent_Pass1[ pinPointer*NUM_SITES + site ].value;
						OM_data_491071[site].Pins[OM_index].neg.pre = evenDPINsLowCurrent_Pass1[ pinPointer*NUM_SITES + site ].value;
					}
				}
				OM_index++;
			}
		}
	}

	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		/*	SAL	SCL	*/
		for ( pinPointer = 0; pinPointer < numOddAPUPinsPass2; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, (forcingHighV = (vForcePointer == 0)) ? oddAPUPinsHighCurrent_Pass2 : oddAPUPinsLowCurrent_Pass2, numOddAPUPinsPass2*NUM_SITES, pinPointer, numOddAPUPinsPass2 );

			if( forcingHighV )
			{
				FOR_EACH_SITE( site )
				{
					if( isPostOM )
					{
						OM_data_491071[site].Pins[OM_index].pos.pst = oddAPUPinsHighCurrent_Pass2[ pinPointer + numOddAPUPinsPass2*site ].value;
						OM_data_491071[site].Pins[OM_index].neg.pst = oddAPUPinsLowCurrent_Pass2[ pinPointer + numOddAPUPinsPass2*site ].value;
					}
					else
					{
						OM_data_491071[site].Pins[OM_index].pos.pre = oddAPUPinsHighCurrent_Pass2[ pinPointer + numOddAPUPinsPass2*site ].value;
						OM_data_491071[site].Pins[OM_index].neg.pre = oddAPUPinsLowCurrent_Pass2[ pinPointer + numOddAPUPinsPass2*site ].value;
					}
				}
				OM_index++;
			}
		}

		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, forcingHighV ? SBHighCurrent: SBLowCurrent, NUM_SITES );

		if( forcingHighV )
		{
			FOR_EACH_SITE( site )
			{
				if( isPostOM )
				{
					OM_data_491071[site].Pins[OM_index].pos.pst = SBLowCurrent[ site ].value;
					OM_data_491071[site].Pins[OM_index].neg.pst = SBLowCurrent[ site ].value;
				}
				else
				{
					OM_data_491071[site].Pins[OM_index].pos.pre = SBLowCurrent[ site ].value;
					OM_data_491071[site].Pins[OM_index].neg.pre = SBLowCurrent[ site ].value;
				}
			}
			OM_index++;
		}
	}

	for( vForcePointer = 0; vForcePointer < 2; vForcePointer++ )
	{
		/* SBL	*/
		for ( pinPointer = 0; pinPointer < numEvenAPUPinsPass2; ++pinPointer )
		{
			SetSubTestNumber( SubTestNmbr[DSIndex] );
			msLogResultAll( DSIndex++, (forcingHighV = (vForcePointer == 0)) ? evenAPUPinsHighCurrent_Pass2 : evenAPUPinsLowCurrent_Pass2, numEvenAPUPinsPass2*NUM_SITES, pinPointer, numEvenAPUPinsPass2 );
	          //msLogResultAll( DSIndex++, (vForcePointer == 0) ? evenAPUPinsHighCurrent_Pass2 : evenAPUPinsLowCurrent_Pass2, numEvenAPUPinsPass2*NUM_SITES, pinPointer, numEvenAPUPinsPass2 );
			if( forcingHighV )
			{
				FOR_EACH_SITE( site )
				{
					if( isPostOM )
					{
						OM_data_491071[site].Pins[OM_index].pos.pst = evenAPUPinsHighCurrent_Pass2[ pinPointer + numEvenAPUPinsPass2*site ].value;
						OM_data_491071[site].Pins[OM_index].neg.pst = evenAPUPinsHighCurrent_Pass2[ pinPointer + numEvenAPUPinsPass2*site ].value;
					}
					else
					{	
						OM_data_491071[site].Pins[OM_index].pos.pre = evenAPUPinsHighCurrent_Pass2[ pinPointer + numEvenAPUPinsPass2*site ].value;
						OM_data_491071[site].Pins[OM_index].neg.pre = evenAPUPinsHighCurrent_Pass2[ pinPointer + numEvenAPUPinsPass2*site ].value;
					}
				}
				OM_index++;
			}
		}

		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResultAll( DSIndex++, forcingHighV ? CBHighCurrent : CBLowCurrent, NUM_SITES );

		if( forcingHighV )
		{
			FOR_EACH_SITE( site )
			{
				if( isPostOM )
				{
					OM_data_491071[site].Pins[OM_index].pos.pst = CBHighCurrent[ site ].value;
					OM_data_491071[site].Pins[OM_index].neg.pst = CBLowCurrent[ site ].value;
				}
				else
				{
					OM_data_491071[site].Pins[OM_index].pos.pre = CBHighCurrent[ site ].value;
					OM_data_491071[site].Pins[OM_index].neg.pre = CBLowCurrent[ site ].value;
				}
			}
			OM_index++;
		}
	}	
}

void testGateLeakage( int &DSIndex )
{
#define NUM_GATE_PINS	6

	enum gatePins { GHA, GHB, GHC, GLA, GLB, GLC };

	RESULTS_STR	negativeResults[NUM_GATE_PINS * NUM_SITES],
				positiveResults[NUM_GATE_PINS * NUM_SITES],
				zeroResults[NUM_GATE_PINS * NUM_SITES];

	double deltaCurrent[NUM_GATE_PINS][NUM_SITES];

	const double	testVoltage = 0.1;

	int site, gatePin, range, OM_index;

	if( temperature == HOT )
		range = APU12_1MA;
	else
		range = APU12_100UA;

	if( product == A491061 )
		OM_index = OM106_GHA_gl;
	else
		OM_index = OM107_GHA_gl;

	////////////////////////////////
	// Set Vbb and Vio to 0 V
	
	////////////////////////////////
	// Connect Vreg, Sx, LSSx, and Cx to ground
	// Gxx to APUs

	hcmuxon( MPUX_1_HCM_GP, HCM_CA_OR_SA_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );
	hcmuxon( MPUX_1_HCM_GP, HCM_CB_OR_SB_F_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );
	hcmuxon( MPUX_1_HCM_GP, HCM_CC_OR_SC_F_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );
	hcmuxon( MPUX_3_HCM_GP, HCM_VREG_F_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_OFF );

	cbitopen( C21_GHXTOAPU_HCM_OR_DPIN_GP, C22_GLXTOAPU_HCM_OR_DPIN_GP );
	cbitclose( C57_GNDDISC_OR_SX_GP, C59_GNDDISC_OR_LSSX_GP );

	gprclosem( GPM5_APU11_DISC_UP2_GP, GPM10_APU22_DISC_UP3_GP );

	lwait( T_MIXED_BOTH );

	apu12set( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	if ( product == A491061 )
	{
		apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( OOR_APU_GP, APU12_FV, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
	}
	else
		apu12set( RESETN_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	mpuset ( MPU_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_40MA, 0.0, 0.04, -0.04 );

	///////////////////////////////
	// Apply -100 mV to Gxx and measure current

	apu12set(  GXX_PINS_GP, APU12_FV, -testVoltage, APU12_3p6V, range, APU12_PIN_TO_VI );
	lwait( 25 MSEC );
	apu12mi( GXX_PINS_GP, APU12_MI_10X, 4000 /*42*/, 11 );
	groupgetresults( negativeResults, NUM_SITES * NUM_GATE_PINS );
	msScaleDataAll( 1E6, negativeResults, NUM_SITES * NUM_GATE_PINS );

	//////////////////////////////
	// Apply +100 mV to Gxx and measure current

	apu12set(  GXX_PINS_GP, APU12_FV, testVoltage, APU12_3p6V, range, APU12_PIN_TO_VI );
	lwait( 25 MSEC );
	apu12mi( GXX_PINS_GP, APU12_MI_10X, 4000 /*42*/, 11 );
	groupgetresults( positiveResults, NUM_SITES * NUM_GATE_PINS );
	msScaleDataAll( 1E6, positiveResults, NUM_SITES * NUM_GATE_PINS );

	//////////////////////////////
	// Calculate dI = current @ -100 mV - current @ 100 mV
	for( gatePin = GHA; gatePin <= GLC; gatePin++ )
		FOR_EACH_SITE ( site )
			deltaCurrent[gatePin][site] = negativeResults[site*NUM_GATE_PINS + gatePin].value - positiveResults[site*NUM_GATE_PINS + gatePin].value;


	/////////////////////////////
	// Apply 200 mV to Vreg and Cx
	mpuset ( MPU_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_40MA, 0.2, 0.04, -0.04 );

	////////////////////////////
	// Apply 0 V to Gxx and measure current
	apu12set(  GXX_PINS_GP, APU12_FV, 0.0, APU12_3p6V, range, APU12_PIN_TO_VI );
	lwait( 5 MSEC );
	apu12mi( GXX_PINS_GP, APU12_MI_10X, 42, 11 );
	groupgetresults( zeroResults, NUM_SITES * NUM_GATE_PINS );
	msScaleDataAll( 1E6, zeroResults, NUM_SITES * NUM_GATE_PINS );

	///////////////////////////////
	// Clean up

	mpuset ( MPU_MPU_GP, MPU_FV_HI_CHAN, MPU_10V_40MA, 0.0, 0.04, -0.04 );

	lwait( 5 MSEC );

	mpuset(  MPU_MPU_GP, MPU_OFF, MPU_10V_400UA, 0.0, 0.0, 0.0 );

	apu12set( GXX_PINS_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( VBB_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	if ( product == A491061 )
	{
		apu12set( VIO_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( OOR_APU_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );
	}
	else
		apu12set( RESETN_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	cbitopen( C57_GNDDISC_OR_SX_GP, C59_GNDDISC_OR_LSSX_GP );

	gpropenm( GPM5_APU11_DISC_UP2_GP, GPM10_APU22_DISC_UP3_GP );

	hcmuxoff( MPUX_1_HCM_GP, HCM_CA_OR_SA_RELAY, HCMUX_WAIT_OFF );
	hcmuxoff( MPUX_1_HCM_GP, HCM_CB_OR_SB_F_RELAY, HCMUX_WAIT_OFF );
	hcmuxoff( MPUX_1_HCM_GP, HCM_CC_OR_SC_F_RELAY, HCMUX_WAIT_OFF );
	hcmuxoff( MPUX_3_HCM_GP, HCM_VREG_F_RELAY, HCMUX_WAIT_OFF );

	/////////////////////////////////
	// Datalog results

	for( gatePin = GHA; gatePin <= GLC; gatePin++ )
	{
		FOR_EACH_SITE ( site )
			msLogResult( site, DSIndex, negativeResults[site*NUM_GATE_PINS + gatePin].value );
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] );

		FOR_EACH_SITE( site )
		{
			if( isPostOM )
			{
				if( product == A491061 )
					OM_data_491061[site].Pins[OM_index].neg.pst = negativeResults[site*NUM_GATE_PINS + gatePin].value;
				else
					OM_data_491071[site].Pins[OM_index].neg.pst = negativeResults[site*NUM_GATE_PINS + gatePin].value;
			}
			else
			{
				if( product == A491061 )
					OM_data_491061[site].Pins[OM_index].neg.pre = negativeResults[site*NUM_GATE_PINS + gatePin].value;
				else
					OM_data_491071[site].Pins[OM_index].neg.pre = negativeResults[site*NUM_GATE_PINS + gatePin].value;
			}
		}
		OM_index++;
	}

	OM_index-=6;	//set back to GHA spot for POS tests

	for( gatePin = GHA; gatePin <= GLC; gatePin++ )
	{
		FOR_EACH_SITE ( site )
			msLogResult( site, DSIndex, positiveResults[site*NUM_GATE_PINS + gatePin].value );
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] );

		FOR_EACH_SITE( site )
		{
			if( isPostOM )
			{
				if( product == A491061 )
					OM_data_491061[site].Pins[OM_index].pos.pst = positiveResults[site*NUM_GATE_PINS + gatePin].value;
				else
					OM_data_491071[site].Pins[OM_index].pos.pst = positiveResults[site*NUM_GATE_PINS + gatePin].value;
			}
			else
			{
				if( product == A491061 )
					OM_data_491061[site].Pins[OM_index].pos.pre = positiveResults[site*NUM_GATE_PINS + gatePin].value;
				else
					OM_data_491071[site].Pins[OM_index].pos.pre = positiveResults[site*NUM_GATE_PINS + gatePin].value;
			}
		}
		OM_index++;
	}

	if (0)	// Skip delta tests.
		for( gatePin = GHA; gatePin <= GLC; gatePin++ )
		{
			FOR_EACH_SITE ( site )
				msLogResult( site, DSIndex, deltaCurrent[gatePin][site] );
			DSIndex++;
			SetSubTestNumber( SubTestNmbr[DSIndex] );
		}
	else
	{
		DSIndex+=6;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	for( gatePin = GHA; gatePin <= GLC; gatePin++ )
	{
		FOR_EACH_SITE ( site )
			msLogResult( site, DSIndex, zeroResults[site*NUM_GATE_PINS + gatePin].value );
		DSIndex++;
		SetSubTestNumber( SubTestNmbr[DSIndex] );

		FOR_EACH_SITE( site )
		{
			if( isPostOM )
			{
				if( product == A491061 )
					OM_data_491061[site].Pins[OM_index].pos.pst = zeroResults[site*NUM_GATE_PINS + gatePin].value;
				else
					OM_data_491071[site].Pins[OM_index].pos.pst = zeroResults[site*NUM_GATE_PINS + gatePin].value;
			}
			else
			{
				if( product == A491061 )
					OM_data_491061[site].Pins[OM_index].pos.pre = zeroResults[site*NUM_GATE_PINS + gatePin].value;
				else
					OM_data_491071[site].Pins[OM_index].pos.pre = zeroResults[site*NUM_GATE_PINS + gatePin].value;
			}
		}
		OM_index++;
	}
}

void OM_delta_datalog( int &DSIndex )
{
	int site, dlogs, i;

	if( product == A491061 )
	{
		dlogs = NUM_PINS_106;
		DSIndex++;	//skip over blank
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		for( i=0; i<dlogs; i++ )
		{
			FOR_EACH_SITE( site )
				msLogResult( site, DSIndex, OM_data_491061[site].Pins[i].pos.getdelta() );
			DSIndex++;
		}


		for( i=0; i<(dlogs-6); i++ )
		{
			FOR_EACH_SITE( site )
				msLogResult( site, DSIndex, OM_data_491061[site].Pins[i].neg.getdelta() );
			DSIndex++;
		}

	}
	else
	{
		dlogs = NUM_PINS_107;
		DSIndex+=114;	//skip over blanks and 106 datalogs
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		for( i=0; i<dlogs; i++ )
		{
			FOR_EACH_SITE( site )
				msLogResult( site, DSIndex, OM_data_491071[site].Pins[i].pos.getdelta() );
			DSIndex++;
		}


		for( i=0; i<(dlogs-6); i++ )
		{
			FOR_EACH_SITE( site )
				msLogResult( site, DSIndex, OM_data_491071[site].Pins[i].neg.getdelta() );
			DSIndex++;
		}

	}


}

void zapCxPins()
{
	enum tCxPins { caPin = 0, cbPin, ccPin, numCxPins };

	// setup clocks on MPU
	mcuconnect	( MCU_CH0, "GROUP%d", MPU_MPU_GP );

	// setup mpu
	mpuset(MPU_MPU_GP, MPU_FIAWG_HI_CHAN, MPU_10V_4A, CxHighCurrentPulse.dAWGArray[0], 5.0, -5.0 );
	mpuawgselect(MPU_MPU_GP, CxHighCurrentPulse.cAwgName, 1, CxHighCurrentPulse.iTotalNumPts, 0);	
	mpuadcmode( MPU_MPU_GP, MPU_MI, 1 );

	// loop through each Cx pin
	for( unsigned int cxPin = caPin; cxPin < numCxPins; cxPin++ )
	{

		// mux mpu onto Cx pin
		switch( cxPin )
		{
			case caPin:				
				hcmuxon( MPUX_1_HCM_GP, HCM_CA_OR_SA_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_ON );			
				break;

			case cbPin:		   
				hcmuxon( MPUX_1_HCM_GP, HCM_CB_OR_SB_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_ON );
				break;	

			case ccPin:				  
				hcmuxon( MPUX_1_HCM_GP, HCM_CC_OR_SC_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_ON );
				break;
		}

		// pulse -2 A for 200 us
		mcurun( CxHighCurrentPulse.cSeq ,MCU_NODIGITAL );

		blockread(MPU_MPU_GP, CxHighCurrentPulse.iTotalNumPts);
		namearray( "ZapCurrent", NAMEARRAY_MPUADC, MPU_MPU_GP, 1 );

		lwait( 1 MSEC );

	}

	mpuadcmode( MPU_MPU_GP, MPU_OFF, 1 );
	mpuset(MPU_MPU_GP, MPU_OFF, MPU_10V_4MA, CxHighCurrentPulse.dAWGArray[0], 5.0, -5.0 );

	// disconnect mpu
	hcmuxoff( MPUX_1_HCM_GP, HCM_CC_OR_SC_RELAY, HCMUX_WAIT_ON );

	// disconnect clock
	mcuconnect( MCU_CHLOFF, "GROUP%d", MPU_MPU_GP );
}


// Test Function: Continuity
ETS_PRGFLOW_FUNC Testtime( int DSIndex, LPCTSTR TestLabel )
{
    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
	double time;
	if(location == PACKAGETEST)
	{
		time = 15;
	}
	else	//Ignore probe.
	{
		time = 0;
	}
	drv.LogTime(time,AD_DEBUG);
    return( msSiteStat( MS_ALL ) ); // Return w/status

} // END_ETS_PRGFLOW_FUNC