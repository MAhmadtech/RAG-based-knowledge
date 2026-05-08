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

// Test Function: CSense
ETS_PRGFLOW_FUNC CSense( int DSIndex, LPCTSTR TestLabel )
{

	SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	return( msSiteStat( MS_ALL ) ); // Return w/status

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
//			divider,
			csb,
			points,
			samples=100;	// 1.1 msec
			samples=4000;	// 44 msec for precision
	int		dlog_all=0;
			dlog_all=1;	// for evaluation

	double	cmMIN_out0P3[NUM_SITES][4],
//			Vios[NUM_SITES][4],
			cmMIN_out3P0[NUM_SITES][4],
//			Avol[NUM_SITES][4],
			cmMAX_out0P3[NUM_SITES][4],
			cmMAX_out3P0[NUM_SITES][4],
			cmMIN_out3P0RP[NUM_SITES][4],
			cmMIN_out3P0RPM[NUM_SITES][4],
			cmMAX_out0P3_vdd5[NUM_SITES][4],
			CMR_out0P3[NUM_SITES][4],
			CMR_out3P0[NUM_SITES][4],
			PSR_out3P0[NUM_SITES][4],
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
//			ten_pct,
			twenty_pct,
			margin,
			start=0.45,	// microseconds into digitized QMS where DCH steps 50%
			value[NUM_SITES];

	char	*amp[] = {"CSA","CSB","CSC","OPA"};
	char	*trans[] = {"rise","fall","overload"};

//	vdd=3.3;
	vdd=VDD_NOM;

	gprclosem(
				GPM3_UP1_UP9_FLT_OR_SPU0H_SPU26H,
				GPM19_UP5_UP13_FLT_OR_SPU8H_SPU36H
				);	// SPU0H to VBB
	cbitclose(C42_SB_to_NOTHING_or_PGND,C45_SA_SC_to_NOTHING_or_PGND); //Sx to gnd
	cbitclose(C0_APU0_to_DIAG_or_CSAP,C1_APU1_2_3_to_SPI_IN_or_AMPS,C4_APU4_to_SDO_or_CSCP,/*C5_APU5_8_9_12_13_14_15_to_PARALLEL_INPUTS_or_1OPAMPC2_GXX,
		*/C6_APU6_to_RESET_or_OPAP,C8_APU_1_5_to_CSAM_or_CSAO_also_APU5_to_CSCM_or_CSCO,
		C29_P_REFERENCE_to_DGS_or_APU,C30_P_to_1K_SERIES_R_or_SHORT,C27_APU_3_2_to_CSBM_or_CSBO_also_APU2_to_OPAM_or_OPAO,
		C31_AMP_INPUTS_to_CLOSED_LOOP_FEEDBACK_or_SERVO,C33_SERVO_to_100X_or_500X,C39_OPAM_to_NORMAL_or_UNITY_GAIN);	// 

	dpinforce(DP12_RST, "0", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );	// Sleep  
	qmsset		( QMS2_GP, QMS_20V, QMS_400KHZ );
	if (location==PROBETEST)
		qmsset		( QMS0_GP, QMS_20V, QMS_400KHZ );
	vo_min_OPAO = 0.30;
	vin=0.0;
	lwait (3 MSEC);	// Let relays settle
	apu12set(APU0_DIAG_CSAP_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );		// Vin A
	//apu12set(APU20_CSBP_AGND_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );		// Vin B
	apu12set(APU4_SDO_CSCP_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );			// Vin C
	apu12set(APU_OPAMP2_GP, APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );			// Vo initial state
//ama
	apu12set(APU10_UP1_VBB_GP, APU12_FV, 12, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	//AEP, changed to 100MA range, spec says type 10MA, 10MA not enough gusto	

	////////////////////////////////////////////
	//	Power up
	////////////////////////////////////////////
//	apu12set(APU16_VDD_GP, APU12_FV, vdd, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );		// VDD
	apu12set(APU21_VREG_SC_GP, APU12_FV, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG
	dpinforce(DP12_RST, "1", VDD_NOM, 0.0, MS_ALL);	// Wake up the part

//	load_serial("1111 0000 0000 0000");			// CP Off
////	load_serial("0110 1000 0010 0000", NoTestMode);// CSB=0 slow - not default condition
//	load_serial("0001 1000 0000 0000");			// clock off, force lock

	cbitclose(C5_APU5_8_9_12_13_14_15_to_PARALLEL_INPUTS_or_1OPAMPC2_GXX,C22_CSXP_to_APU_or_SERVO);	// needed APU for test mode
	cbitopen(C31_AMP_INPUTS_to_CLOSED_LOOP_FEEDBACK_or_SERVO, C39_OPAM_to_NORMAL_or_UNITY_GAIN);
	apu12set(APU6_RESET_OPAP_GP, APU12_FV, vin, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );		// Vin O

	sp100set( SPU0_MTX_UP1_VBB_GP, SP_FV, VBB_NOM, SP_30V, SP_100MA);
	cbitclose(C36_INTEGRATOR_to_1X_or_HI_GAIN);

	////////////////////////////////////////////////////
	// Output VOH DC
	////////////////////////////////////////////////////
//	vin = vdd+0.5;
	vin = 3.3+0.5;

	apu12set(APU_OPAMP1_GP, APU12_FV, vin, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	iout = -0.1; // mA
	apu12set(APU_OPAMP2_GP, APU12_FI, iout, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait (1 MSEC);
	apu12mv(APU_OPAMP2_GP,21,11);
//	groupgetresults(results4,4*NUM_SITES);
groupgetresults(results4,NUM_SITES);
//	msOffsetDataAll( 0-vdd,results4, 4*NUM_SITES );	// Calculate drop from vdd - no, spec is w.r.t. ground
//ama	for(idx=0;	idx<4;	idx++)
		//msLogResultAll(DSIndex++, results4, 4*NUM_SITES, idx, 4 );
	//	msLogResultAll(DSIndex++, results4, NUM_SITES, idx, 1 );
		msLogResultAll(DSIndex++, results4, NUM_SITES);

////
	apu12mi( APU4_SDO_CSCP_GP, APU12_MI_10X, 42 , 11 );
	groupgetresults(results, NUM_SITES);
	msScaleDataAll( 1e3, results, NUM_SITES);	// convert from mA to uA
	msLogResultAll(DSIndex++, results, NUM_SITES);
	if (fastBin()) return( msSiteStat( MS_ALL ) );
	////////////////////////////////////////////////////
	// Output VOL DC
	////////////////////////////////////////////////////
	apu12set(APU_OPAMP2_GP, APU12_FI, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	vin = -0.20;
	apu12set(APU_OPAMP1_GP, APU12_FV, vin, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	iout = 0.1; // mA
	apu12set(APU_OPAMP2_GP, APU12_FI, iout, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait (1 MSEC);
	apu12mv(APU_OPAMP2_GP,21,11);
	groupgetresults(results4,NUM_SITES);
	//for(idx=0;	idx<1;	idx++)
	//	msLogResultAll(DSIndex++, results4, NUM_SITES, idx, 1 );
		msLogResultAll(DSIndex++, results4, NUM_SITES);


	////////////////////////////////////////////////////
	// Output sink DC
	////////////////////////////////////////////////////
//	vin = -0.20;
//	apu12set(APU_OPAMP1_GP, APU12_FV, vin, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	vo=1.5;
	apu12set(APU_OPAMP2_GP, APU12_FV, vo, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );			// Vo all 4
	lwait (1 MSEC);
	apu12mi(APU_OPAMP2_GP,APU12_MI_1X,21, 11.0 );
	groupgetresults(results4,NUM_SITES);
	//for(idx=0;	idx<1;	idx++)
	//	msLogResultAll(DSIndex++, results4, NUM_SITES, idx, 1 );
		msLogResultAll(DSIndex++, results4, NUM_SITES);
	////////////////////////////////////////////////////
	// Output source DC
	////////////////////////////////////////////////////
	apu12set(APU_OPAMP2_GP, APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );			// Vo all 4
	vin = 4.0;
	apu12set(APU_OPAMP1_GP, APU12_FV, vin, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait (1 MSEC);
	apu12mi(APU_OPAMP2_GP,APU12_MI_1X,21, 11.0 );
	groupgetresults(results4,NUM_SITES);
	apu12set(APU_OPAMP2_GP, APU12_STANDBY, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );			// Vo all 4
	//for(idx=0;	idx<1;	idx++)
	//	msLogResultAll(DSIndex++, results4, NUM_SITES, idx, 1 );

		msLogResultAll(DSIndex++, results4, NUM_SITES);
	if(fastBin()) return( msSiteStat( MS_ALL ) );
//==============================
/*	gprclosem(GPM3_UP1_UP9_FLT_OR_SPU0H_SPU26H);	// SPU0H to VBB
	cbitclose(C42_SB_to_NOTHING_or_PGND,C45_SA_SC_to_NOTHING_or_PGND); //Sx to gnd
	cbitclose(C0_APU0_to_DIAG_or_CSAP,C1_APU1_2_3_to_SPI_IN_or_AMPS,C4_APU4_to_SDO_or_CSCP,C6_APU6_to_RESET_or_OPAP,
		C8_APU_1_5_to_CSAM_or_CSAO_also_APU5_to_CSCM_or_CSCO,C10_CSAM_CSCM_to_DGS_or_SERVO,
		C30_P_to_1K_SERIES_R_or_SHORT,C27_APU_3_2_to_CSBM_or_CSBO_also_APU2_to_OPAM_or_OPAO,
		C31_AMP_INPUTS_to_CLOSED_LOOP_FEEDBACK_or_SERVO,C32_CSBM_OPAM_to_DGS_or_SERVO,C33_SERVO_to_100X_or_500X,
		C35_CSBO_OPAO_to_CLOSED_LOOP_or_INTEGRATOR,C38_CSAO_CSCO_to_CLOSED_LOOP_or_INTEGRATOR);	// 

	dpinforce(DP12_RST, "0", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );	// Sleep  
	qmsset		( QMS2_GP, QMS_20V, QMS_400KHZ );

	vcm_s=-1.0;
	vcm=vcm_s;	// except last idx, GP Opamp
	vcm_o=0.3;
	vo=0.3;
	lwait (3 MSEC);	// Let relays settle
	apu12set(APU0_DIAG_CSAP_GP, APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Vo A
	apu12set(APU1_STR_CSAO_CSAM_GP, APU12_FV, vcm_s, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm A
	apu12set(APU20_CSBP_AGND_GP, APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Vo B
	apu12set(APU3_SDI_CSBO_CSBM_GP, APU12_FV, vcm_s, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm B
	apu12set(APU4_SDO_CSCP_GP, APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );			// Vo C
	apu12set(APU5_COAST_CSCO_CSCM_GP, APU12_FV, vcm_s,APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );//Vcm C
	apu12set(APU2_SCK_OPAO_OPAM_GP, APU12_FV, vcm_o, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm O

	////////////////////////////////////////////
	//	Power up
	////////////////////////////////////////////
	apu12set(APU16_VDD_GP, APU12_FV, vdd, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		// VDD
	apu12set(APU21_VREG_SC_GP, APU12_FV, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG
	dpinforce(DP12_RST, "1", VDD_NOM, 0.0, MS_ALL);	// Wake up the part

	load_serial("1111 0000 0000 0000");			// CP Off
//	load_serial("0110 1000 0010 0000", NoTestMode);// CSB=0 slow - not default condition
	load_serial("0001 1000 0000 0000");			// clock off, force lock

	cbitclose(C5_APU5_8_9_12_13_14_15_to_PARALLEL_INPUTS_or_1OPAMPC2_GXX,C22_CSXP_to_APU_or_SERVO);	// needed APU for test mode
	apu12set(APU6_RESET_OPAP_GP, APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Vo O

	sp100set( SPU0_MTX_UP1_VBB_GP, SP_FV, VBB_NOM, SP_30V, SP_100MA);
*/
	cbitopen(C29_P_REFERENCE_to_DGS_or_APU);
	cbitclose(C10_CSAM_CSCM_to_DGS_or_SERVO,C31_AMP_INPUTS_to_CLOSED_LOOP_FEEDBACK_or_SERVO,C32_CSBM_OPAM_to_DGS_or_SERVO,
		C35_CSBO_OPAO_to_CLOSED_LOOP_or_INTEGRATOR,C36_INTEGRATOR_to_1X_or_HI_GAIN,C38_CSAO_CSCO_to_CLOSED_LOOP_or_INTEGRATOR);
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
		// VCM=MIN	Vo=MIN=0.3	VDD=nom=3.3
		////////////////////////////////////////////////////
		vcm_s=-1.0;	//MIN
		vcm_o=0.3;	//MIN
/*		apu12set(APU0_DIAG_CSAP_GP,			APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo A
		apu12set(APU1_STR_CSAO_CSAM_GP,		APU12_FV, vcm_s, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm A
		apu12set(APU20_CSBP_AGND_GP,		APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo B
		apu12set(APU3_SDI_CSBO_CSBM_GP,		APU12_FV, vcm_s, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm B
		apu12set(APU4_SDO_CSCP_GP,			APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo C
		apu12set(APU5_COAST_CSCO_CSCM_GP,	APU12_FV, vcm_s, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm C
*/		apu12set(APU_CSxM_GP,			APU12_FV, vcm_s, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm A,B,C
		apu12set(APU2_SCK_OPAO_OPAM_GP, APU12_FV, vcm_o, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm O
		vo=0.3;		//MIN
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
		// VCM=MIN	Vo=MAX=3.0	VDD=nom=3.3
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
		// VCM=MAX	Vo=MIN=0.3	VDD=nom=3.3
		////////////////////////////////////////////////////
		vcm_s=2.0;	//MAX
		apu12set(APU_CSxM_GP,			APU12_FV, vcm_s, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm A,B,C
		vcm_o=3.0;	//MAX = VDD-0.3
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
		// VCM=MAX	Vo=MAX=3.0	VDD=nom=3.3
		////////////////////////////////////////////////////
		vo=3.0;		//MAX
		apu12set(APU_CSxP_GP,			APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo A,B,C
		apu12set(APU6_RESET_OPAP_GP,	APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo O
		vcm_s=2.0;	//MAX
		apu12set(APU_CSxM_GP,			APU12_FV, vcm_s, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm A,B,C
		vcm_o=3.0;	//MAX = VDD-0.3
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
		// VCM=MIN	Vo=MAX=3.0	VDD=nom=3.3	RinP=1k
		////////////////////////////////////////////////////
		cbitopen(C30_P_to_1K_SERIES_R_or_SHORT);
		vo=3.0;		//MAX
		apu12set(APU_CSxP_GP,			APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo A,B,C
		apu12set(APU6_RESET_OPAP_GP,	APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo O
		vcm_s=-1.0;	//MIN
		apu12set(APU_CSxM_GP,			APU12_FV, vcm_s, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm A,B,C
		vcm_o=0.3;	//MIN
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
		// VCM=MIN	Vo=MAX=3.0	VDD=nom=3.3	RinP=RinM=1k
		////////////////////////////////////////////////////
		cbitclose(C34_M_to_SHORT_or_1K_SERIES_R);
/*		vo=3.0;		//MAX
		apu12set(APU_CSxP_GP,			APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo A,B,C
		apu12set(APU6_RESET_OPAP_GP,	APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo O
		vcm_s=-1.0;	//MIN
		apu12set(APU_CSxM_GP,			APU12_FV, vcm_s, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm A,B,C
		vcm_o=0.3;	//MIN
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
		// VCM=HI	Vo=MIN=0.3	VDD=max=5.5
		////////////////////////////////////////////////////
		cbitopen(C34_M_to_SHORT_or_1K_SERIES_R);
		cbitclose(C30_P_to_1K_SERIES_R_or_SHORT);
		vdd=5.5;
		vo=0.3;		//MIN
		apu12set(APU16_VDD_GP, APU12_FV, vdd, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set(APU_CSxP_GP,			APU12_FV, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo A,B,C
		apu12set(APU6_RESET_OPAP_GP,	APU12_FV, vo_min_OPAO, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	// Vo O
		vcm_s=2.0;	//MAX
		apu12set(APU_CSxM_GP,			APU12_FV, vcm_s, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm A,B,C
		vcm_o=3.0;	//same as MAX at VDD=3.3, don't mix CMRR with PSRR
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
		vdd=3.3;
		apu12set(APU16_VDD_GP, APU12_FV, vdd, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

		if(dlog_all)
			msLogResultAll(DSIndex++, results, NUM_SITES);
		else
		{
			DSIndex++;
		    SetSubTestNumber( SubTestNmbr[DSIndex] );
		}
		FOR_EACH_SITE(site, NUM_SITES)
		{
			cmMAX_out0P3_vdd5[site][idx]=results[site].value;
		}
	}

	////////////////////////////////////////////
	// Calculate performance results
	////////////////////////////////////////////
	for( idx = 0; idx < 4; idx++)  
	{
		if(idx==3)
			vcm=0.3;
		else
			vcm=-1.0;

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
			vcm=2.7;
		else
			vcm=3.0;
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
			vcm=2.7;
		else
			vcm=3.0;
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

	rs=1e5;			// modified SN1 3/13/12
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
			results[site].value=(cmMAX_out0P3[site][idx]-cmMAX_out0P3_vdd5[site][idx]);
			results[site].value=-results[site].value /((5.5-3.3) * atten);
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
		msLogResultAll(DSIndex++, results, NUM_SITES);			// PSRR
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}

	////////////////////////////////////////////
	// Transient settling
	////////////////////////////////////////////
	dpinforce(DP12_RST, "0", vdd, 0.0, MS_ALL );	// Sleep  
	// even with RESET low it gets into an on state, make sure of POR
	apu12set(APU16_VDD_GP, APU12_FV, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
	cbitopen(C0_APU0_to_DIAG_or_CSAP, /*C1_APU1_2_3_to_SPI_IN_or_AMPS,*/ C4_APU4_to_SDO_or_CSCP,
		C5_APU5_8_9_12_13_14_15_to_PARALLEL_INPUTS_or_1OPAMPC2_GXX, 
		C8_APU_1_5_to_CSAM_or_CSAO_also_APU5_to_CSCM_or_CSCO, C10_CSAM_CSCM_to_DGS_or_SERVO,
		 C21_QMS2H_to_CSAO_CSCO_or_CSBO_OPAO);
	if (location==PACKAGETEST)	// until DUT card is like probe
		cbitopen(C20_QMS2H_to_CSAO_CSBO_or_CSCO_OPAO);
	cbitopen(C22_CSXP_to_APU_or_SERVO, C27_APU_3_2_to_CSBM_or_CSBO_also_APU2_to_OPAM_or_OPAO, /*C30_P_to_1K_SERIES_R_or_SHORT,
		C31_AMP_INPUTS_to_CLOSED_LOOP_FEEDBACK_or_SERVO,*/C32_CSBM_OPAM_to_DGS_or_SERVO,C33_SERVO_to_100X_or_500X,
		C35_CSBO_OPAO_to_CLOSED_LOOP_or_INTEGRATOR, C36_INTEGRATOR_to_1X_or_HI_GAIN,
		C38_CSAO_CSCO_to_CLOSED_LOOP_or_INTEGRATOR,	C42_SB_to_NOTHING_or_PGND,C45_SA_SC_to_NOTHING_or_PGND);
	cbitclose(C23_AMP_DPIN_to_P_or_M,/*C30_P_to_1K_SERIES_R_or_SHORT,C31_AMP_INPUTS_to_CLOSED_LOOP_FEEDBACK_or_SERVO,*/ C37_QMS_to_INTEGRATOR_or_AMP_OUT);

	dpinforce(DP15_OPAMPS, "0", 2.0, 1.0, MS_ALL );
	lwait(3 MSEC);
	apu12set(APU16_VDD_GP, APU12_FV, vdd, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );		// VDD
	dpinforce(DP12_RST, "1", vdd, 0.0, MS_ALL );	// Wake up
	qmsset(QMS2_GP, QMS_2V, QMS_4MHZ );
	qmspedestal ( QMS2_GP, QMS_PED_ON, 1.90, QMS_0p9X );
	qmsadcmode(QMS2_GP, QMS_ADC12 );
	if (location==PROBETEST)
	{
		qmsset(QMS0_GP, QMS_2V, QMS_4MHZ );
		qmspedestal ( QMS0_GP, QMS_PED_ON, 1.90, QMS_0p9X );
		qmsadcmode(QMS0_GP, QMS_ADC12 );
	}
//	load_serial("1111 0000 0000 0000");			// CP Off
////	load_serial("0001 1000 0000 0000");			// clock off, force lock

	cbitopen(C30_P_to_1K_SERIES_R_or_SHORT,C31_AMP_INPUTS_to_CLOSED_LOOP_FEEDBACK_or_SERVO);
	dpinperiod(DIVIDER_2MHZ);
//	mcuconnect(MCU_CH8, "GROUP%d", QMS2_GP );
	mcuconnect(MCU_CH8, "GROUP%d GROUP%d", QMS0_GP, QMS2_GP );
	for( idx = 0; idx < 4; idx++)  
	{
		margin=0.04;
		switch (idx)	// measure 4 opamps.  Relay in QMS0 - K21 to do 2 parallel
		{
			case 0:		cbitclose(C18_DPIN15_to_OPAMP_CSC_or_CSB_CSA,C19_DPIN15_to_OPAMP_CSB_or_CSC_CSA);	points=	SENSE_DIFF_PTS/4;	break;
			case 1:		cbitclose(C21_QMS2H_to_CSAO_CSCO_or_CSBO_OPAO);				
							cbitopen(C19_DPIN15_to_OPAMP_CSB_or_CSC_CSA);	break;
			case 2:		cbitclose(C19_DPIN15_to_OPAMP_CSB_or_CSC_CSA,C20_QMS2H_to_CSAO_CSBO_or_CSCO_OPAO);	
							cbitopen(C18_DPIN15_to_OPAMP_CSC_or_CSB_CSA,C21_QMS2H_to_CSAO_CSCO_or_CSBO_OPAO);	break;
			case 3:		cbitclose(C21_QMS2H_to_CSAO_CSCO_or_CSBO_OPAO);										points=	SENSE_DIFF_PTS/2;
							cbitopen(C19_DPIN15_to_OPAMP_CSB_or_CSC_CSA);		break;
		}
		lwait(3 MSEC);

		////////////////////////////////////////////////////
		// Differential input transients settling time
		////////////////////////////////////////////////////
		for( transient = 0; transient < 3; transient++)  
		{

	//		for(samples=0;samples<16;samples++)		// uncomment to loop for averaging on DSO
			{
				switch (transient)
				{
					case 0:	dpinforce(DP15_OPAMPS, "0", 2.0, 1.0, MS_ALL );	lwait(100);	mcurun( SENSE_DIFF_SEQ, "Diff rise", 1 );	break;
					case 1:	dpinforce(DP15_OPAMPS, "1", 2.0, 1.0, MS_ALL );	lwait(100);	mcurun( SENSE_DIFF_SEQ, "Diff fall", 1 );	break;
					case 2:	dpinforce(DP15_OPAMPS, "1", 5.0, 1.0, MS_ALL );	lwait(100);	mcurun(SENSE_DIFF_SEQ, "Diff recovery", 1 );break;
				}
			}

			if ((location==PROBETEST)&& (idx<2))
				namearray( DIFF_OUT, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );
			else
				namearray( DIFF_OUT, NAMEARRAY_QMS_DSP, QMS2_GP, 1 );
			if(which_plots[SENSE_PLOTS])
			{
				dsp_dsptohost(DIFF_OUT, DIFF_OUT, 1, points);
				sprintf	( buff, "Diff %s %sO", trans[transient], amp[idx]);
				plotsettitles( DIFF_OUT, buff, "Time" , "V" );
				plotoverlay(DIFF_OUT, SHOW_OVERLAY);
			}

	//		dspaverage(DIFF_OUT, 1, 5);					// Don't need this for 4910: settling is defined as within 40 mV
	//		groupgetresults(initial_value, NUM_SITES);

			dspaverage(DIFF_OUT, points-10, points );
			groupgetresults(Final_value, NUM_SITES);

			FOR_EACH_SITE(site, NUM_SITES)
			{
				accum[site].value1 = Final_value[site].value + margin ;	//(0.02*(initial_value[site].value - Final_value[site].value) ;
			}
			groupsetaccumulator(accum, NUM_SITES);

			dspwhereat(DIFF_OUT,points, 1,  USE_ACCUM );	// last time into the window from above
			groupgetresults(index2, NUM_SITES);
			FOR_EACH_SITE(site, NUM_SITES)
			{
				if(index2[site].value==FLT_MAX)
				{
					index2[site].value = 0.0;
				}
				accum[site].value1 = Final_value[site].value - margin ;	//(0.02*(initial_value[site].value - Final_value[site].value) ;
			}
			groupsetaccumulator(accum, NUM_SITES);

			dspwhereat(DIFF_OUT,points, 1,  USE_ACCUM );	// last time into the window from below
			groupgetresults(index1, NUM_SITES);
			FOR_EACH_SITE(site, NUM_SITES)
			{
				if(index1[site].value==FLT_MAX)
				{
					index1[site].value = 0.0;
				}
				index1[site].value = max(index1[site].value,index2[site].value);	// whichever was last
			}
			msScaleDataAll( 1E6/FREQ_10MHZ, index1, NUM_SITES);		// samples to microseconds
			msOffsetDataAll(-start, index1, NUM_SITES);				//	when input stepped
			msLogResultAll(DSIndex++, index1, NUM_SITES);			// Differential rising
			if(fastBin()) return( msSiteStat( MS_ALL ) );
		}	// end transient (diff rise, fall, recovery)

		////////////////////////////////////////////////////
		// Slew rates
		////////////////////////////////////////////////////
		for(csb=1; csb>-1;	csb--)
		{
			if(csb==0)
			{
				dpinperiod(50);	// 
//				load_serial("0110 1000 0010 0000", NoTestMode);// CSB=0 slow - not default condition
				dpinperiod(DIVIDER_2MHZ);
			}
			for( transient = 0; transient < 2; transient++)  // rise, fall
			{
				if((csb==0) && (idx==3))
					goto noCSBopamp;	// skip CSB=0 last time, it has no effect on uncommitted opamp
		//		for(samples=0;samples<16;samples++)		// uncomment to loop for averaging on DSO
				{
					switch (transient)
					{
						case 0:	dpinforce(DP15_OPAMPS, "0", 4.0, 0.0, MS_ALL );	lwait(100);	mcurun( SENSE_DIFF_SEQ, "Slew rise", 1 );		break;
						case 1:	dpinforce(DP15_OPAMPS, "1", 4.0, 0.0, MS_ALL );	lwait(100);	mcurun( SENSE_DIFF_SEQ, "Slew fall", 1 );		break;
					}
				}

				if ((location==PROBETEST)&& (idx<2))
					namearray( DIFF_OUT, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );
				else
					namearray( DIFF_OUT, NAMEARRAY_QMS_DSP, QMS2_GP, 1 );
				if(which_plots[SENSE_PLOTS])
				{
					dsp_dsptohost(DIFF_OUT, DIFF_OUT, 1, points);
					sprintf	( buff, "Slew %s %sO CSB=%d", trans[transient], amp[idx], csb);
					plotsettitles( DIFF_OUT, buff, "Time" , "V" );
					plotoverlay(DIFF_OUT, SHOW_OVERLAY);
				}

				dspaverage(DIFF_OUT, 1, 5);	
				groupgetresults(initial_value, NUM_SITES);

				dspaverage(DIFF_OUT, points-10, points );
				groupgetresults(Final_value, NUM_SITES);

				FOR_EACH_SITE(site, NUM_SITES)
				{
//					ten_pct=0.10*(Final_value[site].value-initial_value[site].value);
					twenty_pct=0.20*(Final_value[site].value-initial_value[site].value);	// 20% is cleaner slew rate, ref DK/TR emails Apr'12
					switch (transient)
					{
						case 0:	accum[site].value1 = initial_value[site].value + twenty_pct;	accum[site].value2 = Final_value[site].value - twenty_pct;	break;
						case 1:	accum[site].value1 = Final_value[site].value - twenty_pct;		accum[site].value2 = initial_value[site].value + twenty_pct;	break;
					}
				}
				groupsetaccumulator(accum, NUM_SITES);
				if (transient==0)
					dsprisetime(DIFF_OUT,1, points,  USE_ACCUM , USE_ACCUM );
				else
					dspfalltime(DIFF_OUT,1, points,  USE_ACCUM , USE_ACCUM );
				groupgetresults(index1, NUM_SITES);
				msScaleDataAll( 1E6, index1, NUM_SITES);		// microseconds
				FOR_EACH_SITE(site, NUM_SITES)
				{
					if(index1[site].value==FLT_MAX)
					{
						index1[site].value = 1E-7;
					}
					index1[site].value= 3.0 * twenty_pct / index1[site].value;
				}
				msLogResultAll(DSIndex++, index1, NUM_SITES);			// slew rate
				if(fastBin()) return( msSiteStat( MS_ALL ) );

				if (transient==0)
				{
					FOR_EACH_SITE(site, NUM_SITES)
					{
						if(csb==1)
							value[site] = index1[site].value;
						else
							index1[site].value = value[site] - index1[site].value;
					}
					if (csb==0)
					{
						msLogResultAll(DSIndex++, index1, NUM_SITES);			// CSB changes rising slew rate
						if(fastBin()) return( msSiteStat( MS_ALL ) );
					}
				}

noCSBopamp:;	// skip CSB=0 last time, it has no effect on uncommitted opamp
			}	// end transient (Slew rise, fall)
		}	// end csb
		if(fastBin()) return( msSiteStat( MS_ALL ) );

//		DSIndex++;
//	    SetSubTestNumber( SubTestNmbr[DSIndex] );
		dpinperiod(50);	// 
//		load_serial("0111 1000 0010 0000", NoTestMode);// CSB=1 default condition
		dpinperiod(DIVIDER_2MHZ);
	}	// end for(idx...
	
	////////////////////////////////////////////////////
	// Common Mode recovery transient
	////////////////////////////////////////////////////
	apu12set(APU6_RESET_OPAP_GP, APU12_STANDBY, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	cbitclose(C0_APU0_to_DIAG_or_CSAP,C4_APU4_to_SDO_or_CSCP,
		C5_APU5_8_9_12_13_14_15_to_PARALLEL_INPUTS_or_1OPAMPC2_GXX,
		C10_CSAM_CSCM_to_DGS_or_SERVO,C24_AMP_DPIN_to_K23_or_2X_BUFFER,
		C25_APU_to_M_or_2X_BUFFER,C26_2X_BUFFER_OUT_to_OPEN_or_AMPS,C28_20X_DIVIDER_to_P_or_BYPASSED,
		C29_P_REFERENCE_to_DGS_or_APU,C32_CSBM_OPAM_to_DGS_or_SERVO,C34_M_to_SHORT_or_1K_SERIES_R);
	if (location==PROBETEST) cbitclose(C20_QMS2H_to_CSAO_CSBO_or_CSCO_OPAO);	

	apu12set( APU_OPAMP2_GP, APU12_FV, 2.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set(APU_OPAMP1_GP, APU12_FV, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	margin=0.10;
	points=	SENSE_DIFF_PTS/2;
	for( idx = 0; idx < 4; idx++)  
	{
		switch (idx)	// measure 4 opamps.  Relay in QMS0 - K21 to do 2 parallel
		{
			case 0:		cbitclose(C18_DPIN15_to_OPAMP_CSC_or_CSB_CSA,C19_DPIN15_to_OPAMP_CSB_or_CSC_CSA);
							if (location==PACKAGETEST) cbitopen(C20_QMS2H_to_CSAO_CSBO_or_CSCO_OPAO);	
							cbitopen(C21_QMS2H_to_CSAO_CSCO_or_CSBO_OPAO);	break;
			case 1:		cbitclose(C21_QMS2H_to_CSAO_CSCO_or_CSBO_OPAO);				
							cbitopen(C19_DPIN15_to_OPAMP_CSB_or_CSC_CSA);	break;
			case 2:		cbitclose(C19_DPIN15_to_OPAMP_CSB_or_CSC_CSA,C20_QMS2H_to_CSAO_CSBO_or_CSCO_OPAO);	
							cbitopen(C18_DPIN15_to_OPAMP_CSC_or_CSB_CSA,C21_QMS2H_to_CSAO_CSCO_or_CSBO_OPAO);	break;
			case 3:		cbitclose(C21_QMS2H_to_CSAO_CSCO_or_CSBO_OPAO);
							cbitopen(C19_DPIN15_to_OPAMP_CSB_or_CSC_CSA);		break;
		}
		lwait(3 MSEC);
//			for(samples=0;samples<16;samples++)		// uncomment to loop for averaging on DSO
		{
			dpinforce(DP15_OPAMPS, "0", 2.5, 0.0, MS_ALL );	
			lwait(100);	
			mcurun( SENSE_DIFF_SEQ, "CM recovery", 1 );
		}

				if ((location==PROBETEST)&& (idx<2))
					namearray( DIFF_OUT, NAMEARRAY_QMS_DSP, QMS0_GP, 1 );
				else
					namearray( DIFF_OUT, NAMEARRAY_QMS_DSP, QMS2_GP, 1 );
		if(which_plots[SENSE_PLOTS])
		{
			dsp_dsptohost(DIFF_OUT, DIFF_OUT, 1, points);
			sprintf	( buff, "CM Recovery %sO", amp[idx]);
			plotsettitles( DIFF_OUT, buff, "Time" , "V" );
			plotoverlay(DIFF_OUT, SHOW_OVERLAY);
		}

		dspaverage(DIFF_OUT, points-10, points );
		groupgetresults(Final_value, NUM_SITES);

		FOR_EACH_SITE(site, NUM_SITES)
		{
			accum[site].value1 = Final_value[site].value + margin ;
		}
		groupsetaccumulator(accum, NUM_SITES);

		dspwhereat(DIFF_OUT,points, 1,  USE_ACCUM );	// last time into the window from above
		groupgetresults(index2, NUM_SITES);
		FOR_EACH_SITE(site, NUM_SITES)
		{
			if(index2[site].value==FLT_MAX)
			{
				index2[site].value = 0.0;
			}
			accum[site].value1 = Final_value[site].value - margin ;
		}
		groupsetaccumulator(accum, NUM_SITES);

		dspwhereat(DIFF_OUT,points, 1,  USE_ACCUM );	// last time into the window from below
		groupgetresults(index1, NUM_SITES);
		FOR_EACH_SITE(site, NUM_SITES)
		{
			if(index1[site].value==FLT_MAX)
			{
				index1[site].value = 0.0;
			}
			index1[site].value = max(index1[site].value,index2[site].value);	// whichever was last
		}
		msScaleDataAll( 1E6/FREQ_10MHZ, index1, NUM_SITES);		// samples to microseconds
		msOffsetDataAll(-start, index1, NUM_SITES);					//	when input stepped
		msLogResultAll(DSIndex++, index1, NUM_SITES);			// CM Overload recovery
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}	// end for(idx...




//cleanup:
	apu12set(APU16_VDD_GP,			APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );		// VDD
	mcuconnect	( MCU_CHLOFF, "ALL");
	cbitopen(C36_INTEGRATOR_to_1X_or_HI_GAIN);
	lwait (3 MSEC);
	dpinforce(DP12_RST, "-", DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, MS_ALL );	// Sleep  
	dpinforce(DP15_OPAMPS, "-", 5.0, 1.0, MS_ALL );

	apu12set(APU0_DIAG_CSAP_GP,		APU12_OFF, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Vo A
	apu12set(APU1_STR_CSAO_CSAM_GP, APU12_OFF, vcm, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm A
	apu12set(APU20_CSBP_AGND_GP,	APU12_OFF, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Vo B
	apu12set(APU3_SDI_CSBO_CSBM_GP, APU12_OFF, vcm, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm B
	apu12set(APU4_SDO_CSCP_GP,		APU12_OFF, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );			// Vo C
	apu12set(APU5_COAST_CSCO_CSCM_GP,APU12_OFF, vcm, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm C
	apu12set(APU6_RESET_OPAP_GP,	APU12_OFF, vo, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// Vo O
	apu12set(APU2_SCK_OPAO_OPAM_GP, APU12_OFF, vcm, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );	//Vcm O

	apu12set(APU16_VDD_GP,			APU12_OFF, 0.0, APU12_3p6V, APU12_100MA, APU12_PIN_TO_VI );		// VDD
	apu12set(APU21_VREG_SC_GP,		APU12_OFF, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );	// VREG
	sp100set( SPU0_MTX_UP1_VBB_GP, SP_OFF, VBB_NOM, SP_30V, SP_100MA);

	gpropenm(
				GPM3_UP1_UP9_FLT_OR_SPU0H_SPU26H,
				GPM19_UP5_UP13_FLT_OR_SPU8H_SPU36H
			);	// SPU0H to VBB
	cbitopen(C24_AMP_DPIN_to_K23_or_2X_BUFFER,
		C25_APU_to_M_or_2X_BUFFER,C26_2X_BUFFER_OUT_to_OPEN_or_AMPS,C28_20X_DIVIDER_to_P_or_BYPASSED,
		C34_M_to_SHORT_or_1K_SERIES_R,C18_DPIN15_to_OPAMP_CSC_or_CSB_CSA,
		C19_DPIN15_to_OPAMP_CSB_or_CSC_CSA,C21_QMS2H_to_CSAO_CSCO_or_CSBO_OPAO,
		C23_AMP_DPIN_to_P_or_M,C29_P_REFERENCE_to_DGS_or_APU,C36_INTEGRATOR_to_1X_or_HI_GAIN,
		C37_QMS_to_INTEGRATOR_or_AMP_OUT);
	cbitopen(C0_APU0_to_DIAG_or_CSAP,C1_APU1_2_3_to_SPI_IN_or_AMPS,C4_APU4_to_SDO_or_CSCP,
		C5_APU5_8_9_12_13_14_15_to_PARALLEL_INPUTS_or_1OPAMPC2_GXX,C6_APU6_to_RESET_or_OPAP,
		C8_APU_1_5_to_CSAM_or_CSAO_also_APU5_to_CSCM_or_CSCO,C10_CSAM_CSCM_to_DGS_or_SERVO,
		C20_QMS2H_to_CSAO_CSBO_or_CSCO_OPAO,C21_QMS2H_to_CSAO_CSCO_or_CSBO_OPAO);
	cbitopen(C22_CSXP_to_APU_or_SERVO,C30_P_to_1K_SERIES_R_or_SHORT,C27_APU_3_2_to_CSBM_or_CSBO_also_APU2_to_OPAM_or_OPAO,
		C31_AMP_INPUTS_to_CLOSED_LOOP_FEEDBACK_or_SERVO,C32_CSBM_OPAM_to_DGS_or_SERVO,C33_SERVO_to_100X_or_500X,
		C35_CSBO_OPAO_to_CLOSED_LOOP_or_INTEGRATOR,C36_INTEGRATOR_to_1X_or_HI_GAIN,
		C38_CSAO_CSCO_to_CLOSED_LOOP_or_INTEGRATOR,	C42_SB_to_NOTHING_or_PGND,C45_SA_SC_to_NOTHING_or_PGND);

	qmsset(QMS0_GP, QMS_OFF, QMS_400KHZ );
	qmsset(QMS2_GP, QMS_OFF, QMS_400KHZ );
	qmsadcmode(QMS0_GP, QMS_ADC_OFF );
	qmsadcmode(QMS2_GP, QMS_ADC_OFF );
	qmspedestal ( QMS0_GP, QMS_PED_OFF, 0.0, QMS_0p9X );
	qmspedestal ( QMS2_GP, QMS_PED_OFF, 0.0, QMS_0p9X );

	mcuconnect(MCU_CHLOFF , "GROUP%d", QMS2_GP );

    return( msSiteStat( MS_ALL ) ); // Return w/status

} // END_ETS_PRGFLOW_FUNC CSense

