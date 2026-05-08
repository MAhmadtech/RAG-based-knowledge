
/*****************************************************************************
*                                                                            *
*				4910 Test Program											 *		
*				ETS-364 Solution											 *
*				Three Phase Pre-Driver										 *
*                                                                            *
*       Source title:   CSense.cpp											 *
*        Description:	Current	Sense Amps & Opamp							 *
*         Written by:   Dave Katz	                                         *
*            Created:   12/27/10		                                     *
*   Last Modified by:										                 *
*             Status:   Coding			                                     *
*                                                                            *
*****************************************************************************/

#include		"includes.h"

// Test Function: CS_Servo
ETS_PRGFLOW_FUNC CS_Servo( int DSIndex, LPCTSTR TestLabel )
{

	SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

//	if(Quad_Site)
		return( msSiteStat( MS_ALL ) ); // No servo in quad site boards

	RESULTS_STR	results[NUM_SITES],
				results4[4*NUM_SITES],
				index1[NUM_SITES],
				index2[NUM_SITES],
				initial_value[NUM_SITES],
				Final_value[NUM_SITES];

	ACCUMULATOR_STR accum[NUM_SITES];

	int		site=0,
			idx,
			transient,
			divider,
			csb,
			points,
			samples=100;	// 1.1 msec
			samples=4000;	// 44 msec for precision
	int		dlog_all=0;
			dlog_all=1;	// for evaluation

	double	cmMIN_out0P3[NUM_SITES][4],
			Vios[NUM_SITES][4],
			cmMIN_out3P0[NUM_SITES][4],
			Avol[NUM_SITES][4],
			cmMAX_out0P3[NUM_SITES][4],
			cmMAX_out3P0[NUM_SITES][4],
			cmMIN_out3P0RP[NUM_SITES][4],
			cmMIN_out3P0RPM[NUM_SITES][4],
			cmMAX_out0P3_vdd3[NUM_SITES][4],
			cmMIN_out0P3_vdd3[NUM_SITES][4],
			CMR_out0P3[NUM_SITES][4],
			CMR_out3P0[NUM_SITES][4],
			PSR_out3P0[NUM_SITES][4],
			PSR_cm_min[NUM_SITES][4],
			vo,
			vo_min_OPAO,
			vin,
			vcm,
			vcm_s,
			vcm_o,
			iout,
			vreg=13.0,
			atten=500,
			rs=1000,
			value[NUM_SITES];

	vdd=VDD_NOM;

	gprclosem(GPM3_UP1_UP9_FLT_OR_SPU0H_SPU26H);	// SPU0H to VBB
	cbitclose(C42_SB_to_NOTHING_or_PGND,C45_SA_SC_to_NOTHING_or_PGND); //Sx to gnd
	cbitclose(C0_APU0_to_DIAG_or_CSAP,C1_APU1_2_3_to_SPI_IN_or_AMPS,C4_APU4_to_SDO_or_CSCP,
		C6_APU6_to_RESET_or_OPAP,C8_APU_1_5_to_CSAM_or_CSAO_also_APU5_to_CSCM_or_CSCO);

		//C29_AP_BP_REF_to_DGS_or_APU, C59_CP_OP_REF_to_DGS_or_APU,C30_P_to_1K_SERIES_R_or_SHORT,C27_APU_3_2_to_CSBM_or_CSBO_also_APU2_to_OPAM_or_OPAO,
//		C31_etc_AMP_INPUTS_to_CLOSED_LOOP_FEEDBACK_or_SERVO,C33_SERVO_to_100X_or_500X,C39_OPAM_to_NORMAL_or_UNITY_GAIN);	// 

	dpinforce(DP12_RST, "0", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );	// Sleep  
	qmsset		( QMS2_GP, QMS_20V, QMS_400KHZ );
	if (location==PROBETEST)
		qmsset		( QMS0_GP, QMS_20V, QMS_400KHZ );
	vo_min_OPAO = 0.30;
	vin=0.0;
	lwait (3 MSEC);	// Let relays settle
	apu12set(APU0_DIAG_CSAP_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );		// Vin A
	apu12set(APU20_CSBP_AGND_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );		// Vin B
	apu12set(APU4_SDO_CSCP_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );			// Vin C
	apu12set(APU_OPAMP2_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );			// Vo initial state

	////////////////////////////////////////////
	//	Power up
	////////////////////////////////////////////
	apu12set(APU16_VDD_GP, APU12_FV, vdd, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		// VDD
	apu12set(APU21_VREG_SC_GP, APU12_FV, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG
	dpinforce(DP12_RST, "1", VDD_NOM, 0.0, MS_ALL);	// Wake up the part

//	load_serial("1111 0000 0000 0000");			// CP Off
//	load_serial("0110 1000 0010 0000", NoTestMode);// CSB=0 slow - not default condition
//	load_serial("0001 1000 0000 0000");			// clock off, force lock

//ama	cbitclose(C5_APU5_8_9_to_PARALLEL_INPUTS_or_OPAMPC2_GXA, C52_APU12_13_to_PARALLEL_INPUTS_or_GXB, C53_APU14_15_to_PARALLEL_INPUTS_or_GXC,C22_CSXP_to_APU_or_SERVO);	// needed APU for test mode
	vo=0.3;		//MIN
	apu12set(APU6_RESET_OPAP_GP, APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Vo O

	sp100set( SPU0_MTX_UP1_VBB_GP, SP_FV, VBB_NOM, SP_30V, SP_100MA);

//ama	cbitopen(C29_AP_BP_REF_to_DGS_or_APU, C59_CP_OP_REF_to_DGS_or_APU, C39_OPAM_to_NORMAL_or_UNITY_GAIN);
//ama	cbitclose(C10_CSAM_CSCM_to_DGS_or_SERVO,C31_etc_AMP_INPUTS_to_CLOSED_LOOP_FEEDBACK_or_SERVO,C32_CSBM_OPAM_to_DGS_or_SERVO,
//ama		cbitcloseC35_CSBO_OPAO_to_CLOSED_LOOP_or_INTEGRATOR,C36_INTEGRATOR_to_1X_or_HI_GAIN,C38_CSAO_CSCO_to_CLOSED_LOOP_or_INTEGRATOR);
	lwait (3 MSEC);

	for( idx = 0; idx < 4; idx++)  
	{
		switch (idx)	// measure 4 opamps.  Relay in QMS0 - K21 to do 2 parallel
		{
			case 0:		if (location==PROBETEST) cbitclose(C20_QMS2H_to_CSAO_CSBO_or_CSCO_OPAO);		break;//Using qms0 mux
			case 1:														cbitclose(C21_QMS2H_to_CSAO_CSCO_or_CSBO_OPAO);	break;
			case 2:		cbitclose(C20_QMS2H_to_CSAO_CSBO_or_CSCO_OPAO);	cbitopen(C21_QMS2H_to_CSAO_CSCO_or_CSBO_OPAO);	break;
			case 3:	vcm=vcm_o;											cbitclose(C21_QMS2H_to_CSAO_CSCO_or_CSBO_OPAO);	break;
		}

		////////////////////////////////////////////////////
		// VCM=MIN	Vo=MIN=0.3	VDD=nom=5.0
		////////////////////////////////////////////////////
//		vcm_s=-1.0;	// through DM_4910MH_005
		vcm_s=0.0;	// DM_4910MH_011 11/6/12
		vcm_o=0.0;	//MIN
/*		apu12set(APU0_DIAG_CSAP_GP,			APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo A
		apu12set(APU1_STR_CSAO_CSAM_GP,		APU12_FV, vcm_s, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm A
		apu12set(APU20_CSBP_AGND_GP,		APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo B
		apu12set(APU3_SDI_CSBO_CSBM_GP,		APU12_FV, vcm_s, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm B
		apu12set(APU4_SDO_CSCP_GP,			APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo C
		apu12set(APU5_COAST_CSCO_CSCM_GP,	APU12_FV, vcm_s, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm C
*/		apu12set(APU_CSxM_GP,			APU12_FV, vcm_s, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm A,B,C
		apu12set(APU2_SCK_OPAO_OPAM_GP, APU12_FV, vcm_o, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm O
//		vo=0.3;		//MIN
		apu12set(APU_CSxP_GP,			APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo A,B,C
		apu12set(APU6_RESET_OPAP_GP,	APU12_FV, vo_min_OPAO, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo O
		lwait (4 MSEC);	// Let  settle
		// change to measuring 2 per loop when DUT card is like probe
		if ((location==PROBETEST)&& (idx<2))
			qmsmv( QMS0_GP, QMS_PREC, samples, 11 );
		else
			qmsmv( QMS2_GP, QMS_PREC, samples, 11 );
		groupgetresults(results,NUM_SITES);
		if(dlog_all)
			msLogResultAll(DSIndex++, results, NUM_SITES);
		else
		{
			DSIndex++;
		    SetSubTestNumber( SubTestNmbr[DSIndex] );
		}
		FOR_EACH_SITE(site, NUM_SITES)
		{
			cmMIN_out0P3[site][idx]=results[site].value;
		}

		////////////////////////////////////////////////////
		// Noise measurement, mainly for oscillation
		////////////////////////////////////////////////////
		if ((location==PROBETEST)&& (idx<2))
			namearray	( "QMS_data", NAMEARRAY_QMS_DSP, QMS0_GP, 1 );
		else
			namearray	( "QMS_data", NAMEARRAY_QMS_DSP, QMS2_GP, 1 );
		dspstddev("QMS_data", 1, samples);
		groupgetresults(results,NUM_SITES);
		msScaleDataAll(1E3,results,NUM_SITES);	// V to mV
		msLogResultAll(DSIndex++, results, NUM_SITES);

		////////////////////////////////////////////////////
		// VCM=MIN	Vo=MAX=3.0	VDD=nom=5.0
		////////////////////////////////////////////////////
		vo=3.0;	//MAX = VDD-0.3
/*		apu12set(APU0_DIAG_CSAP_GP, APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Vo A
		apu12set(APU20_CSBP_AGND_GP, APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Vo B
		apu12set(APU4_SDO_CSCP_GP, APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );			// Vo C
*/		apu12set(APU_CSxP_GP,		APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Vo A,B,C
		apu12set(APU6_RESET_OPAP_GP,APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Vo O
		lwait (2 MSEC);
		// change to measuring 2 per loop when DUT card is like probe
		if ((location==PROBETEST)&& (idx<2))
			qmsmv( QMS0_GP, QMS_PREC, samples, 11 );
		else
			qmsmv( QMS2_GP, QMS_PREC, samples, 11 );
		groupgetresults(results,NUM_SITES);
		if(dlog_all)
			msLogResultAll(DSIndex++, results, NUM_SITES);
		else
		{
			DSIndex++;
		    SetSubTestNumber( SubTestNmbr[DSIndex] );
		}
		FOR_EACH_SITE(site, NUM_SITES)
		{
			cmMIN_out3P0[site][idx]=results[site].value;
		}

		////////////////////////////////////////////////////
		// VCM=MAX	Vo=MIN=0.3	VDD=nom=5.0
		////////////////////////////////////////////////////
		vcm_s=2.0;	//MAX
		apu12set(APU_CSxM_GP,			APU12_FV, vcm_s, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm A,B,C
		vcm_o=2.70;	//same as MAX at VDD=3.0, don't mix CMRR with PSRR
		apu12set(APU2_SCK_OPAO_OPAM_GP, APU12_FV, vcm_o, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm O
		vo=0.3;		//MIN
		apu12set(APU_CSxP_GP,			APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo A,B,C
		apu12set(APU6_RESET_OPAP_GP,	APU12_FV, vo_min_OPAO, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo O
		lwait (1 MSEC);
		// change to measuring 2 per loop when DUT card is like probe
		if ((location==PROBETEST)&& (idx<2))
			qmsmv( QMS0_GP, QMS_PREC, samples, 11 );
		else
			qmsmv( QMS2_GP, QMS_PREC, samples, 11 );
		groupgetresults(results,NUM_SITES);
		if(dlog_all)
			msLogResultAll(DSIndex++, results, NUM_SITES);
		else
		{
			DSIndex++;
		    SetSubTestNumber( SubTestNmbr[DSIndex] );
		}
		FOR_EACH_SITE(site, NUM_SITES)
		{
			cmMAX_out0P3[site][idx]=results[site].value;
		}

		////////////////////////////////////////////////////
		// VCM=MAX	Vo=MAX=3.0	VDD=nom=5.0
		////////////////////////////////////////////////////
		vo=3.0;		//MAX
		apu12set(APU_CSxP_GP,			APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo A,B,C
		apu12set(APU6_RESET_OPAP_GP,	APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo O
		vcm_s=2.0;	//MAX
		apu12set(APU_CSxM_GP,			APU12_FV, vcm_s, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm A,B,C
		vcm_o=2.70;	//same as MAX at VDD=3.0, don't mix CMRR with PSRR
		apu12set(APU2_SCK_OPAO_OPAM_GP, APU12_FV, vcm_o, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm O
		lwait (1 MSEC);
		// change to measuring 2 per loop when DUT card is like probe
		if ((location==PROBETEST)&& (idx<2))
			qmsmv( QMS0_GP, QMS_PREC, samples, 11 );
		else
			qmsmv( QMS2_GP, QMS_PREC, samples, 11 );
		groupgetresults(results,NUM_SITES);
		if(dlog_all)
			msLogResultAll(DSIndex++, results, NUM_SITES);
		else
		{
			DSIndex++;
		    SetSubTestNumber( SubTestNmbr[DSIndex] );
		}
		FOR_EACH_SITE(site, NUM_SITES)
		{
			cmMAX_out3P0[site][idx]=results[site].value;
		}

		////////////////////////////////////////////////////
		// VCM=0	Vo=MAX=3.0	VDD=nom=5.0	RinP=1k
		////////////////////////////////////////////////////
		cbitopen(C30_P_to_1K_SERIES_R_or_SHORT);
		vo=3.0;		//MAX
		apu12set(APU_CSxP_GP,			APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo A,B,C
		apu12set(APU6_RESET_OPAP_GP,	APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo O
//		vcm_s=2.0;	//MAX
		vcm_s=0.0;	//MIN spec condition
		apu12set(APU_CSxM_GP,			APU12_FV, vcm_s, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm A,B,C
//		vcm_o=2.70;	//same as MAX at VDD=3.0, don't mix CMRR with PSRR
		vcm_o=0.0;	// for consistency
		apu12set(APU2_SCK_OPAO_OPAM_GP, APU12_FV, vcm_o, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm O
		lwait (3 MSEC);
		// change to measuring 2 per loop when DUT card is like probe
		if ((location==PROBETEST)&& (idx<2))
			qmsmv( QMS0_GP, QMS_PREC, samples, 11 );
		else
			qmsmv( QMS2_GP, QMS_PREC, samples, 11 );
		groupgetresults(results,NUM_SITES);
		if(dlog_all)
			msLogResultAll(DSIndex++, results, NUM_SITES);
		else
		{
			DSIndex++;
		    SetSubTestNumber( SubTestNmbr[DSIndex] );
		}
		FOR_EACH_SITE(site, NUM_SITES)
		{
			cmMIN_out3P0RP[site][idx]=results[site].value;
		}

		////////////////////////////////////////////////////
		// VCM=MIN	Vo=MAX=3.0	VDD=nom=5.0	RinP=RinM=1k
		////////////////////////////////////////////////////
		cbitclose(C34_M_to_SHORT_or_1K_SERIES_R);
/*		vo=3.0;		//MAX
		apu12set(APU_CSxP_GP,			APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo A,B,C
		apu12set(APU6_RESET_OPAP_GP,	APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo O
		vcm_s=0.0;
		apu12set(APU_CSxM_GP,			APU12_FV, vcm_s, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm A,B,C
		vcm_o=0.0;	
		apu12set(APU2_SCK_OPAO_OPAM_GP, APU12_FV, vcm_o, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm O
*/		lwait (4 MSEC);
		// change to measuring 2 per loop when DUT card is like probe
		if ((location==PROBETEST)&& (idx<2))
			qmsmv( QMS0_GP, QMS_PREC, samples, 11 );
		else
			qmsmv( QMS2_GP, QMS_PREC, samples, 11 );
		groupgetresults(results,NUM_SITES);
		if(dlog_all)
			msLogResultAll(DSIndex++, results, NUM_SITES);
		else
		{
			DSIndex++;
		    SetSubTestNumber( SubTestNmbr[DSIndex] );
		}
		FOR_EACH_SITE(site, NUM_SITES)
		{
			cmMIN_out3P0RPM[site][idx]=results[site].value;
		}

		////////////////////////////////////////////////////
		// VCM=HI	Vo=MIN=0.3	VDD=min=3.0
		////////////////////////////////////////////////////
		cbitopen(C34_M_to_SHORT_or_1K_SERIES_R);
		cbitclose(C30_P_to_1K_SERIES_R_or_SHORT);
		vdd=VDD_MIN;
		vo=0.3;		//MIN
		apu12set(APU16_VDD_GP, APU12_FV, vdd, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set(APU_CSxP_GP,			APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo A,B,C
		apu12set(APU6_RESET_OPAP_GP,	APU12_FV, vo_min_OPAO, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo O
		vcm_s=2.0;	//MAX
		apu12set(APU_CSxM_GP,			APU12_FV, vcm_s, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm A,B,C
		vcm_o=2.7;	//same as MAX at VDD=3.0, don't mix CMRR with PSRR
		apu12set(APU2_SCK_OPAO_OPAM_GP, APU12_FV, vcm_o, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm O
		lwait (3 MSEC);
		// change to measuring 2 per loop when DUT card is like probe
		if ((location==PROBETEST)&& (idx<2))
			qmsmv( QMS0_GP, QMS_PREC, samples, 11 );
		else
			qmsmv( QMS2_GP, QMS_PREC, samples, 11 );
		groupgetresults(results,NUM_SITES);
		apu12set(APU_OPAMP1_GP, APU12_STANDBY, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set(APU_OPAMP2_GP, APU12_STANDBY, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

		if(dlog_all)
			msLogResultAll(DSIndex++, results, NUM_SITES);
		else
		{
			DSIndex++;
		    SetSubTestNumber( SubTestNmbr[DSIndex] );
		}
		FOR_EACH_SITE(site, NUM_SITES)
		{
			cmMAX_out0P3_vdd3[site][idx]=results[site].value;
		}

		////////////////////////////////////////////////////
		// VCM=MIN	Vo=MIN=0.3	VDD=min=3.0
		////////////////////////////////////////////////////
		vo=0.3;
/*		apu12set(APU0_DIAG_CSAP_GP, APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Vo A
		apu12set(APU20_CSBP_AGND_GP, APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Vo B
		apu12set(APU4_SDO_CSCP_GP, APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );			// Vo C
*/		apu12set(APU_CSxP_GP,		APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Vo A,B,C
		apu12set(APU6_RESET_OPAP_GP,APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Vo O
//		vcm_s=-1.0;	// through DM_4910MH_005
		vcm_s=0.0;	// DM_4910MH_011 11/6/12
		apu12set(APU_CSxM_GP,			APU12_FV, vcm_s, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm A,B,C
		vcm_o=0.0;
		apu12set(APU2_SCK_OPAO_OPAM_GP, APU12_FV, vcm_o, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm O
		lwait (3 MSEC);
		// change to measuring 2 per loop when DUT card is like probe
		if ((location==PROBETEST)&& (idx<2))
			qmsmv( QMS0_GP, QMS_PREC, samples, 11 );
		else
			qmsmv( QMS2_GP, QMS_PREC, samples, 11 );
		groupgetresults(results,NUM_SITES);
		if(dlog_all)
			msLogResultAll(DSIndex++, results, NUM_SITES);
		else
		{
			DSIndex++;
		    SetSubTestNumber( SubTestNmbr[DSIndex] );
		}
		FOR_EACH_SITE(site, NUM_SITES)
		{
			cmMIN_out0P3_vdd3[site][idx]=results[site].value;
		}
		apu12set(APU_OPAMP1_GP, APU12_STANDBY, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set(APU_OPAMP2_GP, APU12_STANDBY, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		vdd=VDD_NOM;
		apu12set(APU16_VDD_GP, APU12_FV, vdd, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	}

	////////////////////////////////////////////
	// Calculate performance results
	////////////////////////////////////////////
	for( idx = 0; idx < 4; idx++)  
	{
		if(idx==3)
			vcm=0.3;
		else
	//		vcm=-1.0;	// through DM_4910MH_005
			vcm=0.0;	// DM_4910MH_011 11/6/12

		FOR_EACH_SITE(site, NUM_SITES)
		{
			results[site].value=(cmMIN_out0P3[site][idx]-vcm);
			results[site].value=results[site].value * -1e3/atten;		// convert from V x atten to mV
		}
		msLogResultAll(DSIndex++, results, NUM_SITES);			// Vios
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}

	for( idx = 0; idx < 4; idx++)  
	{
		FOR_EACH_SITE(site, NUM_SITES)
		{
			results[site].value=atten*(3.0-0.3)/(cmMIN_out0P3[site][idx]-cmMIN_out3P0[site][idx]);
			if(results[site].value>0.99e6)
				results[site].value=1.0e6;	// high clamp 120 dB
			if(results[site].value<-1e5)
				results[site].value=1.122e6;	// unmeasurably high (negative) 121 dB
			if(results[site].value<=1.0 && results[site].value>=-1e5)
				results[site].value=0.9999;	// something broke! 0 dB
			if(results[site].value<200 && results[site].value>1.0)
				results[site].value=199.5;	// low clamp 46 dB, 10V integrator swing
			results[site].value=20*log10(results[site].value);
		}
		msLogResultAll(DSIndex++, results, NUM_SITES);			// Avol
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}

	for( idx = 0; idx < 4; idx++)  
	{
		if(idx==3)
			vcm=2.4;
		else
			vcm=2.0;
		FOR_EACH_SITE(site, NUM_SITES)
		{
			results[site].value=(cmMAX_out0P3[site][idx]-cmMIN_out0P3[site][idx]-vcm)/(atten*vcm);
			CMR_out0P3[site][idx]=results[site].value;
		}
		msScaleDataAll(1E3, results, NUM_SITES);	// V/V to mV/V
		msLogResultAll(DSIndex++, results, NUM_SITES);	// ACMR
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}
		
	for( idx = 0; idx < 4; idx++)  
	{
		FOR_EACH_SITE(site, NUM_SITES)
		{
			results[site].value=fabs(CMR_out0P3[site][idx]);
			if(results[site].value>0.99e-2)
				results[site].value=1.0e-2;	// low clamp 40 dB
			if(results[site].value<1e-6)
				results[site].value=1e-6;	// high clamp 120 dB
			results[site].value=-20*log10(results[site].value);
		}
		msLogResultAll(DSIndex++, results, NUM_SITES);			// CMRR
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}

	for( idx = 0; idx < 4; idx++)  
	{
		if(idx==3)
			vcm=2.4;
		else
			vcm=2.0;
		FOR_EACH_SITE(site, NUM_SITES)
		{
			results[site].value=(cmMAX_out3P0[site][idx]-cmMIN_out3P0[site][idx]-vcm)/(atten*vcm);
			CMR_out3P0[site][idx]=results[site].value;
		}
		msScaleDataAll(1E3, results, NUM_SITES);	// V/V to mV/V
		msLogResultAll(DSIndex++, results, NUM_SITES);	// ACMR3
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}
		
	for( idx = 0; idx < 4; idx++)  
	{
		FOR_EACH_SITE(site, NUM_SITES)
		{
			results[site].value=fabs(CMR_out3P0[site][idx]);
			if(results[site].value>0.99e-2)
				results[site].value=1.0e-2;	// low clamp 40 dB
			if(results[site].value<1e-6)
				results[site].value=1e-6;	// high clamp 120 dB
			results[site].value=-20*log10(results[site].value);
		}
		msLogResultAll(DSIndex++, results, NUM_SITES);			// CMRR3
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}

	rs=1e4;			// modified SN1 11/7/12
	for( idx = 0; idx < 4; idx++)  
	{
		FOR_EACH_SITE(site, NUM_SITES)
		{
			results[site].value=(cmMIN_out3P0[site][idx]-cmMIN_out3P0RP[site][idx]);
			results[site].value=results[site].value *1E6 / (rs * atten);		// convert from V across Rs x atten to uA
		}
		msLogResultAll(DSIndex++, results, NUM_SITES);			// IBias
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}

//	rs=1e3;			// patch for SN2 11/9/12
	for( idx = 0; idx < 4; idx++)  
	{
		FOR_EACH_SITE(site, NUM_SITES)
		{
			results[site].value=(cmMIN_out3P0[site][idx]-cmMIN_out3P0RPM[site][idx]);
			results[site].value=results[site].value *1E6 / (rs * atten);		// convert from V across Rs x atten to uA
		}
		msLogResultAll(DSIndex++, results, NUM_SITES);			// IOffset
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}

	for( idx = 0; idx < 4; idx++)  
	{
		FOR_EACH_SITE(site, NUM_SITES)
		{
			results[site].value=(cmMAX_out0P3[site][idx]-cmMAX_out0P3_vdd3[site][idx]);
			results[site].value=-results[site].value /((5.0-3.0) * atten);
			PSR_out3P0[site][idx]=results[site].value;
		}
		msScaleDataAll(1E3, results, NUM_SITES);	// V/V to mV/V
		msLogResultAll(DSIndex++, results, NUM_SITES);			// APSR
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}

	for( idx = 0; idx < 4; idx++)  
	{
		FOR_EACH_SITE(site, NUM_SITES)
		{
			results[site].value=fabs(PSR_out3P0[site][idx]);
			if(results[site].value>0.99e-2)
				results[site].value=1.0e-2;	// low clamp 40 dB
			if(results[site].value<1e-6)
				results[site].value=1e-6;	// high clamp 120 dB
			results[site].value=-20*log10(results[site].value);
		}
		msLogResultAll(DSIndex++, results, NUM_SITES);			// PSRR cm_max
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}

	for( idx = 0; idx < 4; idx++)  
	{
		FOR_EACH_SITE(site, NUM_SITES)
		{
			results[site].value=(cmMIN_out0P3[site][idx]-cmMIN_out0P3_vdd3[site][idx]);

			results[site].value=-results[site].value /((5.0-3.0) * atten);
			PSR_out3P0[site][idx]=results[site].value;
		}
		msScaleDataAll(1E3, results, NUM_SITES);	// V/V to mV/V
		msLogResultAll(DSIndex++, results, NUM_SITES);			// APSR
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}

	for( idx = 0; idx < 4; idx++)  
	{
		FOR_EACH_SITE(site, NUM_SITES)
		{
			results[site].value=fabs(PSR_out3P0[site][idx]);
			if(results[site].value>0.99e-1)
				results[site].value=1.0e-1;	// low clamp 20 dB
			if(results[site].value<1e-6)
				results[site].value=1e-6;	// high clamp 120 dB
			results[site].value=-20*log10(results[site].value);
		}
		msLogResultAll(DSIndex++, results, NUM_SITES);			// PSRR
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}


	///////////
	// cleanup:
	apu12set(APU16_VDD_GP,			APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );		// VDD
	mcuconnect	( MCU_CHLOFF, "ALL");
	cbitopen(C36_INTEGRATOR_to_1X_or_HI_GAIN);
	lwait (3 MSEC);
	dpinforce(DP12_RST, "-", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );	// Sleep  
	dpinforce(DP15_OPAMPS, "-", 5.0, 1.0, MS_ALL );

	apu12set(APU0_DIAG_CSAP_GP,		APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Vo A
	apu12set(APU1_STR_CSAO_CSAM_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm A
	apu12set(APU20_CSBP_AGND_GP,	APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Vo B
	apu12set(APU3_SDI_CSBO_CSBM_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm B
	apu12set(APU4_SDO_CSCP_GP,		APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );			// Vo C
	apu12set(APU5_COAST_CSCO_CSCM_GP,APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm C
	apu12set(APU6_RESET_OPAP_GP,	APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Vo O
	apu12set(APU2_SCK_OPAO_OPAM_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm O

	apu12set(APU16_VDD_GP,			APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// VDD
	apu12set(APU21_VREG_SC_GP,		APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG
	sp100set( SPU0_MTX_UP1_VBB_GP, SP_OFF, VBB_NOM, SP_30V, SP_100MA);

	gpropenm(GPM3_UP1_UP9_FLT_OR_SPU0H_SPU26H);	// SPU0H to VBB
	cbitopen(C21_QMS2H_to_CSAO_CSCO_or_CSBO_OPAO);
	cbitopen(C0_APU0_to_DIAG_or_CSAP,C1_APU1_2_3_to_SPI_IN_or_AMPS,C4_APU4_to_SDO_or_CSCP,
//ama		C5_APU5_8_9_to_PARALLEL_INPUTS_or_OPAMPC2_GXA, C52_APU12_13_to_PARALLEL_INPUTS_or_GXB, C53_APU14_15_to_PARALLEL_INPUTS_or_GXC,C6_APU6_to_RESET_or_OPAP,
		C8_APU_1_5_to_CSAM_or_CSAO_also_APU5_to_CSCM_or_CSCO,C10_CSAM_CSCM_to_DGS_or_SERVO,
		C20_QMS2H_to_CSAO_CSBO_or_CSCO_OPAO,C21_QMS2H_to_CSAO_CSCO_or_CSBO_OPAO);
	cbitopen(C22_CSXP_to_APU_or_SERVO,C30_P_to_1K_SERIES_R_or_SHORT,C27_APU_3_2_to_CSBM_or_CSBO_also_APU2_to_OPAM_or_OPAO,
//ama		C31_etc_AMP_INPUTS_to_CLOSED_LOOP_FEEDBACK_or_SERVO,C32_CSBM_OPAM_to_DGS_or_SERVO,C33_SERVO_to_100X_or_500X,
		C35_CSBO_OPAO_to_CLOSED_LOOP_or_INTEGRATOR,	C38_CSAO_CSCO_to_CLOSED_LOOP_or_INTEGRATOR,
		C39_OPAM_to_NORMAL_or_UNITY_GAIN, C42_SB_to_NOTHING_or_PGND,C45_SA_SC_to_NOTHING_or_PGND);

	qmsset(QMS0_GP, QMS_OFF, QMS_400KHZ );
	qmsset(QMS2_GP, QMS_OFF, QMS_400KHZ );
	qmsadcmode(QMS0_GP, QMS_ADC_OFF );
	qmsadcmode(QMS2_GP, QMS_ADC_OFF );
	qmspedestal ( QMS0_GP, QMS_PED_OFF, 0.0, QMS_0p9X );
	qmspedestal ( QMS2_GP, QMS_PED_OFF, 0.0, QMS_0p9X );

	mcuconnect(MCU_CHLOFF , "GROUP%d", QMS2_GP );

    return( msSiteStat( MS_ALL ) ); // Return w/status

} // END_ETS_PRGFLOW_FUNC CS_Servo

