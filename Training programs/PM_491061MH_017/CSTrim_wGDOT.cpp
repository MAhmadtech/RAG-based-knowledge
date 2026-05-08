#include	"includes.h"

void	tdc_get_data_from_database(double offset_array[NUM_SITES][3][64], double gain[NUM_SITES][3], double Voos[NUM_SITES] );
void	tdc_getHotTrimmedVios( unsigned long trimCode[NUM_SITES][3], double vios[NUM_SITES][3] );

// Test Function: CSTrim
ETS_PRGFLOW_FUNC CSTrim( int DSIndex, LPCTSTR TestLabel )
{
    	//////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
     
	if( product == A491071_5 || product == A491071_3 || product == A491071)
		return( msSiteStat( MS_ALL ) ); // Return w/status

	RESULTS_STR	//VOOS_offset[NUM_SITES],
				vout_1[NUM_SITES],
				vout_2[NUM_SITES],
				vin_1[NUM_SITES],
				vin_2[NUM_SITES];

	int		site,
			csamp,
			i,
			CSxP_APU[] = {	CS1P_APU_GP,		//APU	12
							CS2P_APU_GP,		//		15
							CS3P_APU_GP	},		//		19
			CSxM_APU[] = {	CS1M_APU_GP,		//		13
							CS2M_APU_GP,		//		17
							CS3M_APU_GP	},		//		20
			best_code[NUM_SITES][3],
							//	 0,  1,  2,  3,  4,  5,  6,  7
			code_enable[64] = {  1,  1,  1,  1,  1,  1,  1,  1,		//0-7
								 1,  1,  1,  1,  1,  1,  1,  1,		//8-15
								 1,  1,  1,  1,  1,  1,  1,  1,		//16-23
								 1,  1,  1,  1,  1,  1,  1,  1,		//24-31
								 1,  1,  1,  1,  1,  1,  1,  1,		//32-39
								 1,  1,  1,  1,  1,  1,  1,  1,		//40-47
								 1,  1,  1,  1,  1,  1,  1,  1,		//48-55
								 1,  1,  1,  1,  1,  1,  1,  1 },	//56-63
			 QMS2_GP = CS1O_QMS_GP,
			 QMS0_GP = CS1P_QMS_GP;

	double	expected_offset = VOOR_NOM/2,
			expected_gain = 12.5,
			gain_calc[NUM_SITES][3], 
			gain_calc_from_hot[NUM_SITES][3],
			offset_calc[NUM_SITES][3],
			offset_error[NUM_SITES][3][64],
			offset_error_from_hot[NUM_SITES][3][64],
			vid_1, vid_2,
			mVperDegC[NUM_SITES][3][64],
			best_fit[NUM_SITES][3],
			code_display[NUM_SITES][3],
			VOOS_offset_fromHot[NUM_SITES];

	double	gdot_12p5[NUM_SITES][3]; // Add for calc result of gain drift temp

	testmode6	ms_eedata0[NUM_SITES];
	testmode7	ms_eedata1[NUM_SITES];
	testmode8	ms_eedata2[NUM_SITES];
	testmode9	ms_eedata3[NUM_SITES];

	if ((location==PACKAGETEST	// Trim at Package test,
	&& temperature!=ROOM 		// trim not at room temp,
	&& limits==FT_LIMITS) || 	// trim only at FT
	(location==PACKAGETEST		// CI retset
	&& temperature==HOT 		// at Hot
	&& limits==CI_LIMITS))		// for FA testing
	{
		cbitopen(	C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4 );	//open short between CSM and CSP
		//////////////////////////////////////
		// Wake-up the DUT
		if( product == A491061 )
			dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
		else
			apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

		apu12set( OOR_APU_GP, APU12_FV, VOOR_NOM, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

		lwait (1 MSEC);

		//cbitopen( C16_SDOTODPIN_OR_BUFFER_USRBIT_S4 );	//remove buffer from SDO
		//cbitclose( C48_SDODISC_OR_QMS_USRBIT_S4, C34_QMSDISC_OR_SDO_USRBIT_S4 ); //connect QMS to SDO

		//custMap.config14.b6.S1G = custMap.config14.b6.S2G = custMap.config14.b6.S3G = 2; //gain of 12.5
		//serial.write( custMap.config14 );

		//tmMap.ext_test1.b.tm_cs_atb = 0x7;		// current-sense analog test-bus = 111b
		//tmMap.ext_test1.b.tm_en_atb = true;
		//serial.write( tmMap.ext_test1 );
		//serial.run();

		//qmsset(QMS0_GP, QMS_5V, QMS_400KHZ );
		////qmspedestal( QMS0_GP, QMS_PED_ON, 1.9, QMS_0p9X );	//-0.1V to 3.9V Range of QMS
		//lwait ( 20 MSEC );
		//qmsmv( QMS0_GP, QMS_HIPREC, 126, 5 );

		//groupgetresults( VOOS_offset, NUM_SITES );
		//msScaleDataAll( 1E3, VOOS_offset, NUM_SITES );
		//msLogResultAll(DSIndex++, VOOS_offset );	
		//if(fastBin()) return( msSiteStat( MS_ALL ) ); 

		//qmsset(QMS0_GP, QMS_OFF, QMS_10KHZ );
		//qmspedestal( QMS0_GP, QMS_PED_OFF, 1.9, QMS_0p9X );	//-0.1V to 3.9V Range of QMS

		//cbitclose( C16_SDOTODPIN_OR_BUFFER_USRBIT_S4 );	//connect buffer from SDO
		//cbitopen( C48_SDODISC_OR_QMS_USRBIT_S4, C34_QMSDISC_OR_SDO_USRBIT_S4 ); //disconnect QMS to SDO

		//tmMap.ext_test1.b.tm_cs_atb = 0x0;
		//tmMap.ext_test1.b.tm_en_atb = false;
		//serial.write( tmMap.dtmux );

		FOR_EACH_SITE( site )
			msLogResult( site, DSIndex, VOOS_value[site][0] );

		DSIndex++;

		tmMap.fscal.b.tm_cst_force = 111;
		tmMap.fscal.b.tm_cst_force_val = 0;
		serial.write( tmMap.fscal );
		serial.run();

		gprclosek( GPK_QMS0TOGNDORDIFF_GP );	//float QMS0
		qmsset(QMS2_GP, QMS_5V, QMS_10KHZ );
		qmsset(QMS0_GP, QMS_1V, QMS_10KHZ );

bool	new_gdot_test = false; // If false, use old GDOT test

	if( new_gdot_test )
	{
		custMap.config5.bcom.CPM = 3;		// Disable charge pump while performing gain tests.
		serial.write( custMap.config5 );
		serial.run();
	}

		for( csamp = 0; csamp<3; csamp++ )
		{
			

			switch( csamp )
			{
				case 0:
					cbitopen(	C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4 );	//open short between CSM and CSP
					cbitclose( C31_QMSTOMUX_OR_CS1_USRBIT_S4, C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4 );	//QMS 0 to CS1M\P, QMS 2 to CS1O
					break;
			
				case 1:
					cbitopen( C31_QMSTOMUX_OR_CS1_USRBIT_S4, C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4, C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4 );
					cbitclose( C30_QMSTOMUX_OR_CS2_USRBIT_S4, C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S4 );		//QMS 0 to CS2M\P, QMS 2 to CS2O
					break;
				case 2:
					cbitopen( C30_QMSTOMUX_OR_CS2_USRBIT_S4, C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4 );
					cbitclose( C29_QMSTOMUX_OR_CS3_USRBIT_S4, C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4 );	//QMS 0 to CS3M\P, QMS 2 to CS3O
					break;
			}
			if( new_gdot_test ) 
			{
				custMap.config14.b6.S1G = custMap.config14.b6.S2G = custMap.config14.b6.S3G = 0;	//min value for gain tests
				serial.write( custMap.config14 );
				serial.run();
				expected_gain = 7.5;

				cbitclose( C39_CSXDISC_OR_SNUBBER_USRBIT_S4 ); //connect CS input filter capacitor
				lwait( 3 MS );
			}
			else
				lwait( 2 MS );

			vid_1 = (1 - expected_offset)/expected_gain;	//voltage to get 1V on output
			vid_2 = (2 - expected_offset)/expected_gain;	//voltage to get 2V on output
					
			apu12set(CSxP_APU[csamp], APU12_FV, vid_1, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
			lwait( 1 MS );
			
			qmsmv( QMS2_GP, QMS_HIPREC, 126, 5 );
			groupgetresults(vout_1, NUM_SITES);
			
			qmsmv( QMS0_GP, QMS_HIPREC, 126, 5 );
			groupgetresults(vin_1, NUM_SITES);
					
			apu12set(CSxP_APU[csamp], APU12_FV, vid_2, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );
			lwait( 1 MS );
			
			qmsmv( QMS2_GP, QMS_HIPREC, 126, 5 );
			groupgetresults(vout_2, NUM_SITES);
			
			qmsmv( QMS0_GP, QMS_HIPREC, 126, 5 );
			groupgetresults(vin_2, NUM_SITES);

			apu12set(CSxP_APU[csamp], APU12_FV, vid_1, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );	//setup for simulations
		
			FOR_EACH_SITE( site )
			{
				gain_calc[site][csamp] = ( vout_2[site].value - vout_1[site].value ) / ( vin_2[site].value - vin_1[site].value );	
			}
			
			msLogResultAll(DSIndex++, vout_1 );
			msLogResultAll(DSIndex++, vout_2 );
			
			FOR_EACH_SITE( site )
			{
				msLogResult( site, DSIndex, gain_calc[site][csamp] );
			}
			DSIndex++;
			if(fastBin()) return( msSiteStat( MS_ALL ) ); 
	
			apu12set(CSxP_APU[csamp], APU12_OFF, vid_1, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );	//setup for simulations

			cbitclose(	C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4 );	// short between CSM and CSP
	if( new_gdot_test )
			cbitopen( C39_CSXDISC_OR_SNUBBER_USRBIT_S4 ); //disconnect CS input filter capacitor
			lwait( T_MIXED_BOTH );

			if( limits == FT_LIMITS )
			{
				if( new_gdot_test )
				{
					//Set back to default expected gain
					custMap.config14.b6.S1G = custMap.config14.b6.S2G = custMap.config14.b6.S3G = 2;	//default value
					serial.write( custMap.config14 );
					serial.run();
					expected_gain=12.5;
				}
				for( i=0; i<64; i++ )
				{
					if( code_enable[i] )
					{
						tmMap.eectrl0.b.ee_addr_trim_addr = 13;
						tmMap.eedata3.b.trim_wr = 0;
						ms_eedata0[site].b.trim_sel = 0;

						FOR_EACH_SITE( site )
						{
							if( csamp == 2 )
								ms_eedata0[site].b.ee_data_trim_data7_0 = i;
							else
								ms_eedata0[site].b.ee_data_trim_data7_0 = 0;

							if( csamp == 1 )
								ms_eedata1[site].b.ee_data_trim_data15_8 = i;
							else
								ms_eedata1[site].b.ee_data_trim_data15_8 = 0;

							if( csamp == 0 )
								ms_eedata2[site].b.ee_data_trim_data23_16 = i;
							else
								ms_eedata2[site].b.ee_data_trim_data23_16 = 0;
						}

						tmMap.eedata3.b.ee_data_trim_data31_24 = 0;
						
						serial.write( tmMap.eectrl0 );
						serial.write( ms_eedata0 );
						serial.write( ms_eedata1 );
						serial.write( ms_eedata2 );
						serial.write( tmMap.eedata3 );
						
						FOR_EACH_SITE( site )
						{
							ms_eedata0[site].b.trim_sel = 1;	//enable trim sims
						}
						serial.write( ms_eedata0 );		//loads data and trim_sel

						tmMap.eedata3.b.trim_wr = 1;	//enable the trim bus
						serial.write( tmMap.eedata3 );	//load trim_wr
						
						serial.run();

						lwait( 1 MS );

						qmsmv( QMS2_GP, QMS_HIPREC, 126, 5 );	//126, 5
						groupgetresults(vout_1, NUM_SITES);
						
						tmMap.eedata3.b.trim_wr = 0;	//disable the trim bus
						serial.write( tmMap.eedata3 );	//unload trim_wr
						serial.run();
						
						FOR_EACH_SITE( site )
						{
							offset_calc[site][csamp] = vout_1[site].value;
							//offset_calc[site][csamp] *= 1E3; //mV
							offset_error[site][csamp][i] = 1E3*(offset_calc[site][csamp] - VOOS_value[site][0]); //VOOS_offset[site].value;
							offset_calc[site][csamp] *= 1E3; //mV	//Ativoot: offset_error before convert mV
							msLogResult( site, DSIndex,		offset_calc[site][csamp] );
							msLogResult( site, DSIndex+1,	offset_error[site][csamp][i] );

						}
						DSIndex+=2;

					}
					else
					{
						FOR_EACH_SITE( site )
						{
							if(temperature == HOT )
								offset_error[site][csamp][i] = 99;	//not measured
							else
								offset_error[site][csamp][i] = -99;	//not measured

							if( i==2 && csamp==0)
								offset_error[site][csamp][i] = VOOS_value[site][0]; //VOOS_offset[site].value;
						}

						DSIndex+=2;
						SetSubTestNumber(SubTestNmbr[DSIndex]);

					}
				}
			}
			else
			{
				qmsmv( QMS2_GP, QMS_HIPREC, 126, 5 );	//126, 5
				groupgetresults(vout_1, NUM_SITES);
				
				FOR_EACH_SITE( site )
				{
					offset_calc[site][csamp] = vout_1[site].value;
					offset_calc[site][csamp] *= 1E3; //mV
					if( csamp == 0 )
						offset_error[site][csamp][part_data[site].CS1TCT_code] = offset_calc[site][csamp] - VOOS_value[site][0]; //VOOS_offset[site].value;
					else if( csamp == 1 )
						offset_error[site][csamp][part_data[site].CS2TCT_code] = offset_calc[site][csamp] - VOOS_value[site][0]; //VOOS_offset[site].value;
					else
						offset_error[site][csamp][part_data[site].CS3TCT_code] = offset_calc[site][csamp] - VOOS_value[site][0]; //VOOS_offset[site].value;
				}
			
				DSIndex+=128;  //changed form 64 to 128 to fix CI Hot issues 31Jan23
				SetSubTestNumber(SubTestNmbr[DSIndex]);
			}
		}//end of csamp loop

		//DSIndex+=2;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		if( temperature == COLD )
		{	expected_gain = 12.5;
			tdc_get_data_from_database( offset_error_from_hot, gain_calc_from_hot, VOOS_offset_fromHot );

			FOR_EACH_SITE( site )
			{
				if( limits == FT_LIMITS)
				{
					for( csamp = 0; csamp<3; csamp++ )
					{
						for( i=0; i<64; i++ )
						{
							if( code_enable[i] )
							{
								mVperDegC[site][csamp][i] = ((offset_error[site][csamp][i]/expected_gain) - (offset_error_from_hot[site][csamp][i]/expected_gain))/194;	//divide by gain then 194 degrees (150 to -40)
							
								if( i==0 )
								{
									best_code[site][csamp] = i;
									best_fit[site][csamp] = mVperDegC[site][csamp][i];
								}
								else if( fabs( best_fit[site][csamp] ) > fabs(mVperDegC[site][csamp][i]) )
								{
									best_code[site][csamp] = i;
									best_fit[site][csamp] = mVperDegC[site][csamp][i];
								}
							}
						}
					}
				
					for( csamp = 0; csamp<3; csamp++ )
					{
						if( best_code[site][csamp] == 0 )
							code_display[site][csamp] = 0.1;
						else if( best_code[site][csamp] == 32 )
							code_display[site][csamp] = -0.1;
						else if( best_code[site][csamp] < 32 )
							code_display[site][csamp] = best_code[site][csamp];
						else
							code_display[site][csamp] = best_code[site][csamp]*-1 + 32;
					
						msLogResult( site, DSIndex+csamp*10, code_display[site][csamp] );
						//msLogResult( site, DSIndex+csamp*10+1, offset_error_from_hot[site][csamp][best_code[site][csamp]] );	//output offset Hot
						//msLogResult( site, DSIndex+csamp*10+2, offset_error[site][csamp][best_code[site][csamp]] );	//output offset Cold
						//msLogResult( site, DSIndex+csamp*10+3, best_fit[site][csamp] );	//output offset
						msLogResult( site, DSIndex+csamp*10+4, offset_error_from_hot[site][csamp][best_code[site][csamp]]/expected_gain );	//Vios (hot)
						msLogResult( site, DSIndex+csamp*10+5, offset_error[site][csamp][best_code[site][csamp]]/expected_gain );	//Vios (cold)
						msLogResult( site, DSIndex+csamp*10+6, best_fit[site][csamp]*1E3 );	//Vios delta in uV/degC
						msLogResult( site, DSIndex+csamp*10+7, gain_calc_from_hot[site][csamp] );
						msLogResult( site, DSIndex+csamp*10+8, gain_calc[site][csamp] );
						msLogResult( site, DSIndex+csamp*10+9, (gain_calc_from_hot[site][csamp] - gain_calc[site][csamp])/gain_calc[site][csamp] * 1000000 / 194 ); //convert to ppm/degC

						gdot_12p5[site][csamp] = ((gain_calc_from_hot[site][csamp] - gain_calc[site][csamp])/gain_calc[site][csamp]) * 1000000 / 194; //store to variable calc gdot 


					}
					//msLogResult(site, DSIndex+30, /*VOOS_offset[site].value*/VOOS_value[site][0]-1500 );//mV					
					//msLogResult(site, DSIndex+31, (VOOS_offset_fromHot[site]-1.5)*1E3 );	//mV
					//msLogResult(site, DSIndex+32, ((VOOS_offset_fromHot[site]-1.5)*1E6 - (/*VOOS_offset[site].value*/VOOS_value[site][0]-1500)*1E3) / 194 );//uV
					
					msLogResult(site, DSIndex+30, (VOOS_value[site][0]-1.5)*1E3 );//mV	
					//msLogResult(site, DSIndex+31, ((VOOS_offset_fromHot[site]*1E3)-1.5)*1E3);	//mV	
					msLogResult(site, DSIndex+31, ((VOOS_offset_fromHot[site])-1.5)*1E3);	//mV		//VOOS is log to V
					//msLogResult(site, DSIndex+32, ((VOOS_offset_fromHot[site]*1E3)-1.5) - ((VOOS_value[site][0]-1.5))*1000000 / 194 );//uV
					msLogResult(site, DSIndex+32, ((VOOS_offset_fromHot[site])-1.5) - ((VOOS_value[site][0]-1.5))*1000000 / 194 );//uV //VOOS is log to V
		
					part_data[site].CS1TCT_code = best_code[site][0];
					part_data[site].CS2TCT_code = best_code[site][1];
					part_data[site].CS3TCT_code = best_code[site][2];

					part_data[site].CS1TCT_trim		= best_code[site][0];
					part_data[site].CS2TCT_trim		= best_code[site][1];
					part_data[site].CS3TCT_trim		= best_code[site][2];
			
							
					//added
					bool gdot_flg = false;
					for( csamp = 0; csamp<3; csamp++ )
					{
						if(	gdot_12p5[site][csamp]>40 )
							gdot_flg = true;					

					}
					if(	gdot_flg )
							count_gdot_fail++; //increment 

						//Bin-out when count fail <10
						msLogResult(site, DSIndex+33, gdot_12p5[site][0] );//mV	
						msLogResult(site, DSIndex+34, gdot_12p5[site][1] );//mV	
						msLogResult(site, DSIndex+35, gdot_12p5[site][2] );//mV

					 if( count_gdot_fail<10 && gdot_flg == true )
					 {

						//display result even if fail(unbinned)
						msLogResult(site, DSIndex+36, gdot_12p5[site][0] );//mV	
						msLogResult(site, DSIndex+37, gdot_12p5[site][1] );//mV	
						msLogResult(site, DSIndex+38, gdot_12p5[site][2] );//mV
					 }
			 
							 
				}
				else
				{
					code_display[site][0] = part_data[site].CS1TCT_code;
					code_display[site][1] = part_data[site].CS2TCT_code;
					code_display[site][2] = part_data[site].CS3TCT_code;

					best_code[site][0] = part_data[site].CS1TCT_trim; 
					best_code[site][1] = part_data[site].CS2TCT_trim; 
					best_code[site][2] = part_data[site].CS3TCT_trim; 

				
					best_fit[site][0] = mVperDegC[site][0][best_code[site][0]] = ((offset_error[site][0][best_code[site][0]]/expected_gain) - (offset_error_from_hot[site][best_code[site][0]][i]/expected_gain))/194;	//divide by gain then 194 degrees (150 to -40)
					best_fit[site][1] = mVperDegC[site][0][best_code[site][1]] = ((offset_error[site][1][best_code[site][1]]/expected_gain) - (offset_error_from_hot[site][best_code[site][1]][i]/expected_gain))/194;	//divide by gain then 194 degrees (150 to -40)
					best_fit[site][2] = mVperDegC[site][0][best_code[site][2]] = ((offset_error[site][2][best_code[site][2]]/expected_gain) - (offset_error_from_hot[site][best_code[site][2]][i]/expected_gain))/194;	//divide by gain then 194 degrees (150 to -40)

					for( csamp = 0; csamp<3; csamp++ )
					{
						msLogResult( site, DSIndex+csamp*10, code_display[site][csamp] );
						msLogResult( site, DSIndex+csamp*10+1, offset_error_from_hot[site][csamp][best_code[site][csamp]] );	//output offset Hot
						msLogResult( site, DSIndex+csamp*10+2, offset_error[site][csamp][best_code[site][csamp]] );	//output offset Cold
						msLogResult( site, DSIndex+csamp*10+3, best_fit[site][csamp] );	//output offset
						msLogResult( site, DSIndex+csamp*10+4, offset_error_from_hot[site][csamp][best_code[site][csamp]]/expected_gain );	//Vios (hot)
						msLogResult( site, DSIndex+csamp*10+5, offset_error[site][csamp][best_code[site][csamp]]/expected_gain );	//Vios (cold)
						msLogResult( site, DSIndex+csamp*10+6, best_fit[site][csamp]*1E3 );	//Vios delta in uV/degC
						msLogResult( site, DSIndex+csamp*10+7, gain_calc_from_hot[site][csamp] );
						msLogResult( site, DSIndex+csamp*10+8, gain_calc[site][csamp] );
						msLogResult( site, DSIndex+csamp*10+9, (gain_calc_from_hot[site][csamp] - gain_calc[site][csamp])/gain_calc[site][csamp] * 1000000 / 194 ); //convert to ppm/degC


					}
					msLogResult(site, DSIndex+30, VOOS_value[site][0]-1500 );	//mV
					
					msLogResult(site, DSIndex+31, (VOOS_offset_fromHot[site]-1.5)*1E3 );	//mV
					msLogResult(site, DSIndex+32, ((VOOS_offset_fromHot[site]-1.5)*1E6 - (/*VOOS_offset[site].value*/VOOS_value[site][0]-1500)*1E3) / 194 );	//uV
				}
			}

			DSIndex+=30;
			DSIndex+=387;
			SetSubTestNumber(SubTestNmbr[DSIndex]);
		
		

			///////////////////Added to bin-out GDOT >40ppm/C ////3/6/2023////////////
//			SetSubTestNumber(SubTestNmbr[DSIndex]);
			//if( !new_gdot_test )
			//{

			//	FOR_EACH_SITE( site )
			//	{
			//		bool gdot_flg = false;
			//		for( csamp = 0; csamp<3; csamp++ )
			//		{
			//			if(	gdot_12p5[site][csamp]>40 )  
			//				gdot_flg = true;					

			//		}
			//		if(	gdot_flg )
			//				count_gdot_fail++; //increment 

			//		 if( count_gdot_fail<61)
			//		 {
			//			//Bin-out when count fail <60
			//			msLogResult(site, DSIndex, gdot_12p5[site][0] );//mV	
			//			msLogResult(site, DSIndex+1, gdot_12p5[site][1] );//mV	
			//			msLogResult(site, DSIndex+2, gdot_12p5[site][2] );//mV
			//		 }
			//		 else
			//		 {
			//			//display result even if 
			//			msLogResult(site, DSIndex+4, gdot_12p5[site][0] );//mV	
			//			msLogResult(site, DSIndex+5, gdot_12p5[site][1] );//mV	
			//			msLogResult(site, DSIndex+6, gdot_12p5[site][2] );//mV
			//		 }
			//	}
			//}
						




		}
		else
		{
			DSIndex+=30;
			SetSubTestNumber(SubTestNmbr[DSIndex]);
		}
		
		qmsset(QMS2_GP, QMS_OFF, QMS_10KHZ );
		qmsset(QMS0_GP, QMS_OFF, QMS_10KHZ );		
	}

	if ( false /*location==PACKAGETEST
		&& temperature==COLD
		&& limits==CI_LIMITS*/ )
	{
		unsigned long int trimCode[NUM_SITES][3];

		double hotVios[NUM_SITES][3],
				coldVios,
				viosDrift;


		DSIndex += 427;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		// First, retrieve the trimmed Vios at hot
		FOR_EACH_SITE( site )
		{
			trimCode[site][0] = part_data[site].CS1TCT_trim; 
			trimCode[site][1] = part_data[site].CS2TCT_trim; 
			trimCode[site][2] = part_data[site].CS3TCT_trim;
		}

		tdc_getHotTrimmedVios( trimCode, hotVios );

		// Now, measure the trimmed Vios at cold
		cbitopen(	C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4 );	//open short between CSM and CSP
		//////////////////////////////////////
		// Wake-up the DUT
		if( product == A491061 )
			dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
		else
			apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

		apu12set( OOR_APU_GP, APU12_FV, VOOR_NOM, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

		lwait (1 MSEC);

		tmMap.fscal.b.tm_cst_force = 111;
		tmMap.fscal.b.tm_cst_force_val = 0;
		serial.write( tmMap.fscal );
		serial.run();

		gprclosek( GPK_QMS0TOGNDORDIFF_GP );	//float QMS0
		qmsset(QMS2_GP, QMS_5V, QMS_10KHZ );
		qmsset(QMS0_GP, QMS_1V, QMS_10KHZ );

		for( csamp = 0; csamp<3; csamp++ )
		{
			switch( csamp )
			{
				case 0:
					cbitopen(	C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4 );	//open short between CSM and CSP
					cbitclose( C31_QMSTOMUX_OR_CS1_USRBIT_S4, C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4 );	//QMS 0 to CS1M\P, QMS 2 to CS1O
					break;
			
				case 1:
					cbitopen( C31_QMSTOMUX_OR_CS1_USRBIT_S4, C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4, C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4 );
					cbitclose( C30_QMSTOMUX_OR_CS2_USRBIT_S4, C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S4 );		//QMS 0 to CS2M\P, QMS 2 to CS2O
					break;
				case 2:
					cbitopen( C30_QMSTOMUX_OR_CS2_USRBIT_S4, C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4 );
					cbitclose( C29_QMSTOMUX_OR_CS3_USRBIT_S4, C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4 );	//QMS 0 to CS3M\P, QMS 2 to CS3O
					break;
			}

			lwait( 2 MS );

			apu12set(CSxP_APU[csamp], APU12_OFF, vid_1, APU12_3p6V, APU12_1MA, APU12_PIN_TO_VI );	//setup for simulations

			cbitclose(	C38_CSXP_CSXM_DISC_OR_COMMON_USRBIT_S4 );	// short between CSM and CSP
			lwait( T_MIXED_BOTH );

			qmsmv( QMS2_GP, QMS_HIPREC, 126, 5 );	//126, 5
			groupgetresults(vout_1, NUM_SITES);

			FOR_EACH_SITE( site )
			{
				offset_calc[site][csamp] = vout_1[site].value;
				//offset_calc[site][csamp] *= 1E3; //mV
				coldVios = 1E3*(offset_calc[site][csamp] - VOOS_value[site][0]); //VOOS_offset[site].value;
				offset_calc[site][csamp] *= 1E3; //mV	//Ativoot: offset_error before convert mV

				viosDrift = ((coldVios/expected_gain) - (hotVios[site][csamp]/expected_gain))/194;	//divide by gain then 194 degrees (150 to -40)

				msLogResult( site, DSIndex+csamp*3, hotVios[site][csamp]/expected_gain );	//Vios (hot)
				msLogResult( site, DSIndex+csamp*3+1, coldVios/expected_gain );	//Vios (cold)
				msLogResult( site, DSIndex+csamp*3+2, viosDrift*1E3 );	//Vios delta in uV/degC
			}
		}
	}
	
	custMap.reset();
	tmMap.reset();
	serial.write( custMap.config14 );
	serial.write( tmMap.ext_test1 );
	serial.write( tmMap.dtmux );
	serial.write( tmMap.fscal );
	serial.write( tmMap.eectrl0 );
	serial.write( tmMap.eedata0 );
	serial.write( tmMap.eedata1 );
	serial.write( tmMap.eedata2 );
	serial.write( tmMap.eedata3 );
	serial.run();

	//////////////////////////////////////
	// DUT OFF
	if( product == A491061 )
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	else
		apu12set( RESETN_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	apu12set( OOR_APU_GP, APU12_FV, VOOR_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	lwait (1 MSEC);

	gpropenk( GPK_QMS0TOGNDORDIFF_GP );

  	cbitopen( C29_QMSTOMUX_OR_CS3_USRBIT_S4, C35_QMSDISC_CS2_OR_CS1_CS3_USRBIT_S4, C33_QMSTOMUX_OR_CS2O_CS3O_USRBIT_S4 );	//QMS 0 to CS3M\P, QMS 2 to CS3O
   
    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

void	tdc_get_data_from_database(double offset_array[NUM_SITES][3][64], double gain[NUM_SITES][3], double Voos[NUM_SITES] )
{
	int i, j, site;
	const int	test_number			= 110,				//test number of CSTrim Block
		subtest_Voos				=  0,				//subtest number of VOOS data
		subtest_gain[ ]				={ 3, 134, 265 },	//subtest number of gain for each amplifier
		subtest_offset_start[ ]		={ 5, 136, 267 },	//subtest number of offset code 0
		subtest_offset_increment 	= 2,				//increment of subtest number between datalogs
		subtest_offset_count		= 64;				//number of datapoints for offset for each amplifier


	FOR_EACH_SITE(site)
	{
		if( !Offline )
		{
			tdc.SelectDUTData(part_data[site].probe_lot_number, part_data[site].probe_wafer_number, part_data[site].probe_x_loc, part_data[site].probe_y_loc );

			Voos[site] = tdc.GetDUTData( test_number, subtest_Voos );
				
 			for( i = 0; i  < 3; i++)
			{
				gain[site][i] = tdc.GetDUTData( test_number, subtest_gain[i] );
			}

			for( i = 0; i  < 3; i++)
			{
				for( j = 0; j  < subtest_offset_count; j++)
				{
					offset_array[site][i][j] = tdc.GetDUTData(test_number, subtest_offset_start[i]+ subtest_offset_increment*j )*1E3;

					if( offset_array[site][i][j] == 0.0 )
						offset_array[site][i][j] = -99.99;
		
				}
			}
		}
		else
		{
			Voos[site] = -99.99;
			
			for( i = 0; i  < 3; i++)
			{
				gain[site][i] = -99.99;
			}

			for( i = 0; i  < 3; i++)
			{
				for( j = 0; j  < subtest_offset_count; j++)
				{
					offset_array[site][i][j] = -99.99;
				}
			}

		}

	}

}

void	tdc_getHotTrimmedVios( unsigned long trimCode[NUM_SITES][3], double vios[NUM_SITES][3] )
{
	int site;

	const short int test_number = 110,
					subtest_offset_start[ ]		={ 5, 136, 267 },
					subtest_offset_increment 	= 2;


	if ( !Offline )
		FOR_EACH_SITE(site)
		{
			tdc.SelectDUTData(part_data[site].probe_lot_number, part_data[site].probe_wafer_number, part_data[site].probe_x_loc, part_data[site].probe_y_loc );
				
			for ( unsigned short int amplifier = 0; amplifier < 3; amplifier++ )
				vios[site][amplifier] = tdc.GetDUTData(test_number, subtest_offset_start[amplifier]+ subtest_offset_increment*trimCode[site][amplifier] )*1E3;
		}
}

