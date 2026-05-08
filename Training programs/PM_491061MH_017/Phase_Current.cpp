#include	"includes.h"

// Test Function: Phase_Current
ETS_PRGFLOW_FUNC Phase_Current( int DSIndex, LPCTSTR TestLabel )
{
	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );

//	if( location == PROBETEST && probe_pass == POSTBAKE )
//		return		( msSiteStat( MS_ALL ) );
//
//	int //i,
//		dss_divider,
//		phase,
//		site;
//
//	if( stop_on_break )
//		lwait( 1 );
//
//	RESULTS_STR result[NUM_SITES],
//				results2[2*NUM_SITES],
//				results_VREG[NUM_SITES],
//				results_LSSx[3*NUM_SITES],
//				max_load_voltage[NUM_SITES];
//
//	double	vphase,
//			vboot	= VBB_MIN*2+0.2,				// 0.2V forward bias boot diodes won't conduct even if they're on
//			vbb		= VBB_MIN,	// 5.5,
//			vdrain	= vbb,
//			vreg	= 8.0,			
//			GLeffect,
//			iC_vlowV[3][NUM_SITES],
//			iS_vlowV[3][NUM_SITES],
//			iC_lowV[3][NUM_SITES],
//			iS_lowV[3][NUM_SITES],
//			iC_hiV[3][NUM_SITES],
//			iS_hiV[3][NUM_SITES],
//			iC_lowV_GH[3][NUM_SITES],
//			iS_lowV_GH[3][NUM_SITES],
//			iC_hiV_GH[3][NUM_SITES],
//			iC_GHeffect[3][NUM_SITES],
//			iS_GHeffect[3][NUM_SITES],
//			i_minSx[NUM_SITES],
//			i_maxSx[NUM_SITES],
//			i_minCx[NUM_SITES],
//			i_maxCx[NUM_SITES],
//			i_minSx_GH[NUM_SITES],
//			i_maxSx_GH[NUM_SITES],
//			i_minCx_GH[NUM_SITES],
//			i_maxCx_GH[NUM_SITES],
//			i_minCx_GHeffect[NUM_SITES],
//			i_maxCx_GHeffect[NUM_SITES],
//			i_minSx_GHeffect[NUM_SITES],
//			i_maxSx_GHeffect[NUM_SITES],
//			i_minSx_hiV[NUM_SITES],
//			i_maxSx_hiV[NUM_SITES],
//			i_minCx_hiV[NUM_SITES],
//			i_maxCx_hiV[NUM_SITES],
//			i_minGLeffect[NUM_SITES],
//			i_maxGLeffect[NUM_SITES],
//			isa_vreg11[NUM_SITES], ica_vreg11[NUM_SITES];
//
//	FOR_EACH_SITE(site)
//	{
//		i_minSx[site] = 999.9;
//		i_maxSx[site] = -999.9;
//		i_minCx[site] = 999.9;
//		i_maxCx[site] = -999.9;
//		i_minCx_GHeffect[site] = 999.9;
//		i_maxCx_GHeffect[site] = -999.9;
//		i_minSx_GHeffect[site] = 999.9;
//		i_maxSx_GHeffect[site] = -999.9;
//		i_minGLeffect[site] =  999.9;
//		i_maxGLeffect[site] = -999.9;
//	}
//
//	if( /*(temperature == HOT && location == PACKAGETEST) ||*/ GetUserSwitch(CLEAR_EEPROM) ) // default VREG may be set for 8v or 11v; we don't know
//		return msSiteStat( MS_ALL );
//
//	cbitopen( C57_SxtoPGND );					//Sx float
//	gprclosem(	GPM_MPUtoGNDorDIFF_GP,		// float MPU88
//				GPM_UP4_SPU_GP,
//				GPM_HCM15toH_onlyorH_and_L_GP);			
//	gprclosek(	GPK_SPU2toGNDorDIFF_GP);		// float SPU2
//
//	cbitclose(	C7_2p2UFtoBLEEDERorVBB,		// 2.2 uf cap on VBB, VREG
//				C11_2p2UFtoBLEEDERorVREG );
//
//	maton(MTX_SPU0H_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );	//connect SPU0H to MTX3\MPUL to connect to Sx Pin (ground referenced)
//	maton(MTX_SPU2L_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );	//connect SPU2L to MTX3\MPUL to connect to Sx Pin (reference for SPU2 on Cx)
//	maton(MTX_SPU2H_GP,MTX2_MPU88A_H_HCM_GP, FALSE );		//connect SPU2H to MTX2\MPUH to connect to Cx Pin (floated on Sx)
//	apu12set(APU3_IG_GHA_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	dpinforce( DP1_STRN, "1",3.3, 0.0, MS_ALL );			//per GA 11/30/17 hold STRn hi through power-up before test mode, prevent false frame
//	lwait(3 MSEC );	// for CBIT relays
//	sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, 12.0, SP_100V, SP_100MA);	
//	lwait(1 MSEC );
//
//	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_5MHZ));
//	dpinperiod( dss_divider );
//	Test_Mode_Key();	// unlock the test mode registers
//	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ));
//	dpinperiod( dss_divider );
//
//	serialIO->write( MASK, MASK_ALL, CUSTOMER_WRITE );	//Mask all Faults
//	serialIO->write( MASK_0, MASK_ALL, CUSTOMER_WRITE );
//	serialIO->write( CONFIG_23, BRS, CUSTOMER_WRITE );		// not VRG so VREG=8V instead of default 11V with VRG=1
//	serialIO->write( CONFIG_22, (__int16)0x000, CUSTOMER_WRITE );		// ESF off
//	serialIO->write( CONFIG_0, BOOT_MANAGE_OFF, CUSTOMER_WRITE );		// DBM
//	serialIO->run();
//
//	apu12set(APU23_VREG_GP, APU12_FV, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
//	lwait( 1 MS );
//
//	serialIO->write( TM_R2, CP_ALL_OFF, TEST_WRITE );	// pumpreg off
// // serialIO->write( TM_R27, DIS_BOOT, TEST_WRITE );	// boot diodes off - this was also screwing up TOCP
//	serialIO->run();
//
//	dpinforce( DP8_LIN_EN_HA, "1",3.3, 0.0, MS_ALL );			//EN
//	for (phase = GATEA; phase < NUM_PHASES; phase++)	// SA, SB, SC
//	{
//		hcmuxon( MPU_HCM1_GP, hcmuxSel[phase], HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// CA, CB, or CC
//		hcmuxon( MPU_HCM3_GP, hcmuxSel[phase], HCMUX_RESET_ON, HCMUX_WAIT_ON );		// SA, SB, or SC
//
//		////////////////////////////////
//		// Abs Max lowest voltages
//		////////////////////////////////
//		vbb		= VBB_MIN;
//		sp100setcapload(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA,2);	
//		vreg	= 8.0;
//		apu12set(APU23_VREG_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//		vphase	= -5.0;
//		sp100set(SPU0_MTX_VBRG_UP1_CA_GP,SP_FV, vphase, SP_30V, SP_1MA );	// Sx
//		vboot	= (vphase*-1)+(vreg*1.2);	//needs to be >= Vreg (remember this is floating on SX so its -5V from the setpoint
//		sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, vboot, SP_30V, SP_1MA );	// Cx
//		lwait(2 MSEC);
//
//		sp100mi(SPU_MTX_GP, SP_MV_1X, SP_MI_1X, 42, 5.0 );
//		groupgetresults(results2,2*NUM_SITES);
//		msScaleDataAll(1E3, results2, 2*NUM_SITES );	// mA to uA
//		msLogResultAll( DSIndex++, results2, 2*NUM_SITES, 1, 2 );	// Cx 7.5V
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//		FOR_EACH_SITE(site)
//		{
//			iC_vlowV[phase][site]= results2[2*site+1].value;
//			iS_vlowV[phase][site]= results2[2*site].value - iC_vlowV[phase][site] - vphase/10;	// series connection, 10 meg to gnd
//			msLogResult( site, DSIndex, iS_vlowV[phase][site] );	// Sx -5V
//		}
//		DSIndex++;	// iS_vlowV
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//
//		vphase	= 0.0;
//		sp100set(SPU0_MTX_VBRG_UP1_CA_GP,SP_FV, vphase, SP_30V, SP_1MA );	// Sx
//		vboot	= vreg*1.2;
//		sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, vboot, SP_30V, SP_1MA );	// Cx
//
//		///////////
//		// GHx on \ TOCP
//		///////////
//		serialIO->write( CONFIG_21, glxSelH[phase], CUSTOMER_WRITE );
//	 //	serialIO->write( TM_R4, TM_TOCP_75US, TEST_WRITE );	// TOCP ON
//		serialIO->run();
//
//		lwait(1 MSEC);
//		vphase	= vbb;
//		sp100set(SPU0_MTX_VBRG_UP1_CA_GP,SP_FV, vphase, SP_30V, SP_1MA );	// Sx
//		vboot	= vreg*0.5;	//negative current
//		sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, vboot, SP_30V, SP_1MA );	// Cx
//		lwait(2 MSEC);
//
//		sp100mi(SPU_MTX_GP, SP_MV_1X, SP_MI_1X, 42, 5.0 );
//		groupgetresults(results2,2*NUM_SITES);
//		msScaleDataAll(1E3, results2, 2*NUM_SITES );	// mA to uA
//		msLogResultAll( DSIndex++, results2, 2*NUM_SITES, 1, 2 );	// Cx
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//		FOR_EACH_SITE(site)
//		{
//			iC_lowV_GH[phase][site]= results2[2*site+1].value;
//			iS_lowV_GH[phase][site]= results2[2*site].value - iC_lowV_GH[phase][site] - vphase/10;// series connection, 10 meg to gnd
//			msLogResult( site, DSIndex, iS_lowV_GH[phase][site] );								// ISx_0V GH
//
//		}
//		DSIndex++;
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//		vboot	= vreg*0.75;	//help CP to recover after TOCP
//		sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, vboot, SP_30V, SP_1MA );	// Cx
//		lwait(2 MSEC);
//
//		//force the max load condition of 250kOhms, see if its above UV level
//		//5.5V is just above UV spec, 
//		//250kOhms, give 22uA
//		//300kOhms, 18.3uA
//		//400kOhms, 13.8uA
//		//500kOhms, 11uA
//		sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_FI, -0.0183, SP_30V, SP_1MA );	// Cx
//		lwait(8 MSEC);
//
//
//		sp100mv( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 42, 5 );
//		groupgetresults(max_load_voltage,NUM_SITES);
//		msLogResultAll( DSIndex++, max_load_voltage);	// Cx
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//		
//		serialIO->write( CONFIG_21, (__int16)0x000, CUSTOMER_WRITE );	// GHx off
//		serialIO->write( TM_R4, (__int16)0x000, TEST_WRITE );			// TOCP normal
//		serialIO->run();
//
//		////////////////////////////////
//		// 7V
//		////////////////////////////////
//		vbb		= 7.0;
//		sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA);	
//		vreg	= 8.0;	
//		apu12set(APU23_VREG_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//		vphase	= 0.0;
//		sp100set(SPU0_MTX_VBRG_UP1_CA_GP,SP_FV, vphase, SP_30V, SP_1MA );	// Sx
//		vboot	= vreg*1.2;
//		sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, vboot, SP_30V, SP_1MA );	// Cx
//		lwait(2 MSEC);
//
//		sp100mi(SPU_MTX_GP, SP_MV_1X, SP_MI_1X, 42, 5.0 );
//		groupgetresults(results2,2*NUM_SITES);
//		msScaleDataAll(1E3, results2, 2*NUM_SITES );	// mA to uA
//		msLogResultAll( DSIndex++, results2, 2*NUM_SITES, 1, 2 );	// Cx 7.5V
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//		FOR_EACH_SITE(site)
//		{
//			msLogResult( site, DSIndex, results2[2*site].value - results2[2*site+1].value );
//		}
//		DSIndex++;	// iS_vlowV
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//		///////////
//		// GHx on \ TOCP
//		///////////
//		serialIO->write( CONFIG_21, glxSelH[phase], CUSTOMER_WRITE );
//		serialIO->run();
//
//		lwait(1 MSEC);
//		vphase	= vbb;
//		sp100set(SPU0_MTX_VBRG_UP1_CA_GP,SP_FV, vphase, SP_30V, SP_1MA );	// Sx
//		vboot	= vreg*0.5;	//point where we get negative current
//		sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, vboot, SP_30V, SP_1MA );	// Cx
//		lwait(2 MSEC);
//
//		sp100mi(SPU_MTX_GP, SP_MV_1X, SP_MI_1X, 42, 5.0 );
//		groupgetresults(results2,2*NUM_SITES);
//		msScaleDataAll(1E3, results2, 2*NUM_SITES );	// mA to uA
//		msLogResultAll( DSIndex++, results2, 2*NUM_SITES, 1, 2 );	// Cx
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//		FOR_EACH_SITE(site)
//		{
//			msLogResult( site, DSIndex, results2[2*site].value - results2[2*site+1].value );								// ISx_0V GH
//		}
//		DSIndex++;
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//		vboot	= vreg*0.75;	//help CP to recover after TOCP
//		sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, vboot, SP_30V, SP_1MA );	// Cx
//		lwait(2 MSEC);
//
//		//force the max load condition of 250kOhms, see if its above UV level
//		//5.5V is just above UV spec, 250kOhms, give 22uA
//		//300kOhms, 18.3uA
//		//400kOhms, 13.8uA
//		//500kOhms, 11uA
//		sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_FI, -0.0183, SP_30V, SP_1MA );	// Cx
//		lwait(8 MSEC);
//
//
//		sp100mv( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 42, 5 );
//		groupgetresults(max_load_voltage,NUM_SITES);
//		msLogResultAll( DSIndex++, max_load_voltage);	// Cx
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//		serialIO->write( CONFIG_21, (__int16)0x000, CUSTOMER_WRITE );	// GHx off
//		serialIO->run();
//
//		//////////////
//		// vbb 12V vreg 8
//		//////////////
//
//
//		vphase	= 0.0;
//		sp100setcapload(SPU0_MTX_VBRG_UP1_CA_GP,SP_FV, vphase, SP_30V, SP_1MA ,1.0);	// Sx
//		vbb = 12.0;
//		sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA);	
//		vreg=8.0;
//		apu12setcapload(APU23_VREG_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, 1.0 , APU12_PIN_TO_VI );
//		vboot	= vreg*1.2;
//		sp100setcapload(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, vboot, SP_30V, SP_1MA, 1.0 );	// Cx
//		lwait(2 MSEC);
//		sp100mi(SPU_MTX_GP, SP_MV_1X, SP_MI_1X, 84, 5.5 );
//		groupgetresults(results2,2*NUM_SITES);
//		msScaleDataAll(1E3, results2, 2*NUM_SITES );	// mA to uA
//		msLogResultAll( DSIndex++, results2, 2*NUM_SITES, 1, 2 );	// Cx
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//		FOR_EACH_SITE(site)
//		{
//			iC_lowV[phase][site]= results2[2*site+1].value;
//			iS_lowV[phase][site]= results2[2*site].value - iC_lowV[phase][site] - vphase/10;// series connection, 10 meg to gnd
//			msLogResult( site, DSIndex, iS_lowV[phase][site] );								// ISx_0V
//			msLogResult( site, DSIndex+1, (iS_lowV[phase][site] + iC_lowV[phase][site]) );	// net_x_12V
//
//			// calculate min & max among 3
//			if (i_minSx[site] > iS_lowV[phase][site])
//				i_minSx[site] = iS_lowV[phase][site];
//			if (i_maxSx[site] < iS_lowV[phase][site])
//				i_maxSx[site] = iS_lowV[phase][site];
//			if (i_minCx[site] > iC_lowV[phase][site])
//				i_minCx[site] = iC_lowV[phase][site];
//			if (i_maxCx[site] < iC_lowV[phase][site])
//				i_maxCx[site] = iC_lowV[phase][site];
//
//			if (phase == GATEC)
//			{
//				msLogResult( site, DSIndex+2,	(i_maxCx[site]-i_minCx[site]) );		// Cx 12V range
//				msLogResult( site, DSIndex+3,	(i_maxSx[site]-i_minSx[site]) );		// Sx 0V range
//			}
//		}
//		DSIndex+=2;	// iSx_0V, net_12V
//		if (phase == GATEC)
//		{
//			DSIndex+=2;			//ranges
//			if(fastBin()) return( msSiteStat( MS_ALL ) );
//		}
//		SetSubTestNumber( SubTestNmbr[DSIndex] );
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//		///////////
//		// GHx on / TOCP
//		///////////
//		serialIO->write( CONFIG_21, glxSelH[phase], CUSTOMER_WRITE );
//		serialIO->write( TM_R4, 0x200, TEST_WRITE );	// TOCP
//		serialIO->run();
//
//		// But 49105 is acting up: weak TOCP at low VBB, and a VREG sensitivity in this condition.
//		// So, reverting to conventional bias	3/27/18
//		vphase	= vbb;
//		sp100set(SPU0_MTX_VBRG_UP1_CA_GP,SP_FV, vphase, SP_30V, SP_1MA );	// Sx
//		vboot	= vreg*0.8;
//		sp100setcapload(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, vboot, SP_30V, SP_1MA , 1.0 );	// Cx
//		lwait(3 MSEC);
//
//		sp100mi(SPU_MTX_GP, SP_MV_1X, SP_MI_1X, 84, 5.5 );
//		groupgetresults(results2,2*NUM_SITES);
//		msScaleDataAll(1E3, results2, 2*NUM_SITES );	// mA to uA
//		msLogResultAll( DSIndex++, results2, 2*NUM_SITES, 1, 2 );	// Cx
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//		FOR_EACH_SITE(site)
//		{
//			Tocp[site][phase] = results2[2*site+1].value*-1;
//
//
//			iC_lowV_GH[phase][site]= results2[2*site+1].value;
//			iS_lowV_GH[phase][site]= results2[2*site].value - iC_lowV_GH[phase][site] - vphase/10;// series connection, 10 meg to gnd
//			msLogResult( site, DSIndex, iS_lowV_GH[phase][site] );								// ISx_0V GH
//			if(fastBin()) return( msSiteStat( MS_ALL ) );
//			msLogResult( site, DSIndex+1, (iS_lowV_GH[phase][site] + iC_lowV_GH[phase][site]) );	// net_x_12V GH
//			if(fastBin()) return( msSiteStat( MS_ALL ) );
//			iC_GHeffect[phase][site] =iC_lowV_GH[phase][site]-iC_lowV[phase][site];
//			iS_GHeffect[phase][site] =iS_lowV_GH[phase][site]-iS_lowV[phase][site];
//
//			msLogResult( site, DSIndex+2, iC_GHeffect[phase][site]);		// ICx GH effect
//			if(fastBin()) return( msSiteStat( MS_ALL ) );
//			msLogResult( site, DSIndex+3, iS_GHeffect[phase][site]);		// ISx GH effect
//			if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//			// calculate min & max among 3
//			if (i_minSx_GH[site] > iS_lowV_GH[phase][site])
//				i_minSx_GH[site] = iS_lowV_GH[phase][site];
//			if (i_maxSx_GH[site] < iS_lowV_GH[phase][site])
//				i_maxSx_GH[site] = iS_lowV_GH[phase][site];
//			if (i_minCx_GH[site] > iC_lowV_GH[phase][site])
//				i_minCx_GH[site] = iC_lowV_GH[phase][site];
//			if (i_maxCx_GH[site] < iC_lowV_GH[phase][site])
//				i_maxCx_GH[site] = iC_lowV_GH[phase][site];
//
//			if (i_minSx_GHeffect[site] > iS_GHeffect[phase][site])	// range of gate effect more sensitive
//				i_minSx_GHeffect[site] = iS_GHeffect[phase][site];
//			if (i_maxSx_GHeffect[site] < iS_GHeffect[phase][site])
//				i_maxSx_GHeffect[site] = iS_GHeffect[phase][site];
//			if (i_minCx_GHeffect[site] > iC_GHeffect[phase][site])
//				i_minCx_GHeffect[site] = iC_GHeffect[phase][site];
//			if (i_maxCx_GHeffect[site] < iC_GHeffect[phase][site])
//				i_maxCx_GHeffect[site] = iC_GHeffect[phase][site];
//
//			if (phase == GATEC)
//			{
//				msLogResult( site, DSIndex+4,	(i_maxCx_GHeffect[site]-i_minCx_GHeffect[site]) );		// Cx 12V range GHeffect
//				if(fastBin()) return( msSiteStat( MS_ALL ) );
//				msLogResult( site, DSIndex+5,	(i_maxSx_GHeffect[site]-i_minSx_GHeffect[site]) );		// Sx 0V range GHeffect
//				if(fastBin()) return( msSiteStat( MS_ALL ) );
//			}
//		}
//		DSIndex+=4;	// iSx_0V, net_12V,GHeffects
//		if (phase == GATEC)
//		{
//			DSIndex+=2;			//ranges
//			if(fastBin()) return( msSiteStat( MS_ALL ) );
//		}
//		SetSubTestNumber( SubTestNmbr[DSIndex] );
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//		//force the max load condition of 250kOhms, see if its above UV level
//		//5.5V is just above UV spec, 250kOhms, give 22uA
//		//300kOhms, 18.3uA
//		//400kOhms, 13.8uA
//		//500kOhms, 11uA
//		sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_FI, -0.0183, SP_30V, SP_1MA );	// Cx
//		lwait(2 MSEC);
//
//		sp100mv( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 42, 5 );
//		groupgetresults(max_load_voltage,NUM_SITES);
//		msLogResultAll( DSIndex++, max_load_voltage);	// Cx
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//		serialIO->write( CONFIG_21, (__int16)0x000, CUSTOMER_WRITE );	// GHx off
//		serialIO->run();
//
//		//////////////
//		// vbb 12V vreg 11
//		//////////////
//		vreg = 11.6;
//		apu12set(APU23_VREG_GP, APU12_FV, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
//
//		serialIO->write( CONFIG_23, VRG | BRS, CUSTOMER_WRITE );	// VRG so VREG=11V
//		serialIO->run();
//
//		vphase	= 0.0;
//		sp100setcapload(SPU0_MTX_VBRG_UP1_CA_GP,SP_FV, vphase, SP_30V, SP_1MA ,1.0);	// Sx
//		vbb = 12.0;
//		sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA);	
//		vreg=11.0;
//		apu12setcapload(APU23_VREG_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, 1.0 , APU12_PIN_TO_VI );
//		vboot	= vreg*1.2;
//		sp100setcapload(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, vboot, SP_30V, SP_1MA, 1.0 );	// Cx
//		lwait(2 MSEC);
//		sp100mi(SPU_MTX_GP, SP_MV_1X, SP_MI_1X, 84, 5.5 );
//		groupgetresults(results2,2*NUM_SITES);
//		msScaleDataAll(1E3, results2, 2*NUM_SITES );	// mA to uA
//		msLogResultAll( DSIndex++, results2, 2*NUM_SITES, 1, 2 );	// Cx
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//		FOR_EACH_SITE(site)
//		{
//			ica_vreg11[site]= results2[2*site+1].value;
//			isa_vreg11[site]= results2[2*site].value - iC_lowV[phase][site] - vphase/10;// series connection, 10 meg to gnd
//			msLogResult( site, DSIndex, isa_vreg11[site] );								// ISx_0V
//		}
//		DSIndex+=1;	// iSx_0V
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//		///////////
//		// GHx on / TOCP
//		///////////
//		serialIO->write( CONFIG_21, glxSelH[phase], CUSTOMER_WRITE );
//		serialIO->write( TM_R4, 0x200, TEST_WRITE );	// TOCP
//		serialIO->run();
//
//		// But 49105 is acting up: weak TOCP at low VBB, and a VREG sensitivity in this condition.
//		// So, reverting to conventional bias	3/27/18
//		vphase	= vbb;
//		sp100set(SPU0_MTX_VBRG_UP1_CA_GP,SP_FV, vphase, SP_30V, SP_1MA );	// Sx
//		vboot	= vreg*0.72;
//		sp100setcapload(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, vboot, SP_30V, SP_1MA , 1.0 );	// Cx
//		lwait(3 MSEC);
//
//		sp100mi(SPU_MTX_GP, SP_MV_1X, SP_MI_1X, 84, 5.5 );
//		groupgetresults(results2,2*NUM_SITES);
//		msScaleDataAll(1E3, results2, 2*NUM_SITES );	// mA to uA
//		msLogResultAll( DSIndex++, results2, 2*NUM_SITES, 1, 2 );	// Cx
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//		FOR_EACH_SITE(site)
//		{
//			ica_vreg11[site]= results2[2*site+1].value;
//			isa_vreg11[site]= results2[2*site].value - iC_lowV[phase][site] - vphase/10;// series connection, 10 meg to gnd
//			msLogResult( site, DSIndex, isa_vreg11[site] );								// ISx_0V
//		}
//		DSIndex+=1;	// iSx_0V
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//		//force the max load condition of 250kOhms, see if its above UV level
//		//5.5V is just above UV spec, 250kOhms, give 22uA
//		//300kOhms, 18.3uA
//		//400kOhms, 13.8uA
//		//500kOhms, 11uA
//		sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_FI, -0.0183, SP_30V, SP_1MA );	// Cx
//		lwait(2 MSEC);
//
//		sp100mv( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 42, 5 );
//		groupgetresults(max_load_voltage,NUM_SITES);
//		msLogResultAll( DSIndex++, max_load_voltage);	// Cx
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//		serialIO->write( CONFIG_21, (__int16)0x000, CUSTOMER_WRITE );	// GHx off
//		serialIO->write( CONFIG_23, BRS, CUSTOMER_WRITE );		// not VRG so VREG=8V instead of default 11V with VRG=1
//		serialIO->run();
//
//		///////////////
//		// vbb_max 50v vreg 8
//		///////////////
//		vbb=50;
//		//sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA);
//		sp100setcapload(SPU3_UP4_VBB_S1_GP, SP_FV, vbb-2, SP_100V, SP_100MA, 2 );//de-spike:  vlin pops up a little when Vphase is set, so give it a cushion against abs max
//		vreg=8.6;
//		apu12set(APU23_VREG_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//		vphase=50;
//		//sp100set(SPU0_MTX_VBRG_UP1_CA_GP,SP_FV, vphase-15.0, SP_100V, SP_100MA );		// Sx presetcapload
//		sp100setcapload( SPU0_MTX_VBRG_UP1_CA_GP,SP_FV, vphase-15.0, SP_100V, SP_100MA, 1 ); // DESPIKE	
//		lwait(300);	
//		sp100setcapload(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA, 1 );												// DESPIKE, DO NOT INCREASE!
//		sp100setcapload(SPU0_MTX_VBRG_UP1_CA_GP,SP_FV, vphase, SP_100V, SP_100MA , 4.0 );// Sx
//		vboot	= vreg*1.2;
//		sp100setcapload(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, vboot, SP_30V, SP_10MA , 1.0 );	// Cx
//		lwait(3 MSEC);
//		sp100mi(SPU_MTX_GP, SP_MV_1X, SP_MI_1X, 42, 5.0 );
//		groupgetresults(results2,2*NUM_SITES);
//		msScaleDataAll(1E3, results2, 2*NUM_SITES );	// mA to uA
//		msLogResultAll( DSIndex++, results2, 2*NUM_SITES, 1, 2 );	// Cx
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//		FOR_EACH_SITE(site)
//		{
//			iC_hiV[phase][site]= results2[2*site+1].value;
//			iS_hiV[phase][site]= results2[2*site].value - iC_hiV[phase][site] - vphase/10;// series connection, 10 meg to gnd
//			msLogResult( site, DSIndex, iS_hiV[phase][site] );								// ISx_50V
//			if(fastBin()) return( msSiteStat( MS_ALL ) );
//			msLogResult( site, DSIndex+1, (iS_hiV[phase][site] + iC_hiV[phase][site]) );	// net_x_61V
//			if(fastBin()) return( msSiteStat( MS_ALL ) );
//			msLogResult( site, DSIndex+2, (iC_hiV[phase][site]-iC_lowV[phase][site]) );		// Cx delta
//			if(fastBin()) return( msSiteStat( MS_ALL ) );
//			msLogResult( site, DSIndex+3, (iS_hiV[phase][site]-iS_lowV[phase][site]) );		// Sx delta
//			if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//			// calculate min & max among 3
//			if (i_minSx_hiV[site] > iS_hiV[phase][site])
//				i_minSx_hiV[site] = iS_hiV[phase][site];
//			if (i_maxSx_hiV[site] < iS_hiV[phase][site])
//				i_maxSx_hiV[site] = iS_hiV[phase][site];
//			if (i_minCx_hiV[site] > iC_hiV[phase][site])
//				i_minCx_hiV[site] = iC_hiV[phase][site];
//			if (i_maxCx_hiV[site] < iC_hiV[phase][site])
//				i_maxCx_hiV[site] = iC_hiV[phase][site];
//
//		}
//		DSIndex+=4;	// iSx_50V, net_61V, deltas
//		SetSubTestNumber( SubTestNmbr[DSIndex] );
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//		/////////
//		// GHx on / TOCP
//		///////////
//		serialIO->write( CONFIG_21, glxSelH[phase], CUSTOMER_WRITE );
//		serialIO->run();
//
//		lwait(1 MSEC);
//		vboot	= vreg*0.8;
//		sp100setcapload(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, vboot, SP_30V, SP_10MA , 1.0 );	// Cx
//		lwait(2 MSEC);
//		sp100mi(SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 42, 5.0 );
//		groupgetresults(result,NUM_SITES);
//		msScaleDataAll(1E3, result, NUM_SITES );	// mA to uA
//		msLogResultAll( DSIndex++, result, NUM_SITES, 0, 1 );	// Cx
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//		///////////////
//		// GHEffect61V
//		///////////////
//		FOR_EACH_SITE(site)
//		{
//			iC_hiV_GH[phase][site]=result[site].value;
//			msLogResult( site, DSIndex, iC_hiV_GH[phase][site] - iC_hiV[phase][site]);	// GHEffect62V
//		}
//		DSIndex++;
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//	
//		//force the max load condition of 250kOhms, see if its above UV level
//		//5.5V is just above UV spec, 250kOhms, give 22uA
//		//300kOhms, 18.3uA
//		//400kOhms, 13.8uA
//		//500kOhms, 11uA
//		sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_FI, -0.0183, SP_30V, SP_1MA );	// Cx
//		lwait(2 MSEC);
//
//
//		sp100mv( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 42, 5 );
//		groupgetresults(max_load_voltage,NUM_SITES);
//		msLogResultAll( DSIndex++, max_load_voltage);	// Cx
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//		serialIO->write( CONFIG_21, (__int16)0x000, CUSTOMER_WRITE );	// GHx off
//		serialIO->run();
//
//		vphase	= 0.0;
//		sp100set(SPU0_MTX_VBRG_UP1_CA_GP,SP_FV, vphase, SP_30V, SP_1MA );	// Sx
//		lwait( 2 MS );
//		sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_STANDBY, 0.0, SP_30V, SP_1MA );	// Cx
//		sp100set(SPU0_MTX_VBRG_UP1_CA_GP,SP_STANDBY, 0.0, SP_30V, SP_1MA );	// Sx
//
//		vbb		= VBB_MIN;
//		sp100setcapload(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA, 4);	
//		vreg	= 8.2;	// was 8.0; 3/27/18
//		apu12set(APU23_VREG_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//		lwait(2 MSEC);
//	}
//
//	///////////////////////////////////////
//	// VREG current with effect of GLx hi
//	///////////////////////////////////////
//	lwait(1 MSEC);
//	apu12mi(APU23_VREG_GP, APU12_MI_1X, 42, 11);
//	groupgetresults(results_VREG, NUM_SITES);
//	msScaleDataAll(1E3, results_VREG, NUM_SITES );				// mA to uA
//	msLogResultAll( DSIndex++, results_VREG, NUM_SITES );
//
//	serialIO->write( CONFIG_21, AL, CUSTOMER_WRITE );
//	serialIO->run();
//	lwait( 500 );
//
//	apu12mi(APU23_VREG_GP, APU12_MI_1X, 42, 11);
//	groupgetresults(result,NUM_SITES);
//	msScaleDataAll(1E3, result,NUM_SITES );				// mA to uA
//	FOR_EACH_SITE(site)
//	{
//		GLeffect=result[site].value-results_VREG[site].value;
//		msLogResult( site, DSIndex, GLeffect);			// GLA effect
//
//		// calculate min & max among 3
//		if (i_minGLeffect[site] > GLeffect)
//			i_minGLeffect[site] = GLeffect;
//		if (i_maxGLeffect[site] < GLeffect)
//			i_maxGLeffect[site] = GLeffect;
//	}
//	DSIndex++;
//	if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//	serialIO->write( CONFIG_21, BL, CUSTOMER_WRITE );
//	serialIO->run();
//	lwait( 500 );
//
//	apu12mi(APU23_VREG_GP, APU12_MI_1X, 42, 11);
//	groupgetresults(result,NUM_SITES);
//	msScaleDataAll(1E3, result,NUM_SITES );				// mA to uA
//	FOR_EACH_SITE(site)
//	{
//		GLeffect=result[site].value-results_VREG[site].value;
//		msLogResult( site, DSIndex, GLeffect);			// GLB effect
//
//		// calculate min & max among 3
//		if (i_minGLeffect[site] > GLeffect)
//			i_minGLeffect[site] = GLeffect;
//		if (i_maxGLeffect[site] < GLeffect)
//			i_maxGLeffect[site] = GLeffect;
//	}
//	DSIndex++;
//	if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//	serialIO->write( CONFIG_21, CL, CUSTOMER_WRITE );
//	serialIO->run();
//	lwait( 500 );
//
//	apu12mi(APU23_VREG_GP, APU12_MI_1X, 42, 11);
//	groupgetresults(result,NUM_SITES);
//	msScaleDataAll(1E3, result,NUM_SITES );				// mA to uA
//	FOR_EACH_SITE(site)
//	{
//		GLeffect=result[site].value-results_VREG[site].value;
//		msLogResult( site, DSIndex, GLeffect);			// GLC effect
//
//		// calculate min & max among 3
//		if (i_minGLeffect[site] > GLeffect)
//			i_minGLeffect[site] = GLeffect;
//		if (i_maxGLeffect[site] < GLeffect)
//			i_maxGLeffect[site] = GLeffect;
//	}
//	DSIndex++;
//	if(fastBin()) return( msSiteStat( MS_ALL ) );
//
//	FOR_EACH_SITE(site)
//	{
//		msLogResult( site, DSIndex, i_maxGLeffect[site]-i_minGLeffect[site] );			// GLx effect range
//	}
//
//	//	Cleanup
//
//	vbb=VBB_MIN_OPERATE;
//	sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA);	
//
//	apu12set(APU23_VREG_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//
//	sp100set(SPU0_MTX_VBRG_UP1_CA_GP,SP_OFF, 0.0, SP_30V, SP_1MA );	// Sx
//	
//	sp100setcapload( SPU3_UP4_VBB_S1_GP,SP_FV, 0.0, SP_100V, SP_100MA, 1 ); //de-spike Vbb
//	sp100set( SPU3_UP4_VBB_S1_GP,SP_OFF, 0.0, SP_100V, SP_100MA );
//	
//	sp100set( SPU2_MTX_VREG_UP3_CC_GP,SP_OFF, 0.0, SP_30V, SP_10MA);
//	apu12set( A4911APU_CSxM_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	apu12set( APU_LSSX_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
//	dpinforce( DP8_LIN_EN_HA, "-",3.3, 0.0, MS_ALL );			//EN
//
//	cbitopen(	C38_MTXtoMPUHLorIGandDIAG );			
//
//	cbitclose(	C57_SxtoPGND);				//Sx float
//
//	gpropenm(	GPM_MPUtoGNDorDIFF_GP,
//				GPM_HCM15toH_onlyorH_and_L_GP );
//	gpropenk(	GPK_SPU2toGNDorDIFF_GP);
//
//	//cbitopen(	C7_2p2UFtoBLEEDERorVBB,		// 2.2 uf cap on VBB, VREG
//	//			C11_2p2UFtoBLEEDERorVREG );
//
//	matoff(MTX_SPU0H_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );	//connect SPU0H to MTX3\MPUL to connect to Sx Pin (ground referenced)
//	matoff(MTX_SPU2L_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );	//connect SPU2L to MTX3\MPUL to connect to Sx Pin (reference for SPU2 on Cx)
//	matoff(MTX_SPU2H_GP,MTX2_MPU88A_H_HCM_GP, FALSE );		//connect SPU2H to MTX2\MPUH to connect to Cx Pin (floated on Sx)
////	hcmuxoff( MPU_HCM3_GP, HCMxA_Relay, HCMUX_WAIT_OFF);		// SA
////	hcmuxoff( MPU_HCM3_GP, HCMxB_Relay, HCMUX_WAIT_OFF);		// SB
//	hcmuxoff( MPU_HCM3_GP, HCMxC_Relay, HCMUX_WAIT_OFF );		// SC
//	hcmuxoff( MPU_HCM1_GP, HCMxC_Relay, HCMUX_WAIT_OFF );		// SC
//	lwait(3 MSEC );	// for CBIT relays

	return		( msSiteStat( MS_ALL ) );

} // END_ETS_PRGFLOW_FUNC
