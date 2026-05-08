#include	"includes.h"


//============================================================================================================================
//	NOTES:	 1)	shutdown() can use the arrays in "global_vars.h" to reference the pins of the test-site being failed.   
//				Instead of "hard-coding" constants for each site -- for eaxmple:
//
//					if( site == 1 )
//					{
//						apu12set( VBB_APU_S1, ...
//							:
//					}
//					if( site == 2 )
//					{
//						apu12set( VBB_APU_S21, ...
//							:
//					}
//						:
//					if( site == 4 )
//					{
//						apu12set( VBB_APU_S4, ...
//							:
//					}
//
//				...simply use the array-reference for the pin in a single instance of code that addresses any test-site:
//
//					apu12set( VBBa[site], ...
//						:
//
//			 2) We can use "OnFailSite()" for the general shut-down routine as well (for when testing is complete and sites
//				are still passing).  The resource-table holds the group-number references for the pins in the 'NUM_SITES'
//				column.  Explicitly call "OnFailSite( NUM_SITES );" or "OnFailSite( MS_ALL );" from "OnTestCompletion()" to
//				have the remaining devices systematically powered-down -- again using the single instance of "clean shut-down"
//				code.
//
//			 3)	If there is a "special" ordering of resource shut-down that needs to be followed for failures during some
//				particular test(s), you can key off <curTestNo> and/or <curSubTestNo> to branch to alternative shut-down code.
//
//			 4)	This hardware has no per-site controls on the CBIT or GPK/GPM relays, so you cannot manage cbits or gpr relays
//				in a per-site fail-mode shut-down.  When <site> is given as NUM_SITES or MS_ALL, however, you know that the
//				testing is complete and you can now manage PIB/DUT hardware relays.
//
//			 4) Be sure to add any new resource references in "global_vars.h" and "externs.h"; find the "Tables of resources"
//				comment-header in the file for more information.
//
int shutdown( int site )
{
	int curTestNo = SetTestNumber(-1);			// Retreive "locator" within test-flow where failure occurred
	int curSubTestNo = SetSubTestNumber(-1);	//  in case there is flow-dependent shut-down required
	int dsite = site;							

	if( site == MS_ALL )						// Single shut-down routine for either failed-sites or end-of-test
		site = NUM_SITES;						// Use tables from "global_vars.h/externs.h" and use <site> for table-indexing 
	else if( site == NUM_SITES )				//  and use <dsite> for DPIN site-ID option
		dsite = MS_ALL;

	
	int ret = configcheck(CONFIG_APU12_BRD);

	// Generic one size fit all time consuming shutdown
	int list_apu0[] = {APU0, APU24, APU48, APU72};
	int list_apu1[] = {APU1, APU25, APU49, APU73};
	int list_apu2[] = {APU2, APU26, APU50, APU74};
	int list_apu3[] = {APU3, APU27, APU51, APU75};
	int list_apu4[] = {APU4, APU28, APU52, APU76};
	int list_apu5[] = {APU5, APU29, APU53, APU77};
	int list_apu6[] = {APU6, APU30, APU54, APU78};
	int list_apu7[] = {APU7, APU31, APU55, APU79};
	int list_apu8[] = {APU8, APU32, APU56, APU80};
	int list_apu9[] = {APU9, APU33, APU57, APU81};
	int list_apu10[] = {APU10, APU34, APU58, APU82};
	int list_apu11[] = {APU11, APU35, APU59, APU83};
	int list_apu12[] = {APU12, APU36, APU60, APU84};
	int list_apu13[] = {APU13, APU37, APU61, APU85};
	int list_apu14[] = {APU14, APU38, APU62, APU86};
	int list_apu15[] = {APU15, APU39, APU63, APU87};
	// NO APU16 group??
	int list_apu17[] = {APU17, APU41, APU65, APU89};
	int list_apu18[] = {APU18, APU42, APU66, APU90};
	int list_apu19[] = {APU19, APU43, APU67, APU91};
	int list_apu20[] = {APU20, APU44, APU68, APU92};
	int list_apu21[] = {APU21, APU45, APU69, APU93};
	int list_apu22[] = {APU22, APU46, APU70, APU94};
	int list_apu23[] = {APU23, APU47, APU71, APU95};




	switch( curTestNo )							// If needed, tailor the shutdown based upon the test/subtest that failed...
	{
	case INITIALIZE:
		// no resources have been used -- nothing to do to the tester(?)
		break;

	case SUPPLY_CURRENTS:
	case SUPPLY_CURRENTS2:
		apu12set( A491061 ? ENABLEa[site] : RESETNa[site],														// 49107 uses RESETn & 49106 uses ENABLE to signal "power-up asleep" mode
							  APU12_FV, DIG_LO, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );						// RESETn/ENABLE driven low for sleepy power-up
		if( inrange( 606, curSubTestNo, 610 ) )
		{	// APU powered
			apu12setcapload( VBBa[site], APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_MAX, 100, 2.3), APU12_PIN_TO_VI );
			sp100setcapload( VREGs[site], SP_FV, 0.0, SP_30V, SP_100MA, Tramp( VREG_VQUIET, 100, 2.3) );
			sp100setcapload( VCPs[site], SP_FV, 0.0, SP_30V, SP_100MA, Tramp( VREG_VQUIET, 100, 2.3) );
			lwait( 5 MSEC );
			apu12set( VBBa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			sp100set( VREGs[site], SP_OFF, 0, SP_30V, SP_100MA );
			sp100set( VCPs[site], SP_OFF, 0, SP_30V, SP_100MA );

			dpinforce( "SPI_BUS", "----", DIG_HI, DIG_LO, dsite );

			qmsset( SDOq[site], QMS_OFF, QMS_10KHZ );
		}
		else
		{	// SPU powered
			sp100setcapload( VBBs[site], SP_FV, 0.0, SP_100V, SP_500MA, 5*Tramp( VBB_MAX, 500, 2.3) );			// VBB	- SPU forcing 4.5 to 50 V
			if( product == A491071_5 || product == A491071_3 || product == A491071 )
				sp100setcapload( SPU_Cs[site], SP_FV, 0.0, SP_100V, SP_500MA, 5*Tramp( VBB_MAX, 500, 2.3) );		// VBRG	- SPU forcing 4.5 to 50 V
			lwait( 5 MSEC );
			sp100set( VBBs[site], SP_OFF, 0, SP_100V, SP_10MA );
			if( product == A491071_5 || product == A491071_3 || product == A491071 )
				sp100set( SPU_Cs[site], SP_OFF, 0.0, SP_100V, SP_500MA );
		}
		if( product == A491061 )
		{
			apu12set( OORa[site], APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );						// VIO & OOR  - APU forcing  3V @100mA
			apu12set( VIOa[site], APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );						// VIO & OOR  - APU forcing  3V @100mA
			apu12set( OORa[site], APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( VIOa[site], APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
		}
		apu12set( A491061 ? ENABLEa[site] : RESETNa[site],														// 49107 uses RESETn & 49106 uses ENABLE to signal "power-up asleep" mode
							  APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );							// RESETn/ENABLE driven low for sleepy power-up
		break;

	
	case INPUT_LOGIC_VOLTAGE_THRESHOLDS:
		// To shut down everthing that I have used
		if (site == NUM_SITES)
		{
			int stop = MS_SITE4;

			if (ret == 8) // 8 ISOCOMM channels for a half system 
				stop = MS_SITE2;

			for (int iCounter = MS_SITE1; iCounter <= stop; iCounter++)
			{
				//---------------------------------AMTC -----------------------------//
				apu12set( HAa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( HBa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( HCa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

				apu12set( LAa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( LBa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( LCa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

				apu12set( SCKa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( SDIa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( STRNa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

				apu12set( ENABLEa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( SDOa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				lwait(5 MSEC);
				//---------------------------------AMTC end-----------------------------//

				apu12set( HAa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( HBa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( HCa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

				apu12set( LAa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( LBa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( LCa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

				apu12set( SCKa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( SDIa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( STRNa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

				apu12set( ENABLEa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( SDOa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

				if( product == A491071_5 || product == A491071_3 || product == A491071 )
				{
					apu12set( RESETNa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
					apu12set( POKa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				}
			}
		}
		else if ( (site >= MS_SITE1) && (site <= MS_SITE4) )
		{
			//---------------------------------AMTC -----------------------------//
			apu12set( HAa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( HBa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( HCa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			apu12set( LAa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( LBa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( LCa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			apu12set( SCKa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( SDIa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( STRNa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			apu12set( ENABLEa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( SDOa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			lwait(5 MSEC);
			//---------------------------------AMTC end-----------------------------//

			apu12set( HAa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( HBa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( HCa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			apu12set( LAa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( LBa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( LCa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			apu12set( SCKa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( SDIa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( STRNa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			apu12set( ENABLEa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( SDOa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			if( product == A491071_5 || product == A491071_3 || product == A491071 )
			{
				apu12set( RESETNa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( POKa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			}
		}
		break;

	case BOOTSTRAP:
		//---------------------------------AMTC -----------------------------//
		sp100set( SPU_As[site], SP_FV, 0, SP_100V, SP_10MA );
		sp100set( SPU_Cs[site], SP_FV, 0, SP_100V, SP_10MA );
		sp100adcmode( SPU_Cs[site], SP_FV, SP_MI_OFF, 1 );
		apu12set( SAa[site], SP_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( SBa[site], SP_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( SCa[site], SP_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		lwait(5 MSEC);
		//---------------------------------AMTC end-----------------------------//

		sp100set( SPU_As[site], SP_OFF, 0, SP_100V, SP_10MA );
		sp100set( SPU_Cs[site], SP_OFF, 0, SP_100V, SP_10MA );
		sp100adcmode( SPU_Cs[site], SP_MV_OFF, SP_MI_OFF, 1 );
		apu12set( SAa[site], APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( SBa[site], APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( SCa[site], APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		mcuconnect( MCU_CHLOFF, "SP100_%d", SPU_Cs[site] );
		break;

	
	
	case STB_STG_FAULTS:
		//---------------------------------AMTC -----------------------------//
		sp100set( SPU_As[site], SP_FV, 0, SP_100V, SP_500MA );
		sp100set( SPU_Bs[site], SP_FV, 0, SP_100V, SP_10MA );
		sp100set( SPU_Cs[site], SP_FV, 0, SP_100V, SP_10MA );
		sp100set( SPU_Ds[site], SP_FV, 0, SP_100V, SP_10MA );
		apu12set( LSSAa[site], APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12set( LSSBa[site], APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12set( LSSCa[site], APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		lwait(5 MSEC);
		//---------------------------------AMTC end-----------------------------//

		// EFMEA - need to turn off QMS and disconnect clock (
		qmsset( SDOq[site], QMS_OFF, QMS_10KHZ );
		if( (site==MS_SITE1 && !msSiteStat(MS_SITE2)) ||
			(site==MS_SITE2 && !msSiteStat(MS_SITE1)) ||
			(site==MS_SITE3 && !msSiteStat(MS_SITE4)) ||
			(site==MS_SITE4 && !msSiteStat(MS_SITE3)) )  
			mcuconnect( MCU_CHLOFF, "QMS%d", SDOq[site] );

		apu12set( A491061 ? ENABLEa[site] : RESETNa[site],														// 49107 uses RESETn & 49106 uses ENABLE to signal "power-up asleep" mode
							  APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );							// RESETn/ENABLE driven low for sleepy power-up

		apu12set( POKa[site], APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12set( VBBa[site], APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

		sp100set( SPU_As[site], SP_FV, 0, SP_100V, SP_500MA );
		lwait( 1 MS );		
		sp100set( SPU_As[site], SP_OFF, 0, SP_100V, SP_500MA );
		sp100set( SPU_Bs[site], SP_OFF, 0, SP_100V, SP_10MA );
		sp100set( SPU_Cs[site], SP_OFF, 0, SP_100V, SP_10MA );
		sp100set( SPU_Ds[site], SP_OFF, 0, SP_100V, SP_10MA );
		apu12set( LSSAa[site], APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12set( LSSBa[site], APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		apu12set( LSSCa[site], APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );


		break;
	
	
	case GATE_RDSON:
		//---------------------------------AMTC -----------------------------//
		sp100set( SPU_Bs[site], SP_FV, 0, SP_100V, SP_10MA );
		sp100set( SPU_Cs[site], SP_FV, 0, SP_100V, SP_10MA );
		sp100set( SPU_Ds[site], SP_FV, 0, SP_100V, SP_10MA );
		lwait(5 MSEC);
		//---------------------------------AMTC end-----------------------------//

		sp100set( SPU_Bs[site], SP_OFF, 0, SP_100V, SP_10MA );
		sp100set( SPU_Cs[site], SP_OFF, 0, SP_100V, SP_10MA );
		sp100set( SPU_Ds[site], SP_OFF, 0, SP_100V, SP_10MA );
		break;

	case CS_DCS:
	case CS_OVER_CURRENT_THRESH:
		//---------------------------------AMTC -----------------------------//
		apu12set( CS1Ma[site], APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( CS2Ma[site], APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( CS3Ma[site], APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

		apu12set( CS1Pa[site], APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( CS2Pa[site], APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( CS3Pa[site], APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

		apu12set( CS1Oa[site], APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( CS2Oa[site], APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( CS3Oa[site], APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		lwait(5 MSEC);
		//---------------------------------AMTC end-----------------------------//

		apu12set( CS1Ma[site], APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( CS2Ma[site], APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( CS3Ma[site], APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

		apu12set( CS1Pa[site], APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( CS2Pa[site], APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( CS3Pa[site], APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

		apu12set( CS1Oa[site], APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( CS2Oa[site], APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( CS3Oa[site], APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );

		qmsadcmode( CS1Oq[site], QMS_ADC_OFF );
		qmsset( CS1Oq[site], QMS_OFF, QMS_4MHZ );
		break;

	case GATE_SLEW_CURRENTS:
		sp100set( SPU_As[site], SP_OFF, 0, SP_100V, SP_500MA );
		sp100adcmode( SPU_As[site], SP_MV_OFF, SP_MI_OFF, 1 );
		sp100clamp(  SPU_As[site], SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP, SP_NOCLAMP ); //clamp to 1.4A
		dspmode( SPU_As[site], DSP_SP100, SP100_OFF );
		break;

	case CONTINUITY:
	case INPUT_LOGIC_CURRENT:
	// To shut down everthing that I have used
		if (site == NUM_SITES)
		{
			int stop = MS_SITE4;

			if (ret == 8) // 8 ISOCOMM channels for a half system 
				stop = MS_SITE2;

			for (int iCounter = MS_SITE1; iCounter <= stop; iCounter++)
			{
				//---------------------------------AMTC -----------------------------//
				apu12set( HAa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( HBa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( HCa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

				apu12set( LAa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( LBa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( LCa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

				apu12set( SCKa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( SDIa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( STRNa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

				apu12set( ENABLEa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( SDOa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

				sp100set(VBBs[iCounter], SP_FV, 0.0, SP_30V, SP_100MA );
				sp100set(OORs[iCounter], SP_FV, 0.0, SP_30V, SP_100MA );
				lwait(5 MSEC);
				//---------------------------------AMTC end-----------------------------//

				apu12set( HAa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( HBa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( HCa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

				apu12set( LAa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( LBa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( LCa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

				apu12set( SCKa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( SDIa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( STRNa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

				apu12set( ENABLEa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( SDOa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

				if( product == A491071_5 || product == A491071_3 || product == A491071 )
				{
					apu12set( RESETNa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
					apu12set( POKa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				}
				
				sp100set(VBBs[iCounter], SP_OFF, 0.0, SP_30V, SP_100MA );
				sp100set(OORs[iCounter], SP_OFF, 0.0, SP_30V, SP_100MA );

			}
		}
		else if ( (site >= MS_SITE1) && (site <= MS_SITE4) )
		{
			//---------------------------------AMTC -----------------------------//
			apu12set( HAa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( HBa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( HCa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			apu12set( LAa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( LBa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( LCa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			apu12set( SCKa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( SDIa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( STRNa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			apu12set( ENABLEa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( SDOa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			lwait(5 MSEC);
			//---------------------------------AMTC end-----------------------------//

			apu12set( HAa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( HBa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( HCa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			apu12set( LAa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( LBa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( LCa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			apu12set( SCKa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( SDIa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( STRNa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			apu12set( ENABLEa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( SDOa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			if( product == A491071_5 || product == A491071_3 || product == A491071 )
			{
				apu12set( RESETNa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( POKa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			}

			sp100set(VBBs[site], SP_OFF, 0.0, SP_30V, SP_100MA );
			sp100set(OORs[site], SP_OFF, 0.0, SP_30V, SP_100MA );

		}
		break;

	case SPI_BUS_SPEC:
	case EEPROM_PROGRAM:
	case PHASE_CURRENT:
	case BG_TRIM:
	case OSC_TRIM:
	case TEMP_SHUT_DOWN:
		// To shut down everthing that I have used
		if (site == NUM_SITES)
		{
			int stop = MS_SITE4;

			if (ret == 8) // 8 ISOCOMM channels for a half system 
				stop = MS_SITE2;

			for (int iCounter = MS_SITE1; iCounter <= stop; iCounter++)
			{
				//---------------------------------AMTC -----------------------------//
				apu12set( SDIa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( SDOa[iCounter], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				lwait(5 MSEC);
				//---------------------------------AMTC end-----------------------------//

				apu12set( SDIa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( SDOa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			}
		}
		else if ( (site >= MS_SITE1) && (site <= MS_SITE4) )
		{
			//---------------------------------AMTC -----------------------------//
			apu12set( SDIa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( SDOa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			lwait(5 MSEC);
			//---------------------------------AMTC end-----------------------------//

			apu12set( RESETNa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			apu12set( VREGa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( VBBa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			apu12set( SDIa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( SDOa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( RESETNa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		}
		break;

	case EEPROM_PROGRAM_VALUES:
	case SCAN_PRE:
	case GATE_STRESS:
		if( product == A491061 )
			dpinforce( "Enable", "-", DIG_HI, DIG_LO, MS_ALL );

		// To shut down everthing that I have used
		if (site == NUM_SITES)
		{
			int stop = MS_SITE4;

			if (ret == 8) // 8 ISOCOMM channels for a half system 
				stop = MS_SITE2;

			for (int iCounter = MS_SITE1; iCounter <= stop; iCounter++)
			{
				if( product == A491071_5 || product == A491071_3 || product == A491071 )
				{
					apu12set( RESETNa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
					apu12set( POKa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				}
				sp100set(VBBs[iCounter], SP_OFF, 0.0, SP_30V, SP_100MA );
				sp100set(VREGs[iCounter], SP_OFF, 0.0, SP_30V, SP_100MA );
				apu12set( SAa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( SBa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( SCa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( LSSAa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( LSSBa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( LSSCa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

				qmsadcmode(SDOq[site], QMS_ADC_OFF );
				qmspedestal ( SDOq[site], QMS_PED_OFF, 1.9, QMS_0p9X );
				qmsset(SDOq[site], QMS_OFF, QMS_4MHZ );
			}
		}
		else if ( (site >= MS_SITE1) && (site <= MS_SITE4) )
		{
			if( product == A491071_5 || product == A491071_3 || product == A491071 )
			{
				apu12set( RESETNa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( POKa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			}
			//---------------------------------AMTC -----------------------------//
			sp100set(VBBs[site], SP_FV, 0.0, SP_30V, SP_100MA );
			sp100set(VREGs[site], SP_FV, 0.0, SP_30V, SP_100MA );
			apu12set( SAa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( SBa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( SCa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( LSSAa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( LSSBa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( LSSCa[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			lwait(5 MSEC);
			//---------------------------------AMTC end-----------------------------//

			sp100set(VBBs[site], SP_OFF, 0.0, SP_30V, SP_100MA );
			sp100set(VREGs[site], SP_OFF, 0.0, SP_30V, SP_100MA );
			apu12set( SAa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( SBa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( SCa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( LSSAa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( LSSBa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( LSSCa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			qmsadcmode(SDOq[site], QMS_ADC_OFF );
			qmspedestal ( SDOq[site], QMS_PED_OFF, 1.9, QMS_0p9X );
			qmsset(SDOq[site], QMS_OFF, QMS_4MHZ );
		}
			//---------------------------------AMTC -----------------------------//


			apu12set( CP1a[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( CP2a[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( CP3a[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( CP4a[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( CP5a[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( CP6a[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			
			sp100set(SPU_As[site], SP_FV, 0.0, SP_30V, SP_100MA );
			sp100set(SPU_Bs[site], SP_FV, 0.0, SP_30V, SP_100MA );
			sp100set(SPU_Cs[site], SP_FV, 0.0, SP_30V, SP_100MA );
			sp100set(SPU_Ds[site], SP_FV, 0.0, SP_30V, SP_100MA );
			lwait(5 MSEC);
			//---------------------------------AMTC end-----------------------------//

			apu12set( CP1a[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( CP2a[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( CP3a[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( CP4a[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( CP5a[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( CP6a[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			mpuset( MPU_MPU[site], MPU_OFF, MPU_10V_400UA, 0.0, 0.0, 0.0 );
			sp100set(SPU_As[site], SP_OFF, 0.0, SP_30V, SP_100MA );
			sp100set(SPU_Bs[site], SP_OFF, 0.0, SP_30V, SP_100MA );
			sp100set(SPU_Cs[site], SP_OFF, 0.0, SP_30V, SP_100MA );
			sp100set(SPU_Ds[site], SP_OFF, 0.0, SP_30V, SP_100MA );
			

		break;
	
	case CS_TRANS:
		qmsset(CS1Oq[site], QMS_OFF, QMS_4MHZ );
		qmspedestal ( CS1Oq[site], QMS_PED_OFF, 1.9, QMS_0p9X );
		qmsadcmode(CS1Oq[site], QMS_ADC_OFF );
		break;
	case SCAN:
	case VREG:
	case UNDER_VOLTAGE:
	case GATEUV:
		if (site == NUM_SITES)
		{
			int stop = MS_SITE4;

			if (ret == 8) // 8 ISOCOMM channels for a half system 
				stop = MS_SITE2;

			for (int iCounter = MS_SITE1; iCounter <= stop; iCounter++)
			{
				if( product == A491061)
					apu12set( VIOa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				else
				{
					apu12set( RESETNa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
					apu12set( VIOa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				}
				apu12set( VREGa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( SDOa[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				sp100set(VBBs[iCounter], SP_OFF, 0.0, SP_30V, SP_100MA );
			}
		}
		else if ( (site >= MS_SITE1) && (site <= MS_SITE4) )
		{
			if( product == A491061)
				apu12set( VIOa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			else
			{
				apu12set( RESETNa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( POKa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			}
			apu12set( VREGa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( SDOa[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			sp100set(VBBs[site], SP_OFF, 0.0, SP_30V, SP_100MA );
		}
		break;

	case GATE_DRIVER_TIMING:
	case QUALIFY_TIME:
	case PREBAKE_CHECK:
	case POST_CONTINUITY:
	default:									// ... otherwise, use a "one size fits all" shutdown

	if (site == NUM_SITES)
		{
			int stop = MS_SITE4;

			if (ret == 8) // 8 ISOCOMM channels for a half system 
				stop = MS_SITE2;

			for (int iCounter = MS_SITE1; iCounter <= stop; iCounter++)
			{
				apu12set( list_apu0[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( list_apu1[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( list_apu2[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( list_apu3[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( list_apu4[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( list_apu5[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( list_apu6[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( list_apu7[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

				apu12set( list_apu8[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( list_apu9[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( list_apu10[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( list_apu11[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( list_apu12[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( list_apu13[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( list_apu14[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( list_apu15[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

				apu12set( list_apu17[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( list_apu18[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( list_apu19[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( list_apu20[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( list_apu21[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( list_apu22[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( list_apu23[iCounter], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

				sp100set(SPU_As[iCounter], SP_OFF, 0.0, SP_30V, SP_100MA );
				sp100set(SPU_Bs[iCounter], SP_OFF, 0.0, SP_30V, SP_100MA );
				sp100set(SPU_Cs[iCounter], SP_OFF, 0.0, SP_30V, SP_100MA );
				sp100set(SPU_Ds[iCounter], SP_OFF, 0.0, SP_30V, SP_100MA );

				mpuset(MPU_MPU[iCounter], MPU_OFF, MPU_10V_400MA, 0.0, 0.0, 0.0 );

			}
		}
		else if ( (site >= MS_SITE1) && (site <= MS_SITE4) )
		{
			//---------------------------------AMTC -----------------------------//
			apu12set( list_apu0[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu1[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu2[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu3[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu4[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu5[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu6[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu7[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			apu12set( list_apu8[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu9[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu10[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu11[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu12[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu13[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu14[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu15[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			apu12set( list_apu17[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu18[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu19[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu20[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu21[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu22[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu23[site], APU12_FV, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			sp100set(SPU_As[site], SP_FV, 0.0, SP_30V, SP_100MA );
			sp100set(SPU_Bs[site], SP_FV, 0.0, SP_30V, SP_100MA );
			sp100set(SPU_Cs[site], SP_FV, 0.0, SP_30V, SP_100MA );
			sp100set(SPU_Ds[site], SP_FV, 0.0, SP_30V, SP_100MA );

			
			lwait(5 MSEC);
			//---------------------------------AMTC end-----------------------------//
			apu12set( list_apu0[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu1[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu2[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu3[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu4[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu5[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu6[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu7[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			apu12set( list_apu8[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu9[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu10[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu11[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu12[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu13[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu14[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu15[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			apu12set( list_apu17[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu18[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu19[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu20[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu21[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu22[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( list_apu23[site], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

			sp100set(SPU_As[site], SP_OFF, 0.0, SP_30V, SP_100MA );
			sp100set(SPU_Bs[site], SP_OFF, 0.0, SP_30V, SP_100MA );
			sp100set(SPU_Cs[site], SP_OFF, 0.0, SP_30V, SP_100MA );
			sp100set(SPU_Ds[site], SP_OFF, 0.0, SP_30V, SP_100MA );

			mpuset(MPU_MPU[site], MPU_OFF, MPU_10V_400MA, 0.0, 0.0, 0.0 );
	}

	break;

	}
	if( site == NUM_SITES )
	{
		// Final shutdown (for all working sites)...
		apu12setcapload( VBBa[MS_SITE1], APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_MAX, 100, 2.3), APU12_PIN_TO_VI );
		apu12setcapload( VBBa[MS_SITE2], APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_MAX, 100, 2.3), APU12_PIN_TO_VI );
		
		if (ret > 8)
		{
			apu12setcapload( VBBa[MS_SITE3], APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_MAX, 100, 2.3), APU12_PIN_TO_VI );
			apu12setcapload( VBBa[MS_SITE4], APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_MAX, 100, 2.3), APU12_PIN_TO_VI );
		}

		apu12setcapload( VREGa[MS_SITE1], APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_MAX, 100, 2.3), APU12_PIN_TO_VI );
		apu12setcapload( VREGa[MS_SITE2], APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_MAX, 100, 2.3), APU12_PIN_TO_VI );
		if (ret > 8)
		{
			apu12setcapload( VREGa[MS_SITE3], APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_MAX, 100, 2.3), APU12_PIN_TO_VI );
			apu12setcapload( VREGa[MS_SITE4], APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_MAX, 100, 2.3), APU12_PIN_TO_VI );
		}
		lwait( 5 MSEC );
		apu12set( VBBa[MS_SITE1], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( VBBa[MS_SITE2], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		if (ret > 8)
		{

			apu12set( VBBa[MS_SITE3], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( VBBa[MS_SITE4], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		}	

		apu12set( VREGa[MS_SITE1], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		apu12set( VREGa[MS_SITE2], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

		if (ret > 8)
		{
			apu12set( VREGa[MS_SITE3], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( VREGa[MS_SITE4], APU12_OFF, 0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
		}
		dpinforce( "SPI_BUS", "----", DIG_HI, DIG_LO, dsite );

		if( product == A491061 )
		{
			apu12set( OORa[MS_SITE1], APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );				
			apu12set( OORa[MS_SITE2], APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );		
			if (ret > 8)
			{

				apu12set( OORa[MS_SITE3], APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );				
				apu12set( OORa[MS_SITE4], APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );				
			}

			apu12set( VIOa[MS_SITE1], APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );				
			apu12set( VIOa[MS_SITE2], APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );				
			if (ret > 8)
			{

				apu12set( VIOa[MS_SITE3], APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );				
				apu12set( VIOa[MS_SITE4], APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );				
			}

			apu12set( OORa[MS_SITE1], APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( OORa[MS_SITE2], APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
			if (ret > 8)
			{

				apu12set( OORa[MS_SITE3], APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( OORa[MS_SITE4], APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
			}

			apu12set( VIOa[MS_SITE1], APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
			apu12set( VIOa[MS_SITE2], APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
			
			if (ret > 8)
			{
				apu12set( VIOa[MS_SITE3], APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
				apu12set( VIOa[MS_SITE4], APU12_OFF, 0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
			}
		}
		apu12set( A491061 ? ENABLEa[site] : RESETNa[site],											
							  APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );					

		cbita_open( 0xFFFF );
		cbitb_open( 0xFFFF );
		cbitc_open( 0xFFFF );
		cbitd_open( 0x7FFF );		// leave C63_GPR_EN closed

		gprclear( );

		hcmuxclr();		
		
		matsiteclr( MS_ALL );

		lwait(2 MSEC);
		Setup_Clks();
		// Setup to default frequency of the digital clocks
		dpinperiod( (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_10MHZ)) );
		mcuconnect( MCU_CHLOFF, "ALL", 0 );
	}
	dpindisconnect( dsite, NULL );

	return site;
}


/*==========================================================================
FUNCTION:		Operator_Dialog_and_Pds_Init()
				
DESCRIPTION		run the operator dequeue up panels and load the pds datasheet

CREATED: 		09/19/02, L. Ziegler	
				
STATUS: 		7/31/018, sbk;	changeed to return <instructions> so they
								can be redisplayed after Allegro Driver 
								initializes
===========================================================================*/
char *Operator_Dialog_and_Pds_Init()
{
	static char	instructions[60];

	location = (TEST_FLOOR)drv.SelectTestFloor(PACKAGETEST, true);
	Dev = drv.Get_Entry("ALG_DEVICE");

	//char	*dut_option[]		= { "491061", "491071", "491071-5", "491071-3" };
	char	*dut_option[]		= { "491061" };
	char	*temp_option[]		= { "25", "-42", "152"  };
	char	*ft_limits[]		= { "6400 HOT TEST 1ST PASS", "6405 CI-INLINE HOT TEST 1ST PASS", "6600 COLD TEST 1ST PASS", "6605 CI-INLINE COLD TEST 1ST PASS", "6200 AMBIENT 1ST PASS"};
	char	*probe_options[]	= { "Pre-Bake", "Post-Bake 1", "Post-Bake 2" };
	char	*dsc_options[]		= { "BA", "DA" };
	char	*cas_option[]		= { "10495" };
	char	*package_option[]	= {	"JP" };


	BOOL	retry		= FALSE;
	int		i,
			retval,
			site,
			count;
	char	message[350], temp[100];
	HANDLER		mask[5];
	data_packet	configuration_data;
	
	SetTestMainVariable		( CONVERTUNITS, FALSE);
	SetDlogSort				( BY_PROGFLOW	);
	
	////do {
		/////////////////////////////////////////////////////////////////////////////
		//	LOCATION
		/////////////////////////////////////////////////////////////////////////////
	
		////location = PACKAGETEST;

		////if( location == PROBETEST )
		////{
		////	mask[0] = HANDTEST;
		////	mask[1] = TELP8GPIB;

		////	configuration_data = drv.Configure_popups(	dut_option,			_countof(dut_option),	// Product Number
		////												NULL,				0,						// package
		////												NULL,				0,						// CAS
		////												NULL,				0,						//dsc_options,		_countof(dsc_options),	// DSC
		////												mask,				2,						// Handler
		////												temp_option,		_countof(temp_option),	// Temp
		////												probe_options,		_countof(probe_options)	// Pass Options
		////											  );

		////	probe_pass	= (PROBE_PASS) (configuration_data.Select_Pass_Option+1);
		////	//dsc			= (DSC) (configuration_data.Select_DSC_Option+1);
		////	dsc = DA;
		////	limits = FT_LIMITS;
		////}		
		////else	
		////{
			mask[0] = HANDTEST;
			mask[1] = MT9510;
			
		product		= (PRODUCT)(drv.SelectProduct(dut_option, sizeof(dut_option)/sizeof(char*)) +1 );
		int pack	= drv.SelectPackage(package_option, sizeof(package_option)/sizeof(char*));
		int casss	= drv.SelectCAS(cas_option, sizeof(cas_option)/sizeof(char*));

			
			configuration_data = drv.Configure_popups(	NULL,				0,		// Product Number
														NULL,				0,						// package
														NULL,				0,						// CAS
														NULL,				0,						//dsc_options,		_countof(dsc_options),	// DSC
														mask,				2,						// Handler
														temp_option,		_countof(temp_option),	// Temp
														ft_limits,			_countof(ft_limits) );	// Pass Options


		////}
		temperature = (TEMPER) (configuration_data.Select_Temp_Option+1);
		Handler2Use = configuration_data.Select_Handler_Option;
		limits	= (TESTLIMITS) (configuration_data.Select_Operation_Option+1);
		////product		= (PRODUCT) (configuration_data.Select_Product_Option+1);


	if(limits == 3)
		limits =FT_LIMITS;

	if(limits == 4 || limits == 5)
		limits =CI_LIMITS;

		switch (product)
		{
			case A491061:	cas = CAS10495; break;
			case A491071:	cas = CAS10161; break;
			case A491071_5: cas = CAS11528; break;
			case A491071_3: cas = CAS11529;
		}
		//cas			= ( (product == A491061)? CAS10495 : CAS10161 );

		//dsc			= (DSC) (configuration_data.Select_DSC_Option+1);
		dsc = DA;

		if( product == A491061 )
		{
			sprintf( message, "Product = 491061 \n" );
			prodCode = 491061;
		}
		else if( product == A491071 )
		{
			sprintf( message, "Product = 491071 \n" );
			prodCode = 491071;
		}
		else if( product == A491071_5 )
		{
			sprintf( message, "Product = 491071-5 \n" );
			prodCode = 491071;
		}
		else if( product == A491071_3)
		{
			sprintf( message, "Product = 491071-3 \n" );
			prodCode = 491071;
		}
		else
		{
			sprintf( message, "Product = ???? \n" );
			prodCode = -1;
		}

		if( dsc == AA )
			sprintf( temp, "DSC = AA \n" );
		else 		
			sprintf( temp, "DSC = DAA \n" );	
		strcat( message, temp);

		if( location == PROBETEST )
			sprintf( temp, "Location = Probe \n" );
		else 		
			sprintf( temp, "Location Packagetest \n" );	
		strcat( message, temp);
			
		if( Handler2Use == MT9510 )
			sprintf( temp, "Handler = MT9510 \n" );
		else if ( Handler2Use == RASCO2000TTL )
			sprintf( temp, "Handler = RASCO2000 TTL \n" );
		else if ( Handler2Use == RASCO2000 )
			sprintf( temp, "Handler = RASCO2000 GPIB \n" );
		else if ( Handler2Use == TELP8GPIB )
			sprintf( temp, "Prober = TelP8\\Precio GPIB \n" );
		else 
			sprintf( temp, "Manual / Handsocket \n" );
		strcat( message, temp);

		if( temperature == COLD && location == PROBETEST )
			sprintf( temp, "Temperature = Cold -40C \n" );
		else if ( temperature == COLD )	
			sprintf( temp, "Temperature = Cold -42C \n" );
		else if ( temperature == HOT )
			sprintf( temp, "Temperature = Hot 152 \n" );
		else 
			sprintf( temp, "Temperature = Ambient \n" );

		strcat( message, temp);

		if( location == PROBETEST )
		{
			sprintf( temp, "Limits = Probe Limits \n" );
			if( probe_pass == PREBAKE )
			{
				sprintf( temp, "1st Pass PRE-Bake \n" );
				if ( temperature == ROOM )
				{
					strcat( message, temp);
					sprintf( temp, "Room temp setup check before cold probe");
				}
			}
			else if( probe_pass == POSTBAKE1 )
				sprintf( temp, "2nd Pass POST-Bake \n" );
			else
				sprintf( temp, "2nd Pass POST-Bake \n" );
		}
		else if ( limits == FT_LIMITS )
			sprintf( temp, "Limits = FT Limits \n" );
		else 
			sprintf( temp, "Limits = CI Limits \n" );

		strcat( message, temp);

		sprintf( temp, "\n Is this correct? \n" );

		strcat( message, temp);

if(Dev == "")
	{
		retval = etsMessageBox( message, MB_YESNO );


	
	if( Handler2Use != HANDTEST )
	{
		if( product == A491061 && Handler2Use != MT9510 && location != PROBETEST ) 
		{
			sprintf( message, "Are you sure? \n JP package QFP doesn't go in RASCO handler!");
			retval = etsMessageBox( message, MB_YESNO );
		}
		else if( (product == A491071_5 || product == A491071_3 || product == A491071) && Handler2Use == MT9510 && location != PROBETEST ) 
		{
			sprintf( message, "Are you sure? \n EV package QFN doesn't go in MT9510 handler!");
			retval = etsMessageBox( message, MB_YESNO );
		}
		else if ((location == PROBETEST) && (temperature == COLD) && (probe_pass == POSTBAKE1 || probe_pass == POSTBAKE2))
		{
			sprintf( message, "Are you sure? \n Post Bake Production should be room temperature!");
			retval = etsMessageBox( message, MB_YESNO );
		}
	}

	if( retval == IDYES )
		retry = FALSE;
	else
		retry = TRUE;
	}	
	////} while( retry );
		
	/////////////////////////////////////////////////////////////////////////////
	//	TEMPERATURE
	/////////////////////////////////////////////////////////////////////////////

	if( location == PROBETEST )
	{
		if (temperature == ROOM)
		{
			msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Room_Pr_LoLim,		Room_Pr_HiLim,	Units, LoFBin, HiFBin );
			for(i=0; i<DSSIZE; i++ )
			{
				LimitLo[i]=Room_Pr_LoLim[i];
				LimitHi[i]=Room_Pr_HiLim[i];
			}
			sprintf( instructions, "Ambient Probe " );
			temperature = ROOM;
		}
		else
		{
			msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Cold_Pr_LoLim,		Cold_Pr_HiLim,	Units, LoFBin, HiFBin );
			for(i=0; i<DSSIZE; i++ )
			{
				LimitLo[i]=Cold_Pr_LoLim[i];
				LimitHi[i]=Cold_Pr_HiLim[i];
			}
			sprintf( instructions, "Cold Probe " );
		}
	}
	else
	{
		if(limits != CI_LIMITS)
		{
			if (temperature == ROOM)
			{
				msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Room_FT_LoLim,		Room_FT_HiLim,		Units, LoFBin, HiFBin );
				for(i=0; i<DSSIZE; i++ )
				{
					LimitLo[i]=Room_FT_LoLim[i];
					LimitHi[i]=Room_FT_HiLim[i];
				}
			}
			else if (temperature == HOT	 )
			{
				msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Hot_FT_LoLim,		Hot_FT_HiLim,		Units, LoFBin, HiFBin );
				for(i=0; i<DSSIZE; i++ )
				{
					LimitLo[i]=Hot_FT_LoLim[i];
					LimitHi[i]=Hot_FT_HiLim[i];
				}
			}
			else if (temperature == COLD ) 
			{
				msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Cold_FT_LoLim,		Cold_FT_HiLim,		Units, LoFBin, HiFBin );
				for(i=0; i<DSSIZE; i++ )
				{
					LimitLo[i]=Cold_FT_LoLim[i];
					LimitHi[i]=Cold_FT_HiLim[i];
				}
			}
		}
		// Limits = CI Limits
		else
		{
			if (temperature == ROOM ) 
			{
				msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Room_CI_LoLim,		Room_CI_HiLim,		Units, LoFBin, HiFBin );
				for(i=0; i<DSSIZE; i++ )
				{
					LimitLo[i]=Room_CI_LoLim[i];
					LimitHi[i]=Room_CI_HiLim[i];
				}
			}
			else if (temperature == HOT  ) 
			{
				msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Hot_CI_LoLim,		Hot_CI_HiLim,		Units, LoFBin, HiFBin );
				for(i=0; i<DSSIZE; i++ )
				{
					LimitLo[i]=Hot_CI_LoLim[i];
					LimitHi[i]=Hot_CI_HiLim[i];
				}
			}
			else //	(temperature == COLD  or COLDER ) 
			{
				msLogResultInit	( TestNmbr, SubTestNmbr, DLogDesc, DFormat, Cold_CI_LoLim,		Cold_CI_HiLim,		Units, LoFBin, HiFBin );
				for(i=0; i<DSSIZE; i++ )
				{
					LimitLo[i]=Cold_CI_LoLim[i];
					LimitHi[i]=Cold_CI_HiLim[i];
				}
			}
		}
	}
		
	if( product == A491061 )
		sprintf( instructions, "491061  " );
	else if( product == A491071 )
		sprintf( instructions, "491071" );
	else if( product == A491071_5 )
		sprintf( instructions, "491071-5" );
	else if( product == A491071_3 )
		sprintf( instructions, "491071-3" );
	else
		sprintf( instructions, "????" );

	if( dsc == AA )
		strcat( instructions, "   AAA   ");
	else
		strcat( instructions, "   DAA   ");

	if( location == PROBETEST )
		strcat( instructions, "  Probe  ");
	else
		strcat( instructions, "  Package Test  ");

	if( temperature == COLD )
		strcat( instructions, "   COLD  ");		
	else if ( temperature == HOT )
		strcat( instructions, "   HOT(152C)  ");		
	else 
		strcat( instructions, "   ROOM  ");	

	if ( limits == FT_LIMITS && location == PACKAGETEST )
		strcat( instructions, "   FT LIMITS" );
	else if ( limits == CI_LIMITS && location == PACKAGETEST )
		strcat( instructions, "   CI LIMITS" );	

//	drv.Initialize();	// moved to after FT_and_EEPROM_setup

	drv.Immediate_EEPROM_Reset( FALSE, TRUE, "491061", "NA" );
	Get_Hardware_SN( true );
	HW_Change = false;
	HW_first = true;

	SetOperatorInstruction( 1, instructions);

	return( instructions ); 
}	// End of Operator_Dialog_and_Pds_Init()


/*===========================================================================
FUNCTION:		Initialize_Hardware()

DESCRIPTION:	Setup at job load time

CREATED:		29 Aug 2011 DKatz

STATUS:			complete
===========================================================================*/
void Initialize_Hardware()
{
	cbitclose(C63_GPR_EN);
	gprclear();
	
	dspmode( SPU_A_SPU_GP, DSP_SP100, SP100_OFF );
	dspmode( SPU_B_SPU_GP, DSP_SP100, SP100_OFF );
	dspmode( SPU_C_SPU_GP, DSP_SP100, SP100_OFF );
	dspmode( SPU_D_SPU_GP, DSP_SP100, SP100_OFF );
	

}	// End of Initialize_Hardware()


/*==========================================================================
FUNCTION:		Get_Hardware_SN()
				
DESCRIPTION		The purpose of this function is setup the Allegrodriver to 
				read the serial numbers for the probe card, DIB and MT9510
				DUT card. NOTE: This function can only be called after the 
				test location and handler is chosen.

CREATED: 		06/8/04, J. Butland
				
STATUS: 		
===========================================================================*/
BOOL Get_Hardware_SN(bool first_check)
{
	if (location==PROBETEST)
	{
		EEPROM_UPIB = drv.Immediate_EEPROM_Read( "0002859", "PRB_PIB", -1, first_check, -1 );
		EEPROM_PRB = drv.Immediate_EEPROM_Read( "0002752", "PRB_CRD", -1, first_check, 1 );
	}
	else
	{
		if( product == A491061 )
			EEPROM_PIB = drv.Immediate_EEPROM_Read( "0003243", "PIB", -1, first_check, -1 );
		else
			EEPROM_PIB = drv.Immediate_EEPROM_Read( "0002873", "PIB_107", -1, first_check, -1 );
	}

	return TRUE;
}


/*===========================================================================
FUNCTION:		Plot_Options_Init()

DESCRIPTION:	

CREATED:		

STATUS:		
===========================================================================*/
void Plot_Options_Init() 
{
	SetUserSwitches( (FORCE_SIM | FORCE_TRIM | CLEAR_EEPROM | SET_FAKE_XY_IN_FT | PROBE_GRnR ), 0 );

	SetGlobalSwitchName( FORCE_SIM			, "Force Sim" );
	SetGlobalSwitchName( FORCE_TRIM			, "Force Trim" );
	SetGlobalSwitchName( CLEAR_EEPROM		, "Clear EEPROM" );
	SetGlobalSwitchName( PLOT_GRAPHS		, "Plot Graphs" );
	SetGlobalSwitchName( SPI_MONITORS		, "Monitor SPI I/O" );
	SetGlobalSwitchName( SET_FAKE_XY_IN_FT	, "Fake XY in FT" );
	SetGlobalSwitchName( PROBE_GRnR			, "Probe GR&R" );
}


/*==========================================================================
FUNCTION:			namesetl()
				
DESCRIPTION:		Extension to "nameset()" utility, taking a list of
					resource/name pairs. meant to override the current
					names of resources that perform multiple functions
					over the course of a test.

					If a resource-entry in a pair represents a defined
					group of resources, the inidivdual resources that 
					comprise the group will be named as weel (with the
					suffix "_S#" appended to the specified name).  The group
					must be found in the <pResourceTable> variable, which 
					contains pointers to the individual arrays that make the
					associations between the per-site resource-numbers and
					the group-numbers.  This table also specifies the type
					of resource being named, with the addition of the 6th
					"column" in the array, following the 5th column con-
					taining the group-number.

					Upon first call, the array of pointers to the resource
					arrays is sorted for subsequent binary-searched for im-
					proved look-up speed.  The table of pointers is sorted
					by resource-type, then group number.

					This function will save/restore any currently assigned 
					names (at the cost of test-time) by default.  An option-
					al argument to the function will disable that.
===========================================================================*/
//
//	Sorting/finding function for "bsearch()" used in "namesetl()" below
//
#define	NAME_TYPE		(NUM_SITES+1)
#define	GROUP_ID		(NUM_SITES)

int namesetCompare(int *p1[], int *p2[])
{
///	etsprintf( "S1: %d, S2: %d, S3: %d, S4: %d, GP: %d, Type: %d ...compared to... ", (*p1)[0], (*p1)[1], (*p1)[2], (*p1)[3], (*p1)[4], (*p1)[5] );
///	etsprintf( "S1: %d, S2: %d, S3: %d, S4: %d, GP: %d, Type: %d\n",  (*p2)[0], (*p2)[1], (*p2)[2], (*p2)[3], (*p2)[4], (*p2)[5] );

	if( (*p1)[NAME_TYPE] != (*p2)[NAME_TYPE] )	return (*p1)[NAME_TYPE] - (*p2)[NAME_TYPE];
	if( (*p1)[GROUP_ID]  != (*p2)[GROUP_ID] )	return (*p1)[GROUP_ID]  - (*p2)[GROUP_ID];

	// if we got here, they match; if not, we responded with p1 "lower" than p2, or vice versa
	return 0;
}
//
int namesetl( namesetEntry_t *pNamesetEntries, int entryCnt, bool saveAndRestoreEntry )
{
	int				**pElement;
	int				i, site;
	char			buf[BUFSIZ];
	int				*pKey = (int *)_malloca( sizeof(int) * (NUM_SITES + 2) );
	static bool		beenSorted = false;

	// NOTE:	<saveAndRestoreEntry> has not been implemented at this time.  The plan is that, if set to 'true', existing names for the
	//			resources would be saved somewhere and could be restored (perhaps with a call specifying NULL as the <pNamesetEntries>)

	if( !beenSorted )
	{
		qsort( pResourceTable, numberOfResourcesInTable, sizeof(int *), (int (__cdecl *)(const void *,const void *))namesetCompare );
		beenSorted = true;
	}

	for( i = 0; i < entryCnt; ++i )
	{
		pKey[GROUP_ID] = pNamesetEntries[i].rsrc_or_grpID;
		pKey[NAME_TYPE] = pNamesetEntries[i].rsrcType;

		pElement = (int **)bsearch( &pKey, pResourceTable, numberOfResourcesInTable, sizeof(int *), (int (__cdecl *)(const void *,const void *))namesetCompare );
		if( pElement )
		{
		///	etsprintf( "FOUND: S1: %d, S2: %d, S3: %d, S4: %d, GP: %d, Type: %d\n",  (*pElement)[0], (*pElement)[1], (*pElement)[2], (*pElement)[3], (*pElement)[4], (*pElement)[5] );
			for( site = 0; site < NUM_SITES; ++site )
			{
				sprintf( buf, "%s_S%d", pNamesetEntries[i].pRootName, site+1 );
			///	etsprintf( "Naming %d type: rsrc# %d: site # %d Name: %s\n", (*pElement)[NAME_TYPE], (*pElement)[site], site, buf );
				nameset( (*pElement)[NAME_TYPE], (*pElement)[site], buf );
			}	
		///	nameset( NAME_GROUP, (*pElement)[GROUP_ID], pNamesetEntries[i].pRootName );	// Groups should already be named
		}
		else
		{
			sprintf( buf, "%s: Group %d not found when trying to name \"%s\" pins", __FUNCTION__, pNamesetEntries[i].rsrc_or_grpID, pNamesetEntries[i].pRootName );
			etswarning( buf );
		}
	}

	return i;
}


/*==========================================================================
FUNCTION:			get_register_default()
				
DESCRIPTION:		Returns the default register value for the current CAS
					and product, for the given type and register-number.
===========================================================================*/
//
//	Sorting/finding function for "bsearch()" used in "get_register_default()" below
//
int registerCompare( registerDefaults *p1, registerDefaults *p2 )
{
	if( p1->cas			!= p2->cas )		 return p1->cas			- p2->cas;			// sort by CAS...
	if( p1->registerSet != p2->registerSet ) return p1->registerSet - p2->registerSet;	// ...then by register type (CUSTOMER_WRITE vs.TEST_WRITE)
	if( p1->address		!= p2->address )	 return p1->address		- p2->address;		// ...then by register number
	
	// if we got here, they match; if not, we responded with p1 "lower" than p2, or vice versa
	return 0;	
}
//
//	"get_register_default()" looks up the default register value that has been specified in the <regDefs_49106> or <regDefs_49107>
//	table (as set in the <product> variable) for the current CAS and the requested register-type (CUSTOMER_WRITE vs TEST_WRITE) and 
//	register-number.  The first time it is called, it will sort the table for subsequent binary searches to greatly improve the
//	speed of look-ups.
//
//	If called with an invalid <product> value, 0xFFFF is returned after throwing a fatal error
//
UWORD get_register_default( int regNo, int regType )
{
	static registerDefaults *pTables[] =	{ regDefs_49106,	regDefs_49107, regDefs_49107_5, regDefs_49107_3 };
	static size_t tableLengths[] =			{ regDefsCnt_49106,	regDefsCnt_49107, regDefsCnt_49107_5, regDefsCnt_49107_3  };
	static bool beenSorted = false;

	registerDefaults mySearchKey = { cas, regType, regNo }, *pTable, *pElement;
	size_t	tableLen;
	UWORD	defVal = 0x000;

	if( !inrange( A491061, product, A491071_3 ) )
	{
		etsfatalerror( "PRODUCT was incorrectly specified in " __FUNCTION__ );
		return 0xFFFF;
	}

	pTable = pTables[product-1];
	tableLen = tableLengths[product-1];

	if( !beenSorted )
	{
		qsort( pTable, tableLen, sizeof(registerDefaults), (int (__cdecl *)(const void *,const void *))registerCompare );
		beenSorted = true;
	}

	pElement = (registerDefaults *)bsearch( &mySearchKey, pTable, tableLen, sizeof(registerDefaults), (int (__cdecl *)(const void *,const void *))registerCompare);
	if( pElement ) 
		defVal = pElement->content;

	return defVal;
}

/*==========================================================================
FUNCTION:			set_alarms()
				
DESCRIPTION:		Sets up the alarms
===========================================================================*/
void set_alarms()
{
	alarmset( ALARM_ALL, ON );
	alarmset( ALARM_TEMPERATURE, OFF );	// keep APU12 temperature alarm off 
}

/*==========================================================================
FUNCTION:			Tramp()
				
DESCRIPTION:		Return the 'capload time (in ms) given the delta-V, the
					max current (in ma -- based on current range of the
					esource), and the Cbypass value (in uF)
===========================================================================*/
double Tramp( double dV_V, double I_ma, double Cbypass_uF )
{
	// minumum time is 5 (points) * 7us/point * #of VIs (NUM_SITES)
	double Tmin = 5 * 12e-6 * NUM_SITES;								// in sec (7e-6 is typical Tfastipow)

	// i = C*dV/dT => dT = C*(dV/I), dT in secs, dV in volts, C in F and i in amps
	double Treq = (Cbypass_uF * 1e-6) * (dV_V / (I_ma * 1e-3) );	// in sec

	return 1e3 * max( Tmin, Treq );	// in msec						// choose highest of Tmin and computed Trequired
}

/************************************************************************
*	This function will take three double values, find the min and max	*
*	and return the differnce between them								*
*																		*
*************************************************************************/
double T_Diff(double A, double B, double C)
{
	double min, max;

	if (A > B)				// Is A greater than B
	{
		if (A > C )			// Yes!! Then is A greater than C
		{
			if (B < C )		// Yes!! Then is B less than C
			{
				max = A ;	// Yes!! Therefore, the highest number is A and the lowest number is B
				min = B ;		
			}
			else			// Nooo!! B is not less than C and A is still larger than B
			{
				max = A ;	// Therefore, A is the highest and C is the lowest
				min = C ;
			}
		}
		else				// No, C is greater than A
		{
			max = C ;		// and since A is greater than B, C is the maximum number 
			min = B;		// and B is the lowest number.
		}
	}
	else					// B is greater than A
	{
		if (B > C)			// Is B greater than C
		{
			if (A < C)		// Yes!! Then is A less than C
			{
				max = B ;	// Yes!!  Then B is the largest number
				min = A ;	// and A is the smallest number
			}
			else			// NO! A is greater than C and B is the greatest of all
			{
				max = B ;	// So, B the grand and C is bland
				min = C ;
			}
		}
		else				// No Way!!  C is bigger than B and B is bigger than A
		{
			max = C ;		// In conclusion, using nothing but the facts, it could be surmised, without a shadow of a doubt, in the grandest of all things, with the luster and bluster of all things bald and hairy, it is shown that it can only be
			min = A ;		// C is the biggest and A is the tiniest!!
		}
	}

	return (max - min);		// Subtract and return
}


void Datalog_TED(int &DSIndex)
{
	LPCTSTR ID_Station;
	char	tmp_buf[20];
	int		ID, site;

	ID_Station = GetTestMainVariable( STATION_ID );

    if( strncmp( ID_Station, "<not specified>", strlen("<not specified>") ) == SUCCESS )
		Eagle_SN = -1;
    else
    {
        sscanf_s( ID_Station, "%5s%i", tmp_buf, _countof(tmp_buf), &ID );
        
        if( ID == 0 )
			sscanf_s( ID_Station, "%6s%i", tmp_buf, _countof(tmp_buf), &ID );

        Eagle_SN = ID;
    }

	///////////////////////////////////////////////
	// System ID, PIB ID & rev, [Probe Card ID & rev]
	///////////////////////////////////////////////
	TED_Match_flag = 1;
	FOR_EACH_SITE( site )
	{
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResult( site, DSIndex, Eagle_SN );

		if( location == PACKAGETEST )
		{
			msLogResult( site, DSIndex + 1, EEPROM_PIB.readback_SN_num_int );
			
			if( HW_Change || ( !HW_first && EEPROM_PIB.hardware_init == false && EEPROM_PIB.new_hw_detect == true) )	//hardware change detected
			{
				HW_Change = true;
				msLogResult( site, DSIndex + 2, 99 );
			}
			else
				msLogResult( site, DSIndex + 2, EEPROM_PIB.TED_match );
			
			if (EEPROM_PIB.TED_match)
				TED_Match_flag = 0;
		}
		else
		{
			msLogResult( site, DSIndex + 1, EEPROM_UPIB.readback_SN_num_int );
			
			msLogResult( site, DSIndex + 2, EEPROM_UPIB.TED_match );

			SetSubTestNumber( SubTestNmbr[DSIndex + 5] );
			msLogResult( site, DSIndex + 5, EEPROM_PRB.readback_SN_num_int );
			
			msLogResult( site, DSIndex + 6, EEPROM_PRB.TED_match );
				
			if (EEPROM_PRB.TED_match && EEPROM_UPIB.TED_match)
				TED_Match_flag = 0;
		}
		HW_first = false;

		static double temps[] = { NULL, 25.0, -40.0, 150.0 };					// ROOM, COLD, HOT (starting at index '1')

		SetSubTestNumber( SubTestNmbr[DSIndex + 7] );
		msLogResult( site, DSIndex + 7, (double)cas );							// CAS
		msLogResult( site, DSIndex + 8, (double)prodCode );					// Device
		msLogResult( site, DSIndex + 9, temps[temperature] );					// Test_Temp (temperature is '1' based)
		if( location == PACKAGETEST )
			msLogResult( site, DSIndex + 10, (double)limits );					// Test_Type
		else
		{
			SetSubTestNumber( SubTestNmbr[DSIndex + 11] );
			msLogResult( site, DSIndex + 11, (double)probe_pass );				// Probe_Type
		}
		SetSubTestNumber( SubTestNmbr[DSIndex + 12] );
		msLogResult( site, DSIndex + 12, GetUserSwitch( CLEAR_EEPROM ) );		// Clear_EEPROM
		msLogResult( site, DSIndex + 13, GetUserSwitch( SET_FAKE_XY_IN_FT ) );	// Fake_X_Y
		msLogResult( site, DSIndex + 14, GetUserSwitch( FORCE_SIM ) );			// Force_Sim
		msLogResult( site, DSIndex + 15, GetUserSwitch( FORCE_TRIM ) );			// Force_Trim
	}
    DSIndex += 16;

	SetSubTestNumber( SubTestNmbr[DSIndex] );
}



int	FTL_and_EEPROM_setup()
{
#define	FTL_LENGTH	50

	const int	ftlLength = FTL_LENGTH,
				dlSkip06 = 108,
				dlSkip07 = 159;

	int		dl_skip, dlIndex;
	int		probe_card_sn;
	char	*FTL_desc[FTL_LENGTH];
	char	*FTL_units[FTL_LENGTH];
	char	TED_error_message[200];
	char	temp_buf[50];	
	double	FTL_UL[FTL_LENGTH];
	double	FTL_LL[FTL_LENGTH];


	// FTL is for Probe only...
	if( location==PACKAGETEST )
	{ 
		// PIB only in FT
		if( TED_Match_flag )
		{
			itoa(PIB_sn, temp_buf, 10);
			drv.Immediate_Add_EEPROM( EEPROM_PIB.readback_TED, temp_buf, PIB_rev, "PIB", MS_ALL);	// or is this circular?
		} 
	}
	// FTL stuff here....
	else	// Probe
	{
		dl_skip = product == A491061 ? dlSkip06 : dlSkip07;
		for(int i = 0; i < ftlLength; i++)
		{
			dlIndex = i + dl_skip;

			FTL_desc[i] = DLogDesc[dlIndex];
			FTL_units[i] = Units[dlIndex];
			
			if( temperature == ROOM )
			{
				FTL_LL[i] = Room_Pr_LoLim[dlIndex];
				FTL_UL[i] = Room_Pr_HiLim[dlIndex]; 
			}
			else
			{
				FTL_LL[i] = Cold_Pr_LoLim[dlIndex];
				FTL_UL[i] = Cold_Pr_HiLim[dlIndex];
			}
		}

		if(!Offline)
		{
			// If the wrong hardware is used, need to abort
			if( !(EEPROM_PRB.TED_match && EEPROM_UPIB.TED_match))
			{
				sprintf_s( TED_error_message, (sizeof(TED_error_message)/sizeof(char)), "Probe Card EEPROM failure - TED does not match. Exiting FTL setup routine" );
				etsMessageBox( TED_error_message, MB_OK );
				return 0;
			}
			else
				probe_card_sn=EEPROM_PRB.readback_SN_num_int ;
		}

		// Convert the number to char string
		itoa(probe_card_sn, temp_buf, 10);
		drv.Initialize_FTL(FTL_desc, FTL_UL, FTL_LL, FTL_units, NUM_SITES, FTL_LENGTH, ftlContact, EEPROM_PRB.readback_TED, temp_buf, PRINT_ALL ); 
	
		// Universal PIB and probe card in probe
		if( (EEPROM_PRB.TED_match && EEPROM_UPIB.TED_match) )
		{
			drv.Immediate_Add_EEPROM( EEPROM_PRB.readback_TED, temp_buf, ProbeCard_rev, "Probe Card", MS_ALL);
			itoa(EEPROM_UPIB.readback_SN_num_int, temp_buf, 10);
			drv.Immediate_Add_EEPROM( EEPROM_UPIB.readback_TED, temp_buf, PIB_rev, "PIB", MS_ALL);
		} 
	}


	return 1;
	// ... FTL stuff
}




///////////////////////////////////////////////////////////////////////////////////
// This function is a shell function for lwait(). It accumullates the wait times //
// for each test, and reports it to the screen when the test number changes.     //
// If the Boolean parameter finalReport is true, a report of the latest          //
// accumulated test time is printed. This function is enabled by redefining      //
// lwait() as reportWaitTimes() via a compiler directive.                        //
///////////////////////////////////////////////////////////////////////////////////
void reportWaitTimes(bool finalReport, bool initialize, ULONG dly)
{
	static int lastTestNumber;
	static ULONG perTestWaitTime, longestWaitTime;
	int currentTestNumber;

	currentTestNumber = SetTestNumber(-1);
	if( initialize )
	{
		lastTestNumber = 0;
		currentTestNumber = 0;
	}
		
	if( (lastTestNumber != currentTestNumber) || (lastTestNumber ==  0) || finalReport || initialize)
	{
		if( !initialize && longestWaitTime > 0)
		{
			etsprintf("Test number: %d, Accumulated wait time: %g-mS\n" , lastTestNumber, perTestWaitTime/1000.0);
			etsprintf("Test number: %d, Longest wait time:     %g-mS\n" , lastTestNumber, longestWaitTime/1000.0);
		}
		perTestWaitTime = longestWaitTime = 0;
		lastTestNumber = currentTestNumber;
	}

	perTestWaitTime += dly;
	if( dly > longestWaitTime ) 
		longestWaitTime = dly;

#undef lwait
	lwait( dly );
}

///////////////////////////////////////////////////////////////////////
// This function counts and reports the number of datalogs per test. //
///////////////////////////////////////////////////////////////////////
void reportNumberDatalogs(bool finalReport, bool initialize)
{

	static int	lastTestNumber,
				perTestNumberDatalogs;

	int currentTestNumber = SetTestNumber(-1);

	if( initialize )
		lastTestNumber = currentTestNumber = 0;
		
	if( (lastTestNumber != currentTestNumber) || (lastTestNumber ==  0) || finalReport || initialize)
	{
		if( !initialize && perTestNumberDatalogs > 0)
			etsprintf("Test number: %d, Number datalogs: %d\n" , lastTestNumber, perTestNumberDatalogs);
		perTestNumberDatalogs = 0;
		lastTestNumber = currentTestNumber;
	}	

	perTestNumberDatalogs++;
}

////////////////////////////////////////////////////////////////////
// This function counts and reports the SPI-IO accesses per test. //
////////////////////////////////////////////////////////////////////
void reportSerialAccess( serialAccess_e Rd_Wr, bool finalReport, bool initialize )
{
	static int	lastTestNumber,
				perTestSerialReads,
				perTestSerialWrites,
				perTestTestModes;

	
	int currentTestNumber = SetTestNumber(-1);

	if( initialize )
		lastTestNumber = currentTestNumber = 0;
		
	if( (lastTestNumber != currentTestNumber) || (lastTestNumber ==  0) || finalReport || initialize)
	{
		if( !initialize && ( perTestSerialReads > 0 || perTestSerialWrites > 0 || perTestTestModes > 0 ) )
		{
			etsprintf("Test number: %d, SPI reads: %d\n" , lastTestNumber, perTestSerialReads);
			etsprintf("Test number: %d, SPI writes: %d\n" , lastTestNumber, perTestSerialWrites);
			etsprintf("Test number: %d, Test-modes: %d\n" , lastTestNumber, perTestTestModes);
		}
		perTestSerialReads = perTestSerialWrites = perTestTestModes = 0;
		lastTestNumber = currentTestNumber;
	}	

	switch( Rd_Wr )
	{
	case ACCESS_QUEUER:
	case ACCESS_READ:		++perTestSerialReads; break;

	case ACCESS_QUEUEW:
	case ACCESS_WRITE:		++perTestSerialWrites; break;

	case ACCESS_TESTMODE:	++perTestTestModes; break;
	}
}


////////////////////////////////////////////////////////////////////
// This function counts and reports the SPI-IO accesses per test. //
////////////////////////////////////////////////////////////////////
void reportMeasureTimes( bool finalReport, bool initialize, char *rsrc, int samples, double dly )
{
	static double perTestWaitTime, longestWaitTime;
	static char *pRsrc;
	static int	lastTestNumber;
	int currentTestNumber;

	currentTestNumber = SetTestNumber(-1);
	if( initialize )
	{
		lastTestNumber = currentTestNumber = 0;
		pRsrc = NULL;
	}
	
	if( (lastTestNumber != currentTestNumber) || (lastTestNumber ==  0) || finalReport || initialize)
	{
		if( !initialize && longestWaitTime > 0 )
		{
			etsprintf("Test number: %d, Accumulated measurement time: %g-mS\n" , lastTestNumber, perTestWaitTime/1000.0);
			etsprintf("Test number: %d, Longest measurement time:     %g-mS [%s]\n" , lastTestNumber, longestWaitTime/1000.0, pRsrc);
		}
		perTestWaitTime = longestWaitTime = 0;
		lastTestNumber = currentTestNumber;
	}	

	double thisTime = samples * dly;
	perTestWaitTime += thisTime;
	if( thisTime > longestWaitTime )
	{
		longestWaitTime = thisTime;
		pRsrc = rsrc;
	}
}

#undef apu12mv
double	reportAPUmeasV(bool finalReport, bool initialize, int pin, int samples, double dly)
{
	reportMeasureTimes( finalReport, initialize, "APU-V", samples, dly );
	return apu12mv( pin, samples, dly );
}

#undef apu12mi
double	reportAPUmeasI(bool finalReport, bool initialize, int pin, int gain, int samples, double dly)
{
	reportMeasureTimes( finalReport, initialize, "APU-I", samples, dly );
	return apu12mi( pin, gain, samples, dly );
}

#undef sp100mv
double	reportSPUmeasV(bool finalReport, bool initialize, int pin, int Vgain, int Igain, int samples, double dly)
{
	reportMeasureTimes( finalReport, initialize, "SPU-V", samples, dly );
	return sp100mv( pin, Vgain, Igain, samples, dly );
}

#undef sp100mi
double	reportSPUmeasI(bool finalReport, bool initialize, int pin, int Vgain, int Igain, int samples, double dly)
{
	reportMeasureTimes( finalReport, initialize, "SPU-I", samples, dly );
	return sp100mi( pin, Vgain, Igain, samples, dly );
}

#undef mpumv
double	reportMPUmeasV(bool finalReport, bool initialize, int pin, int samples, double dly)
{
	reportMeasureTimes( finalReport, initialize, "MPU-V", samples, dly );
	return mpumv( pin, samples, dly );
}

#undef mpumi
double	reportMPUmeasI(bool finalReport, bool initialize, int pin, int samples, double dly)
{
	reportMeasureTimes( finalReport, initialize, "MPU-I", samples, dly );
	return mpumi( pin, samples, dly );
}

#undef qmsmv
double	reportQMSmeasV(bool finalReport, bool initialize, int pin, int mode, int samples, double dly)
{
	reportMeasureTimes( finalReport, initialize, "QMS", samples, dly );
	return qmsmv( pin, mode, samples, dly );
}

#undef dpinmv
double	reportDPINmeasV(bool finalReport, bool initialize, LPCTSTR pin, int samples, double dly, int site)
{
	reportMeasureTimes( finalReport, initialize, "DPIN-V", samples, dly );
	return dpinmv( pin, samples, dly, site );
}

#undef dpinmi
double	reportDPINmeasI(bool finalReport, bool initialize, LPCTSTR pin, int samples, double dly, int site)
{
	reportMeasureTimes( finalReport, initialize, "DPIN-I", samples, dly );
	return dpinmi( pin, samples, dly, site );
}


/*=============================================================================
FUNCTION:		results()
				
DESCRIPTION:	If running offline fill the multisite_results structure with
				the user specified result. Otherwise let groupgetresults() fill
				the structure. This function always returns the measured result
				for the first site.

CREATED:		11/12/02, Nunzio Rosselli
				
STATUS:			Ready for Debug.
==============================================================================*/
double Results(double first_site_result, 
			   RESULTS_STR multisite_results[]/*[NUM_SITES]*/, 
			   int num_results, 
			   double scale_value, 
			   double offline_result)
{
	int i=0, 
		j=0,
		k=0;

	groupgetresults	(multisite_results, num_results);
	msScaleDataAll	(scale_value, multisite_results, num_results);

	if (utilstat(NULL, 0) == 0) 
	{
		for (j=0; j<num_results; j++) 
		{
			multisite_results[j].value = offline_result;
		} 
		first_site_result = offline_result;
	}

	return (first_site_result);

} // end of results()

void Disable_QnA_WD()
{
	tmMap.mask.b.tm_por_dis_msk = 1; //disable the 10ms startup delay
	serial.write( tmMap.mask );

	// Write the sequence to WDmode that will enable the bridge and disable the WD
	// 0xA2, 0xCD, 0x88
	custMap.WDmode.bcom.WDM = 0xA2;
	serial.write( custMap.WDmode );


	custMap.WDmode.bcom.WDM = 0xCD;
	serial.write( custMap.WDmode );


	custMap.WDmode.bcom.WDM = 0x88;
	serial.write( custMap.WDmode );

	serial.run();
}

bool output_cap_calibration( )
{
	int	Gxy_APU[NUM_SITES][6] =	{
									{	GHA_APU_S1,	GLA_APU_S1, GHB_APU_S1,	GLB_APU_S1, GHC_APU_S1,	GLC_APU_S1	},	
									{	GHA_APU_S2,	GLA_APU_S2, GHB_APU_S2,	GLB_APU_S2, GHC_APU_S2,	GLC_APU_S2	},	
									{	GHA_APU_S3,	GLA_APU_S3, GHB_APU_S3,	GLB_APU_S3, GHC_APU_S3,	GLC_APU_S3	},	
									{	GHA_APU_S4,	GLA_APU_S4, GHB_APU_S4,	GLB_APU_S4, GHC_APU_S4,	GLC_APU_S4	} 
								},
		site_count = 0,
		site_available, i, Ok_Cancel, site;
	double	time, 
			cap_value, 
			i_force = 100E-6, 
			voltage_thresh = 2.5,
			contact;
	char	message[1000];
	bool	flag = false;

	APU12_STR     apu_stat;

	if( gSecurityLvl == 0 )	//operator
	{
		sprintf( message, "Sockets Must be EMPTY and at Test Temperature to Calibrate the Output Capacitors \n \n Press OK when in the correct state"  );
		Ok_Cancel = etsMessageBox( message, MB_OK );
	}
	else	//let eng bypass
	{
		sprintf( message, "Sockets Must be EMPTY and at Test Temperature to Calibrate the Output Capacitors \n \n Press OK when in the correct state, Press Cancel to use default"  );
		Ok_Cancel = etsMessageBox( message, MB_OKCANCEL );
	}
	
	if( Ok_Cancel == IDOK )
	{
		etsprintf( "\n\n\nCapacitor on Gate Driver Should be 33.0nF +-5pct \n" );
		for( int site=0; site<NUM_SITES; site++ )
		{
			site_available = configcheck( CONFIG_APU12_PIN, Gxy_APU[site][0] );	// if the first APU is there, assume the site has resources

			if( site_available != 0 )
			{
				cbitclose(	C56_CAPDISC_OR_GHX_GP,
							C57_GNDDISC_OR_SX_GP,
							C58_CAPDISC_OR_GLX_GP,
							C59_GNDDISC_OR_LSSX_GP );

				lwait( 3 MS );

				for( i=0; i<6; i++ )
				{
					apu12kelvinmode( Gxy_APU[site][i], APU12_KELVIN_ON);
					apu12set( Gxy_APU[site][i], APU12_FI, -1, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
					lwait( 1 MS );
					contact = apu12mv( Gxy_APU[site][i], 10, 10 );
					apu12set( Gxy_APU[site][i], APU12_FV, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
					lwait( 1 MS );
					apu12set( Gxy_APU[site][i], APU12_OFF, 0.0, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
					apu12kelvinmode( Gxy_APU[site][i], APU12_KELVIN_OFF );

					if( contact > -0.9 && contact < -0.1 )
					{
						flag = true;
						sprintf( message, "Socket Does Not Appear to be Empty \n Check: "  );
						strcat( message, Gxy_Names[site][i] );
						etsMessageBox( message, MB_OK );
						GxyCapValue[site][i] = -1;
					}
					else
					{
						apu12stat( Gxy_APU[site][i], &apu_stat );
						site_count++;
						apu12set( Gxy_APU[site][i], APU12_FV, 0.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
						lwait( 1 MS );
						apu12set( Gxy_APU[site][i], APU12_FIAWG, 0.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
						apu12awgselect( Gxy_APU[site][i], GCap.cAwgName );
						apu12adcmode( Gxy_APU[site][i], APU12_MV, 1 );
						mcuconnect( MCU_CH0, "APU12_%i", Gxy_APU[site][i] );
						mcurun( GCap.cSeq, MCU_NODIGITAL );
						blockread( apu_stat.icom_pos, GCap.iTotalNumPts );
						namearray( "Gxy_Cal", NAMEARRAY_APU12ADC, Gxy_APU[site][i], 1 );
						time = whereat( "Gxy_Cal" , GCap.iSegmentStartPt[0], GCap.iSegmentStopPt[0], voltage_thresh );
						time *= 10E-6;	//each point is 10us
						
						cap_value = i_force * time / voltage_thresh;	//A * s / V ==> F

						if( cap_value != 0 )
							GxyCapValue[site][i] = cap_value * 1E9; //store the value in nF

						apu12set( Gxy_APU[site][i], APU12_FV, 0.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
						apu12adcmode( Gxy_APU[site][i], APU12_OFF, 1 );
						lwait( 1 MS );
						apu12set( Gxy_APU[site][i], APU12_OFF, 0.0, APU12_3p6V, APU12_100UA, APU12_PIN_TO_VI );
						mcuconnect( MCU_CHLOFF, "APU12_%i", Gxy_APU[site][i] );

						etsprintf( "Capacitor on %s = %9.3f nF \n", Gxy_Names[site][i], GxyCapValue[site][i] );

						if( GxyCapValue[site][i] < 30 || GxyCapValue[site][i] > 36 )	//set 10% limits, even though it is a 5% cap
						{
							flag = true;
							sprintf( message, "Invalid Cap Value installed \n Check: "  );
							strcat( message, Gxy_Names[site][i] );
							etsMessageBox( message, MB_OK );
						}
					}
				}
				
				cbitopen(	C56_CAPDISC_OR_GHX_GP,
							C57_GNDDISC_OR_SX_GP,
							C58_CAPDISC_OR_GLX_GP,
							C59_GNDDISC_OR_LSSX_GP );
				
				lwait( 3 MS );

				// Added for dual site PIBs - skip sites 2&3, site 2 is mapped too resources on site 4
				if( (site==0) && (strcmp( EEPROM_PIB.readback_TED, "0003243")==0) )
					site+=2;

			}
			else
			{
				for( i=0; i<6; i++ )
					GxyCapValue[site][i] = -1;
			}
		}
	}
	else if( Ok_Cancel == IDCANCEL )	// only ENG use allowed
	{
		flag = false;	//make it think it passed
		site_count++;	//make it think it passed

		for( site=0; site<NUM_SITES; site++ )
			for( i=0; i<6; i++ )
					GxyCapValue[site][i] = 33;	//default 33nF cap
	}
	else
	{
		flag = true;

		for( site=0; site<NUM_SITES; site++ )
			for( i=0; i<6; i++ )
					GxyCapValue[site][i] = -1;
	}

	int				alarm_mode		=	1,
					alarm_str_size	=	8;

	ALARM_STR	alarms[8];

	alarmstat(alarm_mode, alarms, alarm_str_size);

	if( site_count > 0 && flag == false )
		return( true );
	else
		return( false );
}