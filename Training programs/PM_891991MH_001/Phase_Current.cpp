#include	"includes.h"

// Test Function: Phase_Current
ETS_PRGFLOW_FUNC Phase_Current( int DSIndex, LPCTSTR TestLabel )
{

	int _DSIndex = DSIndex;
	char* testName = ConvertTestLabeltoChar(TestLabel);

	if( location == PROBETEST && probe_pass == POSTBAKE )
		return		( msSiteStat( MS_ALL ) );

	CPP_TT_LOGGING_v2(1, 1, _DSIndex,testName); //start TestTime Logging

	int //i,
		phase,
		site;

	if( stop_on_break )
		lwait(1 );

	RESULTS_STR result[NUM_SITES],
				results2[2*NUM_SITES],
				results_LSSx[3*NUM_SITES],
				max_load_voltage[NUM_SITES];

	SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}

	int		vrg;

	double	vphase,
			vbb		= VBB_MIN,	// 4.5,
			vdrain	= vbb,
			vreg	= 8.2,									//above UVLO spec, need to double check that this functions...
			vboot	= vreg*0.6,				// 0.2V forward bias boot diodes won't conduct even if they're on
			GLeffect,
			//iC_vlowV[3][NUM_SITES],
			//iS_vlowV[3][NUM_SITES],
			//iC_lowV[3][NUM_SITES],
			//iS_lowV[3][NUM_SITES],
			//iC_hiV[3][NUM_SITES],
			//iS_hiV[3][NUM_SITES],
			//iC_lowV_GH[3][NUM_SITES],
			//iS_lowV_GH[3][NUM_SITES],
			//iC_hiV_GH[3][NUM_SITES],
			//iC_GHeffect[3][NUM_SITES],
			//iS_GHeffect[3][NUM_SITES],
			i_minSx[NUM_SITES],
			i_maxSx[NUM_SITES],
			i_minCx[NUM_SITES],
			i_maxCx[NUM_SITES],
			//i_minSx_GH[NUM_SITES],
			//i_maxSx_GH[NUM_SITES],
			//i_minCx_GH[NUM_SITES],
			//i_maxCx_GH[NUM_SITES],
			i_minCx_GHeffect[NUM_SITES],
			i_maxCx_GHeffect[NUM_SITES],
			i_minSx_GHeffect[NUM_SITES],
			i_maxSx_GHeffect[NUM_SITES],
			//i_minSx_hiV[NUM_SITES],
			//i_maxSx_hiV[NUM_SITES],
			//i_minCx_hiV[NUM_SITES],
			//i_maxCx_hiV[NUM_SITES],
			i_minGLeffect[NUM_SITES],
			i_maxGLeffect[NUM_SITES],
			vrg_lvl[] = { VRG_8V, VRG_11V},
			vreg_level[] = {8.2, 11.2 },
			vreg_RGH[] = {8.2, 11.2},
			vboot_lvl[] = {4.92, 6.72 },
			vboot_RGH[] = {4.2, 6 },
			static_load;
	
	//force the max load condition of 250kOhms, see if its above UV level
	//5.5V is just above UV spec, 250kOhms, give 22uA
	//300kOhms, 18.3uA
	//400kOhms, 13.8uA
	//500kOhms, 11uA
	if( location == PROBETEST )
		static_load = -0.009;	//lower current in probe due to IR drop
	else
		static_load = -0.0183;

	FOR_EACH_SITE(site)
	{
		i_minSx[site] = 999.9;
		i_maxSx[site] = -999.9;
		i_minCx[site] = 999.9;
		i_maxCx[site] = -999.9;
		i_minCx_GHeffect[site] = 999.9;
		i_maxCx_GHeffect[site] = -999.9;
		i_minSx_GHeffect[site] = 999.9;
		i_maxSx_GHeffect[site] = -999.9;
		i_minGLeffect[site] =  999.9;
		i_maxGLeffect[site] = -999.9;
	}

	if( location == PACKAGETEST )
	{
		cbitclose( C28_20X_DIVIDER_to_P_or_BYPASSED );	//connect both P and M to the same APU

	}

	cbitclose(	C10_CSxM_to_AGND_or_APU,			//unground the P\M pins to allow APU control
				C38_MPUHL_QMS_to_MTX );				//connect MPUH to MTX2, MPUL to MTX3: this allows the SPU to be on the HCM

	cbitopen(	C26_BUFFER_OUTPUT_MUX,
				C36_BUFFER_OUTPUT_MUX,
				C28_20X_DIVIDER_to_P_or_BYPASSED,
				C57_Sx_to_PGND,					//Sx float
				C58_LSSx_to_PGND,					//LSSx float
				C31_AMP_INPUTS_to_GND_DIV_or_APU );
	lwait(3 MS);

	gprclosem(	GPM_MPU_to_GND_or_DIFF_GP,		// float MPU88
				GPM_UP4_SPU_GP,
				GPM_HCM15_to_H_only_or_H_and_L_GP);				
	gprclosek(	GPK_SPU2_to_GND_or_DIFF_GP);		// float SPU2	
	lwait(3 MS);

	cbitclose(	C7_2p2UF_to_BLEEDER_or_VBB,		// 2.2 uf cap on VBB, VREG
				C11_2p2UF_to_BLEEDER_or_VREG );
	lwait(3 MS);


	maton(MTX_SPU0H_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );	//connect SPU0H to MTX3\MPUL to connect to Sx Pin (ground referenced)
	maton(MTX_SPU2L_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );	//connect SPU2L to MTX3\MPUL to connect to Sx Pin (reference for SPU2 on Cx)
	maton(MTX_SPU2H_GP,MTX2_MPU88A_H_HCM_GP, FALSE );		//connect SPU2H to MTX2\MPUH to connect to Cx Pin (floated on Sx)
	lwait(2 MS );	// for CBIT relays
	apu12set( APU_LSSX_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set( APU_CSxM_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_500MA);	
	lwait(1 MS );
	//Read_Serial( STATUS );
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "0 000000 1", 5.0, DIG_LO, MS_ALL );	// Wake 
	//lwait(100 MS );
	//lwait(3 MS );
	lwait(10 MS );


	FOR_EACH_SITE( site )
	{
		payload[site] = VRG_8V /*| VIO_setting*/;				
	}
	serial_write( CONFIG_6, payload, CUSTOMER_WRITE, NULL );

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x90 /*| VIO_setting*/;				
	}
	serial_write( CONFIG_5, payload, CUSTOMER_WRITE, NULL );

	mask_all_faults();

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x0;				
	}
	serial_write( SOF_0, payload, CUSTOMER_WRITE );

	FOR_EACH_SITE( site )
	{
		payload[site] = 0x0;			
	}
	serial_write( SOF_1, payload, CUSTOMER_WRITE );

	Read_Serial(STATUS);


	for( vrg = 0; vrg<2; vrg++)
	{

		if((vrg == 1 && GetUserSwitch(GP2)) || vrg == 0 )
		{
			FOR_EACH_SITE( site )
			{
				payload[site] = VRG_11V;
			}
			serial_write( CONFIG_6, payload, CUSTOMER_WRITE, NULL );
			lwait(10 MS);

			if(vrg == 0)	//skip 8V measurements at production
			{
				vrg=1;
				DSIndex+=24;
				SetSubTestNumber(SubTestNmbr[DSIndex]);	
			}
		}

		apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg_level[vrg], APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

		mask_all_faults();

		for (phase=0;	phase<NUM_PHASES;	phase++)	// SA, SB, SC
		{
			switch (phase)
			{
				case(GATEA):	
					hcmuxon( MPU_HCM1_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// CA
					hcmuxon( MPU_HCM3_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// SA
					break;
				case(GATEB):
					hcmuxon( MPU_HCM1_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// CB
					hcmuxon( MPU_HCM3_GP, HCMxB_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// SB
					break;
				case(GATEC):
					hcmuxon( MPU_HCM1_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	// CC
					hcmuxon( MPU_HCM3_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_ON );		// SC
					break;
			} // end switch (phase)

			lwait(3 MS); 

			vreg	= vreg_level[vrg]; //vreg_lvl(0) = 8.2, vreg_lvl(1) = 11.2 
			apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			vphase	= vbb;
			sp100set(SPU0_MTX_VBRG_UP1_CA_GP,SP_FV, vphase, SP_30V, SP_10MA );	// Sx
			vboot	= vreg_level[vrg] - 0.2;	
			sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, vboot, SP_30V, SP_10MA );	// Cx

			lwait(3 MS);

			///////////
			// GHx on \ TOCP
			///////////
			switch (phase)
			{
				case GATEA:	
					///////////////////////////////////////////
					//	                         H H H
					//	                         A B C  R
					//	                       E |L|L|L S
					//                         N |A|B|C T
					dpinforce("ParallelPins", "1 100000 1", DIG_HI, DIG_LO, MS_ALL ); 
					break;	

				case GATEB:	
					///////////////////////////////////////////
					//	                         H H H
					//	                         A B C  R
					//	                       E |L|L|L S
					//                         N |A|B|C T
					dpinforce("ParallelPins", "1 001000 1", DIG_HI, DIG_LO, MS_ALL ); 
					break;
				case GATEC:	
					///////////////////////////////////////////
					//	                         H H H
					//	                         A B C  R
					//	                       E |L|L|L S
					//                         N |A|B|C T
					dpinforce("ParallelPins", "1 000010 1", DIG_HI, DIG_LO, MS_ALL ); 
					break;
			}
			lwait(2 MS);



			vphase	= vbb;
			sp100set(SPU0_MTX_VBRG_UP1_CA_GP,SP_FV, vphase, SP_30V, SP_10MA );	// Sx
			vboot	= vboot_lvl[vrg]; //vboot[0] = 4.92, vboot[1] = 6.72;
			sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, vboot, SP_30V, SP_10MA );	// Cx
			lwait(2 MS);

			Read_Serial( DIAG_0 );
			Read_Serial( DIAG_1 );
			Read_Serial( DIAG_2 );
			Read_Serial( STATUS );
			lwait(3 MS);

			sp100mi(SPU_MTX_GP, SP_MV_1X, SP_MI_1X, 42, 5.0 );
			groupgetresults(results2,2*NUM_SITES);
			msScaleDataAll(-1E3, results2, 2*NUM_SITES );	// mA to uA
		

			FOR_EACH_SITE( site )
			{
				if( results2[site].value<0)
				{
					lwait(3000 MS);
					Read_Serial( DIAG_0 );
					Read_Serial( DIAG_1 );
					Read_Serial( DIAG_2 );
					Read_Serial( STATUS );
					lwait(2 MS);

					sp100mi(SPU_MTX_GP, SP_MV_1X, SP_MI_1X, 42, 5.0 );
					groupgetresults(results2,2*NUM_SITES);
					msScaleDataAll(-1E3, results2, 2*NUM_SITES );	// mA to uA
				}
			}
			msLogResultAll( DSIndex++, results2, 2*NUM_SITES, 1, 2 );	// Cx
			if(fastBin()) return( msSiteStat( MS_ALL ) );
			msScaleDataAll(-1, results2, 2*NUM_SITES );	// mA to uA

			if( location == PACKAGETEST )
			{
				vreg	= vreg_RGH[vrg]; //vreg_RGH(0) = 7, vreg_lvl(1) = 10 
				apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	
				vboot	= vboot_RGH[vrg]; //vboot[0] = 4.92, vboot[1] = 6.72;
				sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, vboot, SP_30V, SP_10MA );	// Cx
				lwait(2 MS);

				sp100mi( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X);
				//sp100mv( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 42, 5 );
				groupgetresults(max_load_voltage,NUM_SITES);
				FOR_EACH_SITE (site)
				{
					max_load_voltage[site].value = abs(vboot / max_load_voltage[site].value);
				}
				msLogResultAll( DSIndex++, max_load_voltage);	// Cx
				if(fastBin()) return( msSiteStat( MS_ALL ) );

			}
			else
			{
				DSIndex++;
				SetSubTestNumber(SubTestNmbr[DSIndex]);
			}

			///////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL );
		
			if( GetUserSwitch(GP2))	//char only
			{
				////////////////////////////////
				// 7V
				////////////////////////////////
				vbb		= 7.0;
				sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_500MA);		
				vreg	= vreg_level[vrg]; //vreg_lvl(0) = 8.2, vreg_lvl(1) = 11.2;
				apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				vphase	= vbb + 0.5;
				sp100set(SPU0_MTX_VBRG_UP1_CA_GP,SP_FV, vphase, SP_30V, SP_10MA );	// Sx

				///////////
				// GHx on \ TOCP
				///////////
				switch (phase)
				{
					case GATEA:	
						///////////////////////////////////////////
						//	                         H H H
						//	                         A B C  R
						//	                       E |L|L|L S
						//                         N |A|B|C T
						dpinforce("ParallelPins", "1 100000 1", DIG_HI, DIG_LO, MS_ALL ); 
						break;	

					case GATEB:	
						///////////////////////////////////////////
						//	                         H H H
						//	                         A B C  R
						//	                       E |L|L|L S
						//                         N |A|B|C T
						dpinforce("ParallelPins", "1 001000 1", DIG_HI, DIG_LO, MS_ALL ); 
						break;
					case GATEC:	
						///////////////////////////////////////////
						//	                         H H H
						//	                         A B C  R
						//	                       E |L|L|L S
						//                         N |A|B|C T
						dpinforce("ParallelPins", "1 000010 1", DIG_HI, DIG_LO, MS_ALL );
						break;
				}
				vboot	= vboot_lvl[vrg]; //vboot[0] = 4.92, vboot[1] = 6.72;;	
				sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, vboot, SP_30V, SP_10MA );	// Cx
				lwait(2 MS);

				Read_Serial( DIAG_0 );
				Read_Serial( DIAG_1 );
				Read_Serial( DIAG_2 );
				Read_Serial( STATUS );
				lwait(2 MS);

				sp100mi(SPU_MTX_GP, SP_MV_1X, SP_MI_1X, 42, 5.0 );
				groupgetresults(results2,2*NUM_SITES);
				msScaleDataAll(-1E3, results2, 2*NUM_SITES );	// mA to uA

				FOR_EACH_SITE( site )
				{
					if( results2[site].value<0)
					{
						lwait(3000 MS);
						Read_Serial( DIAG_0 );
						Read_Serial( DIAG_1 );
						Read_Serial( DIAG_2 );
						Read_Serial( STATUS );
						lwait(2 MS);

						sp100mi(SPU_MTX_GP, SP_MV_1X, SP_MI_1X, 42, 5.0 );
						groupgetresults(results2,2*NUM_SITES);
						msScaleDataAll(-1E3, results2, 2*NUM_SITES );	// mA to uA

					}
				}

				msLogResultAll( DSIndex++, results2, 2*NUM_SITES, 1, 2 );	// Cx
				if(fastBin()) return( msSiteStat( MS_ALL ) );
				msScaleDataAll(-1, results2, 2*NUM_SITES );	// mA to uA
			
				if( location == PACKAGETEST )
				{
					vreg	= vreg_RGH[vrg]; //vreg_RGH(0) = 7, vreg_lvl(1) = 10 
					apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	
					vboot	= vboot_RGH[vrg]; //vboot[0] = 4.92, vboot[1] = 6.72;
					sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, vboot, SP_30V, SP_1MA );	// Cx
			

					sp100mi( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X);
					groupgetresults(max_load_voltage,NUM_SITES);
					FOR_EACH_SITE (site)
					{
						max_load_voltage[site].value = abs(vboot / max_load_voltage[site].value);
					}
					msLogResultAll( DSIndex++, max_load_voltage);	// Cx
					if(fastBin()) return( msSiteStat( MS_ALL ) );

				}
				else
				{
					DSIndex++;
					SetSubTestNumber(SubTestNmbr[DSIndex]);
				}
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL ); 
				
				//////////////
				// vbb 12V
				//////////////
				vbb = 12.0;
				sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_500MA);	
				vphase	= vbb + 0.5;
				sp100set(SPU0_MTX_VBRG_UP1_CA_GP,SP_FV, vphase, SP_30V, SP_10MA );	// Sx
				vreg=vreg_level[vrg]; //vreg_lvl(0) = 8.2, vreg_lvl(1) = 11.2;
				apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				///////////
				// GHx on / TOCP
				///////////
				switch (phase)
				{
					case GATEA:	
						///////////////////////////////////////////
						//	                         H H H
						//	                         A B C  R
						//	                       E |L|L|L S
						//                         N |A|B|C T
						dpinforce("ParallelPins", "1 100000 1", DIG_HI, DIG_LO, MS_ALL ); 
						break;	

					case GATEB:	
						///////////////////////////////////////////
						//	                         H H H
						//	                         A B C  R
						//	                       E |L|L|L S
						//                         N |A|B|C T
						dpinforce("ParallelPins", "1 001000 1", DIG_HI, DIG_LO, MS_ALL ); 
						break;
					case GATEC:	
						///////////////////////////////////////////
						//	                         H H H
						//	                         A B C  R
						//	                       E |L|L|L S
						//                         N |A|B|C T
						dpinforce("ParallelPins", "1 000010 1", DIG_HI, DIG_LO, MS_ALL ); 
						break;
				}
				vboot	= vboot_lvl[vrg]; //vboot[0] = 4.92, vboot[1] = 6.72;
				sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, vboot, SP_30V, SP_10MA );	// Cx
				lwait(2 MS);

				Read_Serial( DIAG_0 );
				Read_Serial( DIAG_1 );
				Read_Serial( DIAG_2 );
				Read_Serial( STATUS );
				lwait(2 MS);

				sp100mi(SPU_MTX_GP, SP_MV_1X, SP_MI_1X, 42, 5.0 );
				groupgetresults(results2,2*NUM_SITES);
				msScaleDataAll(-1E3, results2, 2*NUM_SITES );	// mA to uA

				FOR_EACH_SITE( site )
				{
					if( results2[site].value<0)
					{
						lwait(3000 MS);
						Read_Serial( DIAG_0 );
						Read_Serial( DIAG_1 );
						Read_Serial( DIAG_2 );
						Read_Serial( STATUS );
						lwait(2 MS);

						sp100mi(SPU_MTX_GP, SP_MV_1X, SP_MI_1X, 42, 5.0 );
						groupgetresults(results2,2*NUM_SITES);
						msScaleDataAll(-1E3, results2, 2*NUM_SITES );	// mA to uA

					}
				}

				msLogResultAll( DSIndex++, results2, 2*NUM_SITES, 1, 2 );	// Cx
				if(fastBin()) return( msSiteStat( MS_ALL ) );
				msScaleDataAll(-1, results2, 2*NUM_SITES );	// mA to uA


				if( location == PACKAGETEST )
				{
					vreg	= vreg_RGH[vrg]; //vreg_RGH(0) = 7, vreg_lvl(1) = 10 
					apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	
					vboot	= vboot_RGH[vrg]; //vboot[0] = 4.92, vboot[1] = 6.72;
					sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, vboot, SP_30V, SP_10MA );	// Cx
			

					sp100mi( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X);
					groupgetresults(max_load_voltage,NUM_SITES);
					FOR_EACH_SITE (site)
					{
						max_load_voltage[site].value = abs(vboot / max_load_voltage[site].value);
					}
					msLogResultAll( DSIndex++, max_load_voltage);	// Cx

					if(fastBin()) return( msSiteStat( MS_ALL ) );
				}
				else
				{
					DSIndex++;
					SetSubTestNumber(SubTestNmbr[DSIndex]);
				}
				///////////////////////////////////////////
				//	                         H H H
				//	                         A B C  R
				//	                       E |L|L|L S
				//                         N |A|B|C T
				dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL ); 
			}
			else
			{
				DSIndex+=4;
				SetSubTestNumber( SubTestNmbr[DSIndex] );
			}
			///////////////
			// vbb_max 50v
			///////////////
		
			vbb=50;
			sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_500MA);
			vreg=vreg_level[vrg]; //vreg_lvl(0) = 8.2, vreg_lvl(1) = 11.2;
			apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			vphase = vbb + 0.5;
			sp100setcapload(SPU0_MTX_VBRG_UP1_CA_GP,SP_FV, vphase, SP_100V, SP_100MA , 1.0 );// Sx
			lwait(7 MS);

			/////////
			// GHx on / TOCP
			///////////
			switch (phase)
			{
				case GATEA:	
					///////////////////////////////////////////
					//	                         H H H
					//	                         A B C  R
					//	                       E |L|L|L S
					//                         N |A|B|C T
					dpinforce("ParallelPins", "1 100000 1", DIG_HI, DIG_LO, MS_ALL ); 
					break;	
				case GATEB:	
					///////////////////////////////////////////
					//	                         H H H
					//	                         A B C  R
					//	                       E |L|L|L S
					//                         N |A|B|C T
					dpinforce("ParallelPins", "1 001000 1", DIG_HI, DIG_LO, MS_ALL ); 
					break;
				case GATEC:	
					///////////////////////////////////////////
					//	                         H H H
					//	                         A B C  R
					//	                       E |L|L|L S
					//                         N |A|B|C T
					dpinforce("ParallelPins", "1 000010 1", DIG_HI, DIG_LO, MS_ALL ); 
					break;
			}
			lwait(1 MS);
			vboot	= vboot_lvl[vrg]; //vboot[0] = 4.92, vboot[1] = 6.72;;
			sp100setcapload(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, vboot, SP_30V, SP_10MA , 1.0 );	// Cx

			Read_Serial( DIAG_0 );
			Read_Serial( DIAG_1 );
			Read_Serial( DIAG_2 );
			Read_Serial( STATUS );
			lwait(2 MS);

			sp100mi(SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 42, 5.0 );
			groupgetresults(result,NUM_SITES);
			msScaleDataAll(-1E3, result, NUM_SITES );	// mA to uA

			FOR_EACH_SITE( site )
			{
				if( result[site].value<0)
				{
					lwait(3000 MS);
					Read_Serial( DIAG_0 );
					Read_Serial( DIAG_1 );
					Read_Serial( DIAG_2 );
					Read_Serial( STATUS );
					lwait(2 MS);

					sp100mi(SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X, SP_MI_1X, 42, 5.0 );
					groupgetresults(result,NUM_SITES);
					msScaleDataAll(-1E3, result, NUM_SITES );	// mA to uA

				}
			}

			msLogResultAll( DSIndex++, result, NUM_SITES, 0, 1 );	// Cx
			if(fastBin()) return( msSiteStat( MS_ALL ) );
			msScaleDataAll(-1, result, NUM_SITES );	// mA to uA
			
			if( location == PACKAGETEST )
			{
				vreg	= vreg_RGH[vrg]; //vreg_RGH(0) = 7, vreg_lvl(1) = 10 
				apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );	
				vboot	= vboot_RGH[vrg]; //vboot[0] = 4.92, vboot[1] = 6.72;
				sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, vboot, SP_30V, SP_10MA );	// Cx
				lwait(2 MS);

				sp100mi( SPU2_MTX_VREG_UP3_CC_GP, SP_MV_1X);
				groupgetresults(max_load_voltage,NUM_SITES);
				FOR_EACH_SITE (site)
				{
					max_load_voltage[site].value = abs(vboot / max_load_voltage[site].value);
				}
				msLogResultAll( DSIndex++, max_load_voltage);	// Cx

				vreg	= vreg_level[vrg]; //vreg_lvl(0) = 8.2, vreg_lvl(1) = 11.2;
				apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
				vboot	= vboot_lvl[vrg]; //vboot[0] = 4.92, vboot[1] = 6.72;; //vboot = Vcx - Vsx = 4.92 = 0.6*8.2V	
				sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_FV, vboot, SP_30V, SP_1MA );	// Cx
				if(fastBin()) return( msSiteStat( MS_ALL ) );
			}
			else
			{
				DSIndex++;
				SetSubTestNumber(SubTestNmbr[DSIndex]);
			}

			///////////////////////////////////////////
			//	                         H H H
			//	                         A B C  R
			//	                       E |L|L|L S
			//                         N |A|B|C T
			dpinforce("ParallelPins", "1 000000 1", DIG_HI, DIG_LO, MS_ALL ); 
					
			vphase	= 0.0;
			sp100set(SPU0_MTX_VBRG_UP1_CA_GP,SP_FV, vphase, SP_30V, SP_1MA );	// Sx
			lwait(2 MS );
			sp100set(SPU2_MTX_VREG_UP3_CC_GP,SP_STANDBY, 0.0, SP_30V, SP_1MA );	// Cx
			sp100set(SPU0_MTX_VBRG_UP1_CA_GP,SP_STANDBY, 0.0, SP_30V, SP_1MA );	// Sx
		
			vbb		= VBB_MIN;
			sp100setcapload(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_500MA, 4);		
			vreg	= vreg_level[vrg]; //vreg_lvl(0) = 8.2, vreg_lvl(1) = 11.2;
			apu12set(APU15_VREG_CP1_GP, APU12_FV, vreg, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			lwait(2 MS);
		} //end of for(phase)

		if( !GetUserSwitch(GP2))	//measure 8V for char only
			vrg=2;


	}//end of for(vrg);

	///////////////////////////////////////
	// LSSx currents with effect of GLx hi
	///////////////////////////////////////
	apu12set (APU_LSSX_GP, APU12_FV, 0.0, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	lwait(1 MS);
	apu12mi(APU_LSSX_GP, APU12_MI_1X, 20, 13);
	groupgetresults(results_LSSx,3*NUM_SITES);
	msScaleDataAll(1E3, results_LSSx, 3*NUM_SITES );				// mA to uA
	msLogResultAll( DSIndex++, results_LSSx, 3*NUM_SITES, 0, 3 );	// LSSA
	msLogResultAll( DSIndex++, results_LSSx, 3*NUM_SITES, 1, 3 );	// LSSB
	msLogResultAll( DSIndex++, results_LSSx, 3*NUM_SITES, 2, 3 );	// LSSC
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 010000 1", DIG_HI, DIG_LO, MS_ALL );
	//lwait(500);
	lwait(4 MS);

	apu12mi(APU12_LSSA_EPAD_GP, APU12_MI_1X, 20, 13);
	groupgetresults(result,NUM_SITES);
	msScaleDataAll(1E3, result,NUM_SITES );				// mA to uA
	FOR_EACH_SITE(site)
	{
		GLeffect=result[site].value-results_LSSx[3*site].value;
		msLogResult( site, DSIndex, GLeffect);			// GLA effect

		// calculate min & max among 3
		if (i_minGLeffect[site] > GLeffect)
			i_minGLeffect[site] = GLeffect;
		if (i_maxGLeffect[site] < GLeffect)
			i_maxGLeffect[site] = GLeffect;
	}
	DSIndex++;
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000100 1", DIG_HI, DIG_LO, MS_ALL ); 
	lwait(500);
	apu12mi(APU13_LSSB_AGND_GP, APU12_MI_1X, 20, 13);
	groupgetresults(result,NUM_SITES);
	msScaleDataAll(1E3, result,NUM_SITES );				// mA to uA
	FOR_EACH_SITE(site)
	{
		GLeffect=result[site].value-results_LSSx[3*site+1].value;
		msLogResult( site, DSIndex, GLeffect);			// GLB effect

		// calculate min & max among 3
		if (i_minGLeffect[site] > GLeffect)
			i_minGLeffect[site] = GLeffect;
		if (i_maxGLeffect[site] < GLeffect)
			i_maxGLeffect[site] = GLeffect;
	}
	DSIndex++;
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000001 1", DIG_HI, DIG_LO, MS_ALL ); 
	lwait(500);
	apu12mi(APU14_LSSC_GP, APU12_MI_1X, 20, 13);
	groupgetresults(result,NUM_SITES);
	msScaleDataAll(1E3, result,NUM_SITES );				// mA to uA
	FOR_EACH_SITE(site)
	{
		GLeffect=result[site].value-results_LSSx[3*site+2].value;
		msLogResult( site, DSIndex, GLeffect);			// GLC effect

		// calculate min & max among 3
		if (i_minGLeffect[site] > GLeffect)
			i_minGLeffect[site] = GLeffect;
		if (i_maxGLeffect[site] < GLeffect)
			i_maxGLeffect[site] = GLeffect;
	}
	DSIndex++;
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	FOR_EACH_SITE(site)
	{
		msLogResult( site, DSIndex, i_maxGLeffect[site]-i_minGLeffect[site] );			// GLx effect range
	}

	//	Cleanup
	
	///////////////////////////////////////////
	//	                         H H H
	//	                         A B C  R
	//	                       E |L|L|L S
	//                         N |A|B|C T
	dpinforce("ParallelPins", "1 000001 1", DIG_HI, DIG_LO, MS_ALL ); 	
	dpinforce("DP13_GHX", "-", DIG_HI, DIG_LO, MS_ALL );

	vbb=VBB_MIN_OPERATE;
	sp100set(SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_500MA);		

	apu12set( APU15_VREG_CP1_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MS);
	apu12set( APU15_VREG_CP1_GP, APU12_FV, 0.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	lwait(2 MS);	
	apu12set(APU15_VREG_CP1_GP, APU12_OFF, 0.0, APU12_30V, APU12_10MA, APU12_PIN_TO_VI );
	
	sp100set(SPU0_MTX_VBRG_UP1_CA_GP,SP_OFF, 0.0, SP_30V, SP_1MA );	// Sx
	sp100set( SPU3_UP4_VBB_S1_GP,SP_OFF, 0.0, SP_100V, SP_10MA );
	sp100set( SPU2_MTX_VREG_UP3_CC_GP,SP_OFF, 0.0, SP_30V, SP_10MA);
	apu12set( APU_CSxM_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
	apu12set( APU_LSSX_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

	cbitopen(	C38_MPUHL_QMS_to_MTX );				

	cbitclose(	C57_Sx_to_PGND,				//Sx float
				C58_LSSx_to_PGND);			//LSSx float
	lwait(3 MS);

	gpropenm(	GPM_MPU_to_GND_or_DIFF_GP, 
				GPM_HCM15_to_H_only_or_H_and_L_GP );
	gpropenk(	GPK_SPU2_to_GND_or_DIFF_GP);	
	lwait(3 MS);
	
	cbitopen(	C7_2p2UF_to_BLEEDER_or_VBB,		// 2.2 uf cap on VBB, VREG
				C11_2p2UF_to_BLEEDER_or_VREG,
				34,
				44	);

	gpropenk(	17 );
	lwait(3 MS);

	matoff(MTX_SPU0H_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );	//connect SPU0H to MTX3\MPUL to connect to Sx Pin (ground referenced)
	matoff(MTX_SPU2L_GP,MTX3_MPU88A_L_DIF_HCM_GP, FALSE );	//connect SPU2L to MTX3\MPUL to connect to Sx Pin (reference for SPU2 on Cx)
	matoff(MTX_SPU2H_GP,MTX2_MPU88A_H_HCM_GP, FALSE );		//connect SPU2H to MTX2\MPUH to connect to Cx Pin (floated on Sx)
	hcmuxoff( MPU_HCM3_GP, HCMxA_Relay, HCMUX_WAIT_OFF);		// SB
	hcmuxoff( MPU_HCM3_GP, HCMxB_Relay, HCMUX_WAIT_OFF);		// SB
	hcmuxoff( MPU_HCM3_GP, HCMxC_Relay, HCMUX_WAIT_OFF );		// SC
	lwait(3 MS );	// for CBIT relays

	CPP_TT_LOGGING_v2(1, 0, _DSIndex, testName); //stop TestTime Logging
	delete[] testName; testName = NULL; // Good practice to prevent dangling pointers.
	
	return		( msSiteStat( MS_ALL ) );

} // END_ETS_PRGFLOW_FUNC
