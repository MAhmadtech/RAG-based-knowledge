#include	"includes.h"

typedef enum
{
	VDS_1P2V = 0,
	VDS_0P45V,
	VDS_1P0V,
	VDS_2P1V,
	VDS_3P15V,
	VDS_MAXTHRESH,
	VDS_LOOPSTOP
}	VDS_TYPE;

typedef enum
{
	VDS_H = 0,
	VDS_L
}	VDS_CHOICE;

void	measure_VDS( double sim_results[3][NUM_SITES], VDS_TYPE vds_threshold , VDS_CHOICE vds_choice, int &dsIndex);
void	measure_VDS_using_QMS( double sim_results[3][NUM_SITES], VDS_TYPE vds_threshold , VDS_CHOICE vds_choice, int &dsIndex);
void	measure_OffState_OpenLoad( int &dsIndex);
void	measure_phase_comp( int &dsIndex);

inline	VDS_TYPE operator++(VDS_TYPE& vds_type )		// prefix operator
{
	if( vds_type == VDS_1P2V )
		vds_type = VDS_0P45V;
	else if ( vds_type == VDS_0P45V )
		vds_type = VDS_1P0V;
	else if ( vds_type == VDS_1P0V )
		vds_type = VDS_2P1V;
	else if ( vds_type == VDS_2P1V )
		vds_type = VDS_3P15V;
	else if ( vds_type == VDS_3P15V )
		vds_type = VDS_MAXTHRESH;
	else
		vds_type = VDS_LOOPSTOP;	

	return( vds_type );
}

inline	VDS_TYPE operator++(VDS_TYPE& vds_type, int )	// postfix operator
{
	if( vds_type == VDS_1P2V )
		vds_type = VDS_0P45V;
	else if ( vds_type == VDS_0P45V )
		vds_type = VDS_1P0V;
	else if ( vds_type == VDS_1P0V )
		vds_type = VDS_2P1V;
	else if ( vds_type == VDS_2P1V )
		vds_type = VDS_3P15V;
	else if ( vds_type == VDS_3P15V )
		vds_type = VDS_MAXTHRESH;
	else
		vds_type = VDS_LOOPSTOP;	

	return( vds_type );
}

enum Phase_e { PhaseA = 0, PhaseB, PhaseC, NUM_PHASES };

inline Phase_e operator++( Phase_e& Phase )					// prefix operator
{
		 if( Phase == PhaseA )		Phase = PhaseB;
	else if( Phase == PhaseB )		Phase = PhaseC;
	else if( Phase == PhaseC )		Phase = NUM_PHASES;
	else if( Phase == NUM_PHASES ) Phase = NUM_PHASES;		// "stick" at the end of the list
	return( Phase );
}
inline Phase_e operator++( Phase_e& Phase, int )			// postfix operator
{
		 if( Phase == PhaseA )		Phase = PhaseB;
	else if( Phase == PhaseB )		Phase = PhaseC;
	else if( Phase == PhaseC )		Phase = NUM_PHASES;
	else if( Phase == NUM_PHASES ) Phase = NUM_PHASES;		// "stick" at the end of the list
	return( Phase );
}

inline Phase_e operator--( Phase_e& Phase )					// prefix operator
{
		 if( Phase == NUM_PHASES )	Phase = PhaseC;
	else if( Phase == PhaseC )		Phase = PhaseB;
	else if( Phase == PhaseB )		Phase = PhaseA;
	else if( Phase == PhaseA )		Phase = PhaseA;			// "stick" at the start of the list
	return( Phase );
}
inline Phase_e operator--( Phase_e& Phase, int )			// postfix operator
{
		 if( Phase == NUM_PHASES )	Phase = PhaseC;
	else if( Phase == PhaseC )		Phase = PhaseB;
	else if( Phase == PhaseB )		Phase = PhaseA;
	else if( Phase == PhaseA )		Phase = PhaseA;			// "stick" at the start of the list
	return( Phase );
}
// Test Function: STB_STG
ETS_PRGFLOW_FUNC STB_STG( int DSIndex, LPCTSTR TestLabel )
{
	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	bool	useQMSforVDSmeasurements	= true;

	double	vbb, 
			sim_results[6][NUM_PHASES][NUM_SITES],	//5 states, 3 phases, 4 sites
			sim_bitweight[4][NUM_PHASES][NUM_SITES],
			pretrim_value[NUM_PHASES][NUM_SITES],
			sim_values[16][NUM_PHASES][NUM_SITES],
			target,
			best_error, code_error,
			results[NUM_PHASES][NUM_SITES], hyst;
	int	i, site, bits[4], best_code[NUM_SITES], QMS0_GP = SDO_QMS_GP, start, stop, num_fails;
	Phase_e phase;

	SPU_TYPE	VBB_spu, SA_spu, SB_spu, SC_spu;
	VDS_TYPE	vds_threshold;
	VDS_CHOICE	vds_choice;

	testmode6	ms_eedata0[NUM_SITES];
	testmode7	ms_eedata1[NUM_SITES];
	testmode8	ms_eedata2[NUM_SITES];

	RESULTS_STR	results_str[NUM_SITES], results_rise[NUM_SITES], results_fall[NUM_SITES];
	DPIN_FAILSTR	FailData[2];
	ACCUMULATOR_STR	accumR[NUM_SITES], accumF[NUM_SITES];

	VBB_spu = SPU_A_GP;
	SA_spu = SPU_B_GP;
	SB_spu = SPU_C_GP;
	SC_spu = SPU_D_GP;

	if( temperature == HOT )
		target = 1.105; //move target at HOT to 1.105 which will center Room at 1.2 and get a better CpK at Cold
	else 
		target = 1.2;

	if( location == PROBETEST && probe_pass != PREBAKE )
		return( msSiteStat( MS_ALL ) );

//-------------------------------------------------------------------------------------------------------------
// Protect from previous function(s) that set the whereat and haven't cleared them yet while under development
apu12setwhereat( LSSC_APU_GP, -1, -1, 0.0, APU12_BELOW_THRESH, -1, -1, 0.0, APU12_BELOW_THRESH );
//-------------------------------------------------------------------------------------------------------------

	/******************** Power down to make connections **********************/
	vbb=VBB_NOM;
	apu12set( VREG_APU_GP, APU12_OFF, 15.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	apu12setcapload( VBB_APU_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 100, 2.3), APU12_PIN_TO_VI );
	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	lwait( 1 MS ); 
	apu12setcapload( VBB_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 100, 2.3), APU12_PIN_TO_VI );

	cbitopen( C57_GNDDISC_OR_SX_USRBIT_S1 ); //open Sx

	cbitclose(	C25_SPUDISC_OR_VBRG_SX_GP,
				C27_SPUDISC_OR_CX_SX_GP,
				C28_SPUTOCX_OR_SX_GP );		//connect SPU from VBRG (spu-L) to SA (spu-h) on SA, SB, SC

	gpropenm(	GPM_UP2_APU_GP );
	gprclosek(	GPK_SPUBTOGNDORDIFF_GP,
				GPK_SPUCTOGNDORDIFF_GP,
				GPK_SPUDTOGNDORDIFF_GP );

	if ( useQMSforVDSmeasurements )
	{
		cbitopen( C16_SDOTODPIN_OR_BUFFER_GP );
		cbitclose( C48_SDODISC_OR_QMS_GP, C34_QMSDISC_OR_SDO_GP );
		qmsset		( SDO_QMS_GP, QMS_10V, QMS_400KHZ );
		qmsadcmode	( SDO_QMS_GP, QMS_ADC12 );
	}
				
	maton( SPUA_H_MATIN_GP, VBB_MTX_MAT_GP , FALSE );	//SPU0 to VBB
	lwait( T_MIXED_OPEN_CLOSE ); 
	
	dpinforce( "STRn", "1",3.3, 0.0, MS_ALL );			//per GA 11/30/17 hold STRn hi through power-up before test mode, prevent false frame
	lwait( 100 );

	sp100set( VBB_spu , SP_FV, vbb, SP_100V, SP_500MA );
	apu12setcapload( VREG_APU_GP, APU12_FV, 15.5, APU12_30V, APU12_100MA, 1.5*Tramp( 15.5, 100, 2.3), APU12_PIN_TO_VI );
	sp100set( SA_spu, SP_FV, 0.0, SP_10V, SP_2MA );
	sp100set( SB_spu, SP_FV, 0.0, SP_10V, SP_2MA );
	sp100set( SC_spu, SP_FV, 0.0, SP_10V, SP_2MA );

	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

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
	Test_Mode_Key();	// unlock the test mode registers
	lwait( 1 MS );

	
	custMap.Mask0.frame.fields.content = 0xFFF;	//mask all faults
	custMap.Mask1.frame.fields.content = 0xFFF; //mask all faults
	custMap.Mask2.frame.fields.content = 0xFFF; //mask all faults
	custMap.SOFault0.frame.fields.content = 0;	//do not stop on fault
	custMap.SOFault1.frame.fields.content = 0;	//do not stop on fault

	serial.write( custMap.Mask0 );
	serial.write( custMap.Mask1 );
	serial.write( custMap.Mask2 );
	serial.write( custMap.SOFault0 );
	serial.write( custMap.SOFault1 );
	custMap.config5.bcom.CPM = 3;		//disable the VCP charge of Cx
	serial.write( custMap.config5);
	tmMap.int_test0.b.tmux_mode = 2;	//5 us deglitch filter
	serial.write( tmMap.int_test0 );
	tmMap.b_chp.b.tm_chp_cs = 1;		//put VCP into static mode
	tmMap.b_chp.b.tm_chp_ps = 1;		//put VCP into static mode
	serial.write( tmMap.b_chp );
	tmMap.ext_test1.b.tm_dis_bc = 1;	//disable the boot charge from Vreg to Cx
	serial.write( tmMap.ext_test1 );
	tmMap.t3_chp0.b.tm_t3_com = 7;		//turn off Vreg
	serial.write( tmMap.t3_chp0 );
	serial.run();

	dpinviset( "GHx", DPIN_LOAD, DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//	STG
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	dpinforce( "GATE_CONTROL_H", "111", DIG_HI, DIG_LO, MS_ALL );
	vds_threshold = VDS_1P2V;
	vds_choice = VDS_H;
	custMap.config4.bcom.VTH = 0x18; //default 1.2V setting
	serial.write( custMap.config4);
	serial.run();

	if ((location==PACKAGETEST	&& temperature==HOT && limits==FT_LIMITS) ||	// trim in FT hot,
	 GetUserSwitch(FORCE_SIM) ||												// manually set sim
	 GetUserSwitch(FORCE_TRIM))													// or trim
	{
		tmMap.eectrl0.b.ee_addr_trim_addr = 14;		//reg 14 is BG trim
	
		FOR_EACH_SITE( site )
		{
			ms_eedata0[site].b.trim_sel = 0;	//enable trim sims
			ms_eedata0[site].b.ee_data_trim_data7_0		=	((part_data[site].VBG_sim & 0x01)<<7) | part_data[site].OSC_trim;		//Put BG LSB into bit 7,	OSC Bits into 6:0
			ms_eedata1[site].b.ee_data_trim_data15_8	=	(part_data[site].VBG_sim & 0x1E)>>1;									//Put BG Bits 4:1 into 3:0
		}	
		
		for( i=0; i<5; i++ )
		{

			FOR_EACH_SITE( site )
			{
				if( i==0 )
					ms_eedata2[site].b.ee_data_trim_data23_16 = 0;	//sim code 0;
				else
					ms_eedata2[site].b.ee_data_trim_data23_16 = 1<<(i+3);	//shift into bit4-7 of the word, which is bit 20-23 of the register
			}

			serial.write( tmMap.eectrl0 );
			serial.write( ms_eedata0 );
			serial.write( ms_eedata1 );
			serial.write( ms_eedata2 );

			FOR_EACH_SITE( site )
			{
				ms_eedata0[site].b.trim_sel = 1;	//enable trim sims
			}
			serial.write( ms_eedata0 );		//loads data and trim_sel

			tmMap.eedata3.b.trim_wr = 1;
			serial.write( tmMap.eedata3 );

			serial.run();

			if ( useQMSforVDSmeasurements )
				measure_VDS_using_QMS( sim_results[i], vds_threshold, vds_choice, DSIndex );
			else
				measure_VDS( sim_results[i], vds_threshold, vds_choice, DSIndex );

			if(fastBin()) return( msSiteStat( MS_ALL ) );

			tmMap.eedata3.b.trim_wr = 0;	//disable the trim bus
			serial.write( tmMap.eedata3 );	//load trim_wr
			serial.run();

			FOR_EACH_SITE( site )
			{
				if( i==0)
				{
					pretrim_value[0][site] = sim_results[i][0][site];
					pretrim_value[1][site] = sim_results[i][1][site];
					pretrim_value[2][site] = sim_results[i][2][site];
				}
				else
				{
					sim_bitweight[i-1][0][site] = sim_results[i][0][site] - pretrim_value[0][site];
					sim_bitweight[i-1][1][site] = sim_results[i][1][site] - pretrim_value[1][site];
					sim_bitweight[i-1][2][site] = sim_results[i][2][site] - pretrim_value[2][site];
				}
			}

		}

		for( phase=PhaseA; phase<NUM_PHASES; phase++ )
		{
			FOR_EACH_SITE( site )
			{
				sim_values[0][phase][site] = pretrim_value[phase][site];
			}

			for( i=1; i<16; i++ )
			{
				if( (i & 0x1) == 1 )
					bits[0] = 1;
				else
					bits[0] = 0;

				if( (i & 0x2) == 2 )
					bits[1] = 1;
				else
					bits[1] = 0;

				if( (i & 0x4) == 4 )
					bits[2] = 1;
				else
					bits[2] = 0;

				if( (i & 0x8) == 8 )
					bits[3] = 1;
				else
					bits[3] = 0;

				FOR_EACH_SITE( site )
				{
					sim_values[i][phase][site] = pretrim_value[phase][site] + sim_bitweight[3][phase][site]*bits[3] + sim_bitweight[2][phase][site]*bits[2] + sim_bitweight[1][phase][site]*bits[1] + sim_bitweight[0][phase][site]*bits[0] + target;
					msLogResult( site, DSIndex, sim_values[i][phase][site] );
				}
				DSIndex++;
				if(fastBin()) return( msSiteStat( MS_ALL ) );
			}
		}

		for( i=0; i<16; i++ )
		{
			FOR_EACH_SITE( site )
			{
				if( i==0 )
				{
					best_code[site] = 0;
					best_error = sqrt( pow(sim_values[i][0][site], 2.0 ) + pow(sim_values[i][1][site], 2.0 ) + pow(sim_values[i][2][site], 2.0 ) );
				}
				else
				{
					code_error = sqrt( pow(sim_values[i][0][site], 2.0 ) + pow(sim_values[i][1][site], 2.0 ) + pow(sim_values[i][2][site], 2.0 ) );

					if( code_error < best_error )
					{
						best_code[site] = i;
						best_error = code_error;
					}
				}

				if( i==15 )
				{
					msLogResult( site, DSIndex, best_code[site] );
					msLogResult( site, DSIndex+1, sim_values[best_code[site]][0][site] );
					msLogResult( site, DSIndex+2, sim_values[best_code[site]][1][site] );
					msLogResult( site, DSIndex+3, sim_values[best_code[site]][2][site] );

					part_data[site].VDS_H_trim = part_data[site].VDS_H_code = best_code[site];
				}
			}	
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		DSIndex+=4;
		SetSubTestNumber(SubTestNmbr[DSIndex]);

		FOR_EACH_SITE( site )
		{
			ms_eedata0[site].b.trim_sel = 0;
			ms_eedata2[site].b.ee_data_trim_data23_16 = part_data[site].VDS_H_trim<<4;	//shift into bit4-7 of the word, which is bit 20-23 of the register
		}

		serial.write( tmMap.eectrl0 );
		serial.write( ms_eedata0 );
		serial.write( ms_eedata1 );
		serial.write( ms_eedata2 );

		FOR_EACH_SITE( site )
		{
			ms_eedata0[site].b.trim_sel = 1;	//enable trim sims
		}
		serial.write( ms_eedata0 );		//loads data and trim_sel

		tmMap.eedata3.b.trim_wr = 1;
		serial.write( tmMap.eedata3 );

		serial.run();

	}
	else
	{
		DSIndex+= 79;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	if ( useQMSforVDSmeasurements )
		measure_VDS_using_QMS( sim_results[5], vds_threshold, vds_choice, DSIndex );	//PostTrim
	else
		measure_VDS( sim_results[5], vds_threshold, vds_choice, DSIndex );	//PostTrim


	for( vds_threshold=VDS_0P45V; vds_threshold<VDS_LOOPSTOP; vds_threshold++ )
	{

		if( vds_threshold == VDS_0P45V )
			custMap.config4.bcom.VTH = 0x09; // 0.45V setting
		else if( vds_threshold == VDS_1P0V )
			custMap.config4.bcom.VTH = 0x14; // 1.00V setting
		else if( vds_threshold == VDS_2P1V )
			custMap.config4.bcom.VTH = 0x2A; // 2.1V setting
		else if( vds_threshold == VDS_MAXTHRESH )
			custMap.config4.bcom.VTH = 0x23; // 1.75V setting
		else 
			custMap.config4.bcom.VTH = 0x3F; // 3.15V setting

		serial.write( custMap.config4);
		serial.run();

		if( vds_threshold == VDS_3P15V )
		{
			vbb = VBB_MAX;
			sp100setcapload( VBB_spu , SP_FV, vbb, SP_100V, SP_500MA, 3 );
		}

		if( vds_threshold == VDS_MAXTHRESH )
		{
			vbb = VBB_MIN;
			sp100setcapload( VBB_spu , SP_FV, vbb, SP_100V, SP_500MA, 3 );
		}	

		if ( useQMSforVDSmeasurements )
			measure_VDS_using_QMS( results, vds_threshold, vds_choice, DSIndex );
		else
			measure_VDS( results, vds_threshold, vds_choice, DSIndex );
		
		if( vds_threshold == VDS_3P15V )
		{
			vbb = VBB_NOM;
			sp100setcapload( VBB_spu , SP_FV, vbb, SP_100V, SP_500MA, 3 );
			vbb = VBB_VREG_LO;
			sp100setcapload( VBB_spu , SP_FV, vbb, SP_100V, SP_500MA, 1 );
			if ( useQMSforVDSmeasurements )
				measure_VDS( results, vds_threshold, vds_choice, DSIndex );
			else
				measure_VDS( results, vds_threshold, vds_choice, DSIndex );
		}
		
		if( vds_threshold == VDS_MAXTHRESH )
		{
			vbb = VBB_NOM;
			sp100setcapload( VBB_spu , SP_FV, vbb, SP_100V, SP_500MA, 1 );
		}
		if(fastBin()) return( msSiteStat( MS_ALL ) );

	}

	sp100set( SA_spu, SP_OFF, 0.0, SP_10V, SP_2MA );
	sp100set( SB_spu, SP_OFF, 0.0, SP_10V, SP_2MA );
	sp100set( SC_spu, SP_OFF, 0.0, SP_10V, SP_2MA );

	dpinforce( "GATE_CONTROL_H", "---", DIG_HI, DIG_LO, MS_ALL );

	gpropenk(	GPK_SPUBTOGNDORDIFF_GP,
				GPK_SPUCTOGNDORDIFF_GP,
				GPK_SPUDTOGNDORDIFF_GP );


	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//	STB
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	cbitclose( C28_SPUTOCX_OR_SX_GP );
	lwait( T_MIXED_OPEN_CLOSE );

	sp100set( SA_spu, SP_FV, 0.0, SP_10V, SP_2MA );
	sp100set( SB_spu, SP_FV, 0.0, SP_10V, SP_2MA );
	sp100set( SC_spu, SP_FV, 0.0, SP_10V, SP_2MA );

	dpinforce( "GATE_CONTROL_L", "111", DIG_HI, DIG_LO, MS_ALL );
	vds_threshold = VDS_1P2V;
	vds_choice = VDS_L;
	custMap.config3.bcom.VTL = 0x18; //default 1.2V setting
	serial.write( custMap.config3);
	serial.run();

	if ((location==PACKAGETEST	&& temperature==HOT && limits==FT_LIMITS) ||	// trim in FT hot,
	 GetUserSwitch(FORCE_SIM) ||												// manually set sim
	 GetUserSwitch(FORCE_TRIM))													// or trim
	{
		tmMap.eectrl0.b.ee_addr_trim_addr = 14;		//reg 14 is BG trim

		FOR_EACH_SITE( site )
		{
			ms_eedata0[site].b.trim_sel					=	0;
			ms_eedata0[site].b.ee_data_trim_data7_0		=	((part_data[site].VBG_sim & 0x01)<<7) | part_data[site].OSC_trim;		//Put BG LSB into bit 7,	OSC Bits into 6:0
			ms_eedata1[site].b.ee_data_trim_data15_8	=	(part_data[site].VBG_sim & 0x1E)>>1;									//Put BG Bits 4:1 into 3:0
		}	
		
		for( i=0; i<5; i++ )
		{

			FOR_EACH_SITE( site )
			{
				if( i==0 )
					ms_eedata2[site].b.ee_data_trim_data23_16 = 0;	//sim code 0;
				else
					ms_eedata2[site].b.ee_data_trim_data23_16 = 1<<(i-1);	//shift into bit0-3 of the word, which is bit 16-19 of the register
			}

			serial.write( tmMap.eectrl0 );
			serial.write( ms_eedata0 );
			serial.write( ms_eedata1 );
			serial.write( ms_eedata2 );
	
			FOR_EACH_SITE( site )
			{
				ms_eedata0[site].b.trim_sel = 1;	//enable trim sims
			}
			serial.write( ms_eedata0 );		//loads data and trim_sel

			tmMap.eedata3.b.trim_wr = 1;
			serial.write( tmMap.eedata3 );

			serial.run();

			if ( useQMSforVDSmeasurements )
				measure_VDS_using_QMS( sim_results[i], vds_threshold, vds_choice, DSIndex );
			else
				measure_VDS( sim_results[i], vds_threshold, vds_choice, DSIndex );
			if(fastBin()) return( msSiteStat( MS_ALL ) );

			tmMap.eedata3.b.trim_wr = 0;	//disable the trim bus
			serial.write( tmMap.eedata3 );	//load trim_wr
			serial.run();

			FOR_EACH_SITE( site )
			{
				if( i==0)
				{
					pretrim_value[0][site] = sim_results[i][0][site];
					pretrim_value[1][site] = sim_results[i][1][site];
					pretrim_value[2][site] = sim_results[i][2][site];
				}
				else
				{
					sim_bitweight[i-1][0][site] = sim_results[i][0][site] - pretrim_value[0][site];
					sim_bitweight[i-1][1][site] = sim_results[i][1][site] - pretrim_value[1][site];
					sim_bitweight[i-1][2][site] = sim_results[i][2][site] - pretrim_value[2][site];
				}
			}

		}

		for( phase=PhaseA; phase<NUM_PHASES; phase++ )
		{
			for( i=1; i<16; i++ )
			{
				if( (i & 0x1) == 1 )
					bits[0] = 1;
				else
					bits[0] = 0;

				if( (i & 0x2) == 2 )
					bits[1] = 1;
				else
					bits[1] = 0;

				if( (i & 0x4) == 4 )
					bits[2] = 1;
				else
					bits[2] = 0;

				if( (i & 0x8) == 8 )
					bits[3] = 1;
				else
					bits[3] = 0;

			
				FOR_EACH_SITE( site )
				{
					sim_values[i][phase][site] = pretrim_value[phase][site] + sim_bitweight[3][phase][site]*bits[3] + sim_bitweight[2][phase][site]*bits[2] + sim_bitweight[1][phase][site]*bits[1] + sim_bitweight[0][phase][site]*bits[0] - target;
					msLogResult( site, DSIndex, sim_values[i][phase][site] );
				}
				DSIndex++;
				if(fastBin()) return( msSiteStat( MS_ALL ) );
			}
		}

		for( i=0; i<16; i++ )
		{
			FOR_EACH_SITE( site )
			{
				if( i==0 )
				{
					best_code[site] = 0;
					best_error = sqrt( pow(sim_values[i][0][site], 2.0 ) + pow(sim_values[i][1][site], 2.0 ) + pow(sim_values[i][2][site], 2.0 ) );
				}
				else
				{
					code_error = sqrt( pow(sim_values[i][0][site], 2.0 ) + pow(sim_values[i][1][site], 2.0 ) + pow(sim_values[i][2][site], 2.0 ) );

					if( code_error < best_error )
					{
						best_code[site] = i;
						best_error = code_error;
					}
				}

				if( i==15 )
				{
					msLogResult( site, DSIndex, best_code[site] );
					msLogResult( site, DSIndex+1, sim_values[best_code[site]][0][site] );
					msLogResult( site, DSIndex+2, sim_values[best_code[site]][1][site] );
					msLogResult( site, DSIndex+3, sim_values[best_code[site]][2][site] );

					part_data[site].VDS_L_trim = part_data[site].VDS_L_code = best_code[site];
				}
			}
		}
		DSIndex+=4;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE( site )
		{
			ms_eedata0[site].b.trim_sel = 0;
			ms_eedata2[site].b.ee_data_trim_data23_16 = part_data[site].VDS_L_trim;	//bit0-3 of the word, which is bit 16-19 of the register
		}

		serial.write( tmMap.eectrl0 );
		serial.write( ms_eedata0 );
		serial.write( ms_eedata1 );
		serial.write( ms_eedata2 );

		FOR_EACH_SITE( site )
		{
			ms_eedata0[site].b.trim_sel = 1;	//enable trim sims
		}
		serial.write( ms_eedata0 );		//loads data and trim_sel

		tmMap.eedata3.b.trim_wr = 1;
		serial.write( tmMap.eedata3 );

		serial.run();

	}
	else
	{
		DSIndex+= 79;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}

	if ( useQMSforVDSmeasurements )
		measure_VDS_using_QMS( sim_results[5], vds_threshold, vds_choice, DSIndex );	//PostTrim
	else
		measure_VDS( sim_results[5], vds_threshold, vds_choice, DSIndex );	//PostTrim


	for( vds_threshold=VDS_0P45V; vds_threshold<VDS_LOOPSTOP-1; vds_threshold++ )
	{

		if( vds_threshold == VDS_0P45V )
			custMap.config3.bcom.VTL = 0x09; // 0.45V setting
		else if( vds_threshold == VDS_1P0V )
			custMap.config3.bcom.VTL = 0x14; // 1.00V setting
		else if( vds_threshold == VDS_2P1V )
			custMap.config3.bcom.VTL = 0x2A; // 2.1V setting
		else 
			custMap.config3.bcom.VTL = 0x3F; // 3.15V setting

		serial.write( custMap.config3);
		serial.run();

		if( vds_threshold == VDS_3P15V )
		{
			vbb = VBB_MAX;
			sp100setcapload( VBB_spu , SP_FV, vbb, SP_100V, SP_500MA, 3 );
		}

		if ( useQMSforVDSmeasurements )
			measure_VDS_using_QMS( results, vds_threshold, vds_choice, DSIndex );
		else
			measure_VDS( results, vds_threshold, vds_choice, DSIndex );
		
		if( vds_threshold == VDS_3P15V )
		{
			vbb = VBB_NOM;
			sp100setcapload( VBB_spu , SP_FV, vbb, SP_100V, SP_500MA, 3 );
			vbb = VBB_MIN;
			sp100setcapload( VBB_spu , SP_FV, vbb, SP_100V, SP_500MA, 1 );
			if ( useQMSforVDSmeasurements )
				measure_VDS_using_QMS( results, vds_threshold, vds_choice, DSIndex );
			else
				measure_VDS( results, vds_threshold, vds_choice, DSIndex );
		
			vbb = VBB_NOM;
			sp100setcapload( VBB_spu , SP_FV, vbb, SP_100V, SP_500MA, 1 );
		}
	}
	dpinforce( "GATE_CONTROL_L", "---", DIG_HI, DIG_LO, MS_ALL );

	if ( useQMSforVDSmeasurements )
	{
		cbitclose( C16_SDOTODPIN_OR_BUFFER_GP );
		cbitopen( C48_SDODISC_OR_QMS_GP, C34_QMSDISC_OR_SDO_GP );
		qmsadcmode	( SDO_QMS_GP, QMS_ADC_OFF );
	}

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//	Offstate Open Load (uses same setup as VDSL
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	tmMap.ext_test1.b.tm_dis_bc = 0;	//enable the boot charge from Vreg to Cx
	serial.write( tmMap.ext_test1);

	custMap.config3.bcom.VTL = 0x18; //default 1.2V setting
	serial.write( custMap.config3);

	custMap.config5.b6.AOL = 0;		//enable open load
	custMap.config5.bcom.CPM = 3;	//vcp charge off
	serial.write( custMap.config5 );

	custMap.verifyCmd1.bcom.YPS = 3; //offstate open load
	custMap.verifyCmd1.bcom.YSC = 1; //-410uA on SA\SC and 2.5mA on SB
	serial.write( custMap.verifyCmd1 );

	serial.run();

	measure_OffState_OpenLoad( DSIndex );

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//	Offstate Phase Currents
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	custMap.verifyCmd1.bcom.YSK = 0; 
	custMap.verifyCmd1.bcom.YSC = 0;
	custMap.verifyCmd1.bcom.YPS = 0; 
	serial.write( custMap.verifyCmd1 );
	serial.run( );
	
	// Spike Analysis 27May2020 - GHA pin neg - J. Butland
	// Turn off SPUs below before changing range
	sp100set( SA_spu, SP_OFF, 0.0, SP_10V, SP_2MA );
	sp100set( SB_spu, SP_OFF, 0.0, SP_10V, SP_2MA );
	sp100set( SC_spu, SP_OFF, 0.0, SP_10V, SP_2MA );

	vbb = VBB_MAX;
	sp100setcapload( VBB_spu , SP_FV, vbb, SP_100V, SP_500MA, 3 );

	sp100set( SA_spu, SP_FV, 0.0, SP_100V, SP_10MA );
	sp100set( SB_spu, SP_FV, 0.0, SP_100V, SP_10MA );
	sp100set( SC_spu, SP_FV, 0.0, SP_100V, SP_10MA );
	lwait (1 MS );

	sp100mi( SA_spu, SP_MV_1X, SP_MI_10X, 21, 13.0 );
	groupgetresults( results_str, NUM_SITES );
	msScaleDataAll( 1E3, results_str, NUM_SITES );	//uA
	msLogResultAll( DSIndex++, results_str );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	sp100mi( SB_spu, SP_MV_1X, SP_MI_10X, 21, 13.0 );
	groupgetresults( results_str, NUM_SITES );
	msScaleDataAll( 1E3, results_str, NUM_SITES );	//uA
	msLogResultAll( DSIndex++, results_str );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	sp100mi( SC_spu, SP_MV_1X, SP_MI_10X, 21, 13.0 );
	groupgetresults( results_str, NUM_SITES );
	msScaleDataAll( 1E3, results_str, NUM_SITES );	//uA
	msLogResultAll( DSIndex++, results_str );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	sp100set( SA_spu, SP_FV, 50, SP_100V, SP_10MA );
	sp100set( SB_spu, SP_FV, 50, SP_100V, SP_10MA );
	sp100set( SC_spu, SP_FV, 50, SP_100V, SP_10MA );

	lwait (1 MS );

	/*custMap.verifyCmd1.bcom.YPS = 0; 
	serial.write( custMap.verifyCmd1 );
	serial.run( );*/
	lwait( 5 MS );

	sp100mi( SA_spu, SP_MV_1X, SP_MI_10X, 21, 13.0 );
	groupgetresults( results_str, NUM_SITES );
	msScaleDataAll( 1E3, results_str, NUM_SITES );	//uA
	msLogResultAll( DSIndex++, results_str );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	/*custMap.verifyCmd1.bcom.YPS = 0; 
	serial.write( custMap.verifyCmd1 );
	serial.run( );*/
	lwait (1 MS );

	sp100mi( SB_spu, SP_MV_1X, SP_MI_10X, 21, 13.0 );
	groupgetresults( results_str, NUM_SITES );
	msScaleDataAll( 1E3, results_str, NUM_SITES );	//uA
	msLogResultAll( DSIndex++, results_str );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	sp100mi( SC_spu, SP_MV_1X, SP_MI_10X, 21, 13.0 );
	groupgetresults( results_str, NUM_SITES );
	msScaleDataAll( 1E3, results_str, NUM_SITES );	//uA
	msLogResultAll( DSIndex++, results_str );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	vbb = VBB_NOM;
	sp100setcapload( VBB_spu , SP_FV, vbb, SP_100V, SP_500MA, 3 );

	sp100set( SA_spu, SP_FV, 3, SP_10V, SP_20MA );
	sp100set( SB_spu, SP_FV, 3, SP_10V, SP_20MA );
	sp100set( SC_spu, SP_FV, 3, SP_10V, SP_20MA );

	lwait( temperature == COLD ? 10 MSEC : 5 MSEC );

	// Measure sink and source currents with internally generated Vreg
	apu12set(VREG_APU_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );

	tmMap.t3_chp0.b.tm_t3_com = 0;		//turn on Vreg
	serial.write( tmMap.t3_chp0 );
	serial.run();

	cbitopen(C19_APUTOGHA_OR_HA_GP, C20_APUTOGHC_TO_HC_GP);
	lwait( 5 MSEC );

	custMap.verifyCmd1.bcom.YSK = 1;	//2.5mA sink
	custMap.verifyCmd1.bcom.YPS = 1; //phase A
	serial.write( custMap.verifyCmd1 );
	serial.run( );
	lwait( 15 MS );

	sp100mi( SA_spu, SP_MV_1X, SP_MI_1X, 21, 13.0 );
	groupgetresults( results_str, NUM_SITES );
	msLogResultAll( DSIndex++, results_str );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	custMap.verifyCmd1.bcom.YPS = 0; //phase B
	serial.write( custMap.verifyCmd1 );
	serial.run( );
	lwait( 15 MS );
	
	sp100mi( SB_spu, SP_MV_1X, SP_MI_1X, 21, 13.0 );
	groupgetresults( results_str, NUM_SITES );
	msLogResultAll( DSIndex++, results_str );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	custMap.verifyCmd1.bcom.YPS = 2; //phase C
	serial.write( custMap.verifyCmd1 );
	serial.run( );
	lwait( 15 MS );

	sp100mi( SC_spu, SP_MV_1X, SP_MI_1X, 21, 13.0 );
	groupgetresults( results_str, NUM_SITES );
	msLogResultAll( DSIndex++, results_str );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	// measure offstate source currents at Sx = 1 V.
	sp100set( SA_spu, SP_FV, 1, SP_10V, SP_20MA );
	sp100set( SB_spu, SP_FV, 1, SP_10V, SP_20MA );
	sp100set( SC_spu, SP_FV, 1, SP_10V, SP_20MA );

	custMap.verifyCmd1.bcom.YSK = 0;
	custMap.verifyCmd1.bcom.YPS = 1; //phase A
	serial.write( custMap.verifyCmd1 );
	serial.run( );

	// Toggle gate on nthen off before measurement.
	dpinforce( "GATE_CONTROL_H", "100", DIG_HI, DIG_LO, MS_ALL );
	lwait( 5 MSEC );
	dpinforce( "GATE_CONTROL_H", "000", DIG_HI, DIG_LO, MS_ALL );
	lwait( 30 MS );

	sp100mi( SA_spu, SP_MV_10X, SP_MI_1X, 21, 13.0 );
	groupgetresults( results_str, NUM_SITES );
	msScaleDataAll( 1E3, results_str, NUM_SITES );	//uA
	msLogResultAll( DSIndex++, results_str );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	custMap.verifyCmd1.bcom.YPS = 0; //phase B
	serial.write( custMap.verifyCmd1 );
	serial.run( );
	// Toggle gate on nthen off before measurement.
	dpinforce( "GATE_CONTROL_H", "010", DIG_HI, DIG_LO, MS_ALL );
	lwait( 5 MSEC );
	dpinforce( "GATE_CONTROL_H", "000", DIG_HI, DIG_LO, MS_ALL );
	lwait( 30 MS );

	sp100mi( SB_spu, SP_MV_10X, SP_MI_1X, 21, 13.0 );
	groupgetresults( results_str, NUM_SITES );
	msScaleDataAll( 1E3, results_str, NUM_SITES );	//uA
	msLogResultAll( DSIndex++, results_str );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	custMap.verifyCmd1.bcom.YPS = 2; //phase C
	serial.write( custMap.verifyCmd1 );
	serial.run( );
	// Toggle gate on nthen off before measurement.
	dpinforce( "GATE_CONTROL_H", "001", DIG_HI, DIG_LO, MS_ALL );
	lwait( 5 MSEC );
	dpinforce( "GATE_CONTROL_H", "000", DIG_HI, DIG_LO, MS_ALL );
	lwait( 30 MS );

	sp100mi( SC_spu, SP_MV_10X, SP_MI_1X, 21, 13.0 );
	groupgetresults( results_str, NUM_SITES );
	msScaleDataAll( 1E3, results_str, NUM_SITES );	//uA
	msLogResultAll( DSIndex++, results_str );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	custMap.verifyCmd1.bcom.YSC = 1;	//400uA source
	custMap.verifyCmd1.bcom.YPS = 1; //phase A
	serial.write( custMap.verifyCmd1 );
	serial.run( );
	// Toggle gate on nthen off before measurement.
	dpinforce( "GATE_CONTROL_H", "100", DIG_HI, DIG_LO, MS_ALL );
	lwait( 5 MSEC );
	dpinforce( "GATE_CONTROL_H", "000", DIG_HI, DIG_LO, MS_ALL );
	lwait( 30 MS );

	sp100mi( SA_spu, SP_MV_10X, SP_MI_1X, 21, 13.0 );
	groupgetresults( results_str, NUM_SITES );
	msScaleDataAll( 1E3, results_str, NUM_SITES );	//uA
	msLogResultAll( DSIndex++, results_str );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	custMap.verifyCmd1.bcom.YPS = 0; //phase B
	serial.write( custMap.verifyCmd1 );
	serial.run( );
	// Toggle gate on nthen off before measurement.
	dpinforce( "GATE_CONTROL_H", "010", DIG_HI, DIG_LO, MS_ALL );
	lwait( 5 MSEC );
	dpinforce( "GATE_CONTROL_H", "000", DIG_HI, DIG_LO, MS_ALL );
	lwait( 30 MS );

	sp100mi( SB_spu, SP_MV_10X, SP_MI_1X, 21, 13.0 );
	groupgetresults( results_str, NUM_SITES );
	msScaleDataAll( 1E3, results_str, NUM_SITES );	//uA
	msLogResultAll( DSIndex++, results_str );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	custMap.verifyCmd1.bcom.YPS = 2; //phase C
	serial.write( custMap.verifyCmd1 );
	serial.run( );
	// Toggle gate on nthen off before measurement.
	dpinforce( "GATE_CONTROL_H", "001", DIG_HI, DIG_LO, MS_ALL );
	lwait( 5 MSEC );
	dpinforce( "GATE_CONTROL_H", "000", DIG_HI, DIG_LO, MS_ALL );
	lwait( 30 MS );

	sp100mi( SC_spu, SP_MV_10X, SP_MI_1X, 21, 13.0 );
	groupgetresults( results_str, NUM_SITES );
	msScaleDataAll( 1E3, results_str, NUM_SITES );	//uA
	msLogResultAll( DSIndex++, results_str );
	if(fastBin()) return( msSiteStat( MS_ALL ) );

	custMap.verifyCmd1.bcom.YSK = 0; 
	custMap.verifyCmd1.bcom.YSC = 0;
	custMap.verifyCmd1.bcom.YPS = 0; 
	serial.write( custMap.verifyCmd1 );
	serial.run( );

	// back to previouse Sx voltage
	sp100set( SA_spu, SP_FV, 6, SP_10V, SP_20MA );
	sp100set( SB_spu, SP_FV, 6, SP_10V, SP_20MA );
	sp100set( SC_spu, SP_FV, 6, SP_10V, SP_20MA );

	// Back to original conditions
	tmMap.t3_chp0.b.tm_t3_com = 7;		//turn off Vreg
	serial.write( tmMap.t3_chp0 );
	serial.run();

	apu12set( VREG_APU_GP, APU12_FV, 15.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	dpinforce( "GATE_CONTROL_H", "XXX", DIG_HI, DIG_LO, MS_ALL );
	cbitclose(C19_APUTOGHA_OR_HA_GP, C20_APUTOGHC_TO_HC_GP);
	lwait( 5 MSEC );

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//	Phase Comparator
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	cbitclose( C48_SDODISC_OR_QMS_GP, C34_QMSDISC_OR_SDO_GP );
	cbitopen( C17_SDOTOQMS_OR_BUFFER_GP );
	lwait( 1 MS );

	tmMap.ext_test2.b.tm_phasem = 1;	//mux out Phase DAC on SDO
	serial.write( tmMap.ext_test2 );
	tmMap.ext_test1.b.tm_en_atb = 1;
	serial.write( tmMap.ext_test1 );
	serial.run();

	mcumode	(MCU_CH2, MCU_CLK, 2, MCU_CLKPSQ1, MCU_TRIGNORMAL, 0.0 );
	mcuconnect( MCU_CH2, "GROUP%d",  QMS0_GP);

	qmsset( QMS0_GP, QMS_10V, QMS_400KHZ );
	qmspedestal( QMS0_GP, QMS_PED_ON, 4, QMS_0p9X );
	qmsadcmode( QMS0_GP, QMS_ADC16 );

	lwait( 1 MS );
	mcurun( MCU_NOANALOG, "VPT_levels" );

	namearray( "PhaseComp", NAMEARRAY_QMS_DSP, QMS0_GP, 1 );
	
	for( i=0; i<64; i++ )
	{
		start = 1+i*25;
		stop = start+24;

		dspaverage( "PhaseComp", start, stop );
		groupgetresults( results_str, NUM_SITES );
		msLogResultAll( DSIndex++, results_str );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

	}

	mcumode	(MCU_CH2, MCU_CLK, 2, MCU_CLKPSQ1, MCU_TRIGNORMAL, 0.0 );
	mcuconnect( MCU_CHLOFF, "GROUP%d",  QMS0_GP);

	qmspedestal( QMS0_GP, QMS_PED_OFF, 4, QMS_0p9X );
	qmsadcmode( QMS0_GP, QMS_ADC_OFF );
	qmsset( QMS0_GP, QMS_OFF, QMS_400KHZ );

	cbitopen( C48_SDODISC_OR_QMS_GP, C34_QMSDISC_OR_SDO_GP );
	cbitclose( C17_SDOTOQMS_OR_BUFFER_GP );

	custMap.config6.bcom.VPT = 32;
	serial.write( custMap.config6 );
	tmMap.ext_test2.b.tm_phasem = 0;
	serial.write( tmMap.ext_test2 );
	tmMap.ext_test1.b.tm_en_atb = 0;
	serial.write( tmMap.ext_test1 );
	serial.run();

	measure_phase_comp( DSIndex );

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//	LSS Disconnect
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	bool  LSS_verify_I_adcmode=false;

	cbitopen( C59_GNDDISC_OR_LSSX_GP );

	// Spike LSSx neg - Set LSSx to 0V
	apu12set( LSSXPINS_GP, APU12_FV, 0, APU12_10V, APU12_100UA, APU12_PIN_TO_VI );

	apu12set( LSSA_APU_GP, APU12_FV, LSSA_AWG_Data[0], APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( LSSB_APU_GP, APU12_FV, LSSA_AWG_Data[0], APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( LSSC_APU_GP, APU12_FV, LSSA_AWG_Data[0], APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	for( phase=PhaseA; phase<NUM_PHASES; phase++ )
	{
		if( phase == PhaseA )
		{
			apu12set( LSSA_APU_GP, APU12_FVAWG, LSSA_AWG_Data[0], APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
			apu12awgselect( LSSA_APU_GP, LSSA_AWG );
			if( LSS_verify_I_adcmode )
				apu12adcmode( LSSA_APU_GP , APU12_MI_1X, 1 );

			FOR_EACH_SITE( site )
			{
				mcumode	(MCU_CH2+site, MCU_CLK, 2, MCU_CLKPSQ0+site, MCU_TRIGNORMAL, 0.0 );
				mcuconnect( MCU_CH2+site, "APU12_%d", LSSAa[site] );
			}
			namearray( LSSA_AWG, NAMEARRAY_APU12AWG, LSSA_APU_GP, 1 );

			tmMap.dtmux.b.tmux_sel = MON_LSSA_DISC;
			serial.write( tmMap.dtmux );
			serial.run();

		}
		else if (phase == PhaseB )
		{
			apu12set( LSSB_APU_GP, APU12_FVAWG, LSSA_AWG_Data[0], APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
			apu12awgselect( LSSB_APU_GP, LSSB_AWG );
			if( LSS_verify_I_adcmode )
				apu12adcmode( LSSB_APU_GP , APU12_MI_1X, 1 );

			FOR_EACH_SITE( site )
			{
				mcumode	(MCU_CH2+site, MCU_CLK, 2, MCU_CLKPSQ0+site, MCU_TRIGNORMAL, 0.0 );
				mcuconnect( MCU_CH2+site, "APU12_%d", LSSBa[site] );
			}
			
			tmMap.dtmux.b.tmux_sel = MON_LSSB_DISC;
			serial.write( tmMap.dtmux );
			serial.run();

		}
		else
		{
			apu12set( LSSC_APU_GP, APU12_FVAWG, LSSA_AWG_Data[0], APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
			apu12awgselect( LSSC_APU_GP, LSSC_AWG );
			if( LSS_verify_I_adcmode )
				apu12adcmode( LSSC_APU_GP , APU12_MI_1X, 1 );

			FOR_EACH_SITE( site )
			{
				mcumode	(MCU_CH2+site, MCU_CLK, 2, MCU_CLKPSQ0+site, MCU_TRIGNORMAL, 0.0 );
				mcuconnect( MCU_CH2+site, "APU12_%d", LSSCa[site] );
			}

			tmMap.dtmux.b.tmux_sel = MON_LSSC_DISC;
			serial.write( tmMap.dtmux );
			serial.run();

		}

		mcurun( MCU_NOANALOG, "LSS_Disconnect" );

		FOR_EACH_SITE( site )
		{
			num_fails = dpingetfaildata( "SDO", FailData, 2, site );

			if( num_fails == 2 )
			{
				accumR[site].start = accumR[site].stop = 300 - FailData[0].loop_count;
				accumF[site].start = accumF[site].stop = 600 - FailData[1].loop_count;

			}
			else
			{
				accumR[site].start = accumR[site].stop = 1;
				accumF[site].start = accumF[site].stop = 1;
			}

		}

		groupsetaccumulator( accumR, NUM_SITES );
		average( LSSA_AWG, USE_ACCUM, USE_ACCUM );
		groupgetresults( results_rise, NUM_SITES );
		msLogResultAll( DSIndex++, results_rise );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		groupsetaccumulator( accumF, NUM_SITES );
		average( LSSA_AWG, USE_ACCUM, USE_ACCUM );
		groupgetresults( results_fall, NUM_SITES );
		msLogResultAll( DSIndex++, results_fall );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE( site )
		{
			hyst = (results_rise[site].value - results_fall[site].value)*1E3;
			msLogResult( site, DSIndex, hyst );
		}
		DSIndex++;
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		if( LSS_verify_I_adcmode )
		{
			if( phase == PhaseA )
			{
				blockread( LSSA_APU_GP, 600 );
				namearray( "LSS Current", NAMEARRAY_APU12ADC, LSSA_APU_GP, 1 );
			}
			else if ( phase == PhaseB )
			{
				blockread( LSSB_APU_GP, 600 );
				namearray( "LSS Current", NAMEARRAY_APU12ADC, LSSB_APU_GP, 1 );
			}
			else
			{ 
				blockread( LSSC_APU_GP, 600 );
				namearray( "LSS Current", NAMEARRAY_APU12ADC, LSSC_APU_GP, 1 );
			}
			average( "LSS Current", 1, 599 );
		}
		else
		{
			lwait( 1 MSEC );
			if( phase == PhaseA )
				apu12mi(LSSA_APU_GP , APU12_MI_1X, 52, 13.0 );		
			else if ( phase == PhaseB )
				apu12mi(LSSB_APU_GP , APU12_MI_1X, 52, 13.0 );
			else
				apu12mi(LSSC_APU_GP , APU12_MI_1X, 52, 13.0 );
		}

		groupgetresults( results_str, NUM_SITES );
		msScaleDataAll(1E3, results_str, NUM_SITES );
		msLogResultAll( DSIndex++, results_str );
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		if( phase == PhaseA )
		{
			apu12set( LSSA_APU_GP, APU12_FV, LSSA_AWG_Data[0], APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
			if( LSS_verify_I_adcmode )
				apu12adcmode( LSSA_APU_GP , APU12_ADC_OFF, 1 );

			FOR_EACH_SITE( site )
				mcuconnect( MCU_CHLOFF, "APU12_%d", LSSAa[site] );

		}
		else if (phase == PhaseB )
		{
			apu12set( LSSB_APU_GP, APU12_FV, LSSA_AWG_Data[0], APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
			if( LSS_verify_I_adcmode )
				apu12adcmode( LSSB_APU_GP , APU12_ADC_OFF, 1 );

			FOR_EACH_SITE( site )
				mcuconnect( MCU_CHLOFF, "APU12_%d", LSSBa[site] );
		}
		else
		{
			apu12set( LSSC_APU_GP, APU12_FV, LSSA_AWG_Data[0], APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
			if( LSS_verify_I_adcmode )
				apu12adcmode( LSSC_APU_GP , APU12_ADC_OFF, 1 );

			FOR_EACH_SITE( site )
				mcuconnect( MCU_CHLOFF, "APU12_%d", LSSCa[site] );
		}
	}

	apu12set( LSSA_APU_GP, APU12_OFF, LSSA_AWG_Data[0], APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( LSSB_APU_GP, APU12_OFF, LSSA_AWG_Data[0], APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	apu12set( LSSC_APU_GP, APU12_OFF, LSSA_AWG_Data[0], APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	cbitclose( C59_GNDDISC_OR_LSSX_GP );

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//	Cleanup
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	apu12set( VREG_APU_GP, APU12_OFF, 14.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	sp100setcapload( VBB_spu , SP_FV, 0.0, SP_100V, SP_500MA, 3 );
	sp100set( SA_spu, SP_OFF, 0.0, SP_10V, SP_2MA );
	sp100set( SB_spu, SP_OFF, 0.0, SP_10V, SP_2MA );
	sp100set( SC_spu, SP_OFF, 0.0, SP_10V, SP_2MA );
	lwait (1 MS );
	sp100set( VBB_spu , SP_OFF, 0.0, SP_100V, SP_500MA );
	
	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	
	cbitclose( C57_GNDDISC_OR_SX_USRBIT_S1 ); //open Sx

	cbitopen(	C25_SPUDISC_OR_VBRG_SX_GP,
				C26_SPUTOVBRG_OR_SX_GP,
				C27_SPUDISC_OR_CX_SX_GP,
				C28_SPUTOCX_OR_SX_GP );

	gprclosem(	GPM_UP2_APU_GP );
	gpropenk(	GPK_SPUBTOGNDORDIFF_GP,
				GPK_SPUCTOGNDORDIFF_GP,
				GPK_SPUDTOGNDORDIFF_GP );
				
	matoff( SPUA_H_MATIN_GP, VBB_MTX_MAT_GP , FALSE );	//SPU0 to VBB
	lwait( T_MIXED_OPEN_CLOSE ); 
	
	dpinforce( "STRn", "1",3.3, 0.0, MS_ALL );			//per GA 11/30/17 hold STRn hi through power-up before test mode, prevent false frame
	lwait( 100 );

	apu12setcapload( VBB_APU_GP, APU12_FV, VBB_NOM, APU12_30V, APU12_100MA, Tramp( VBB_NOM, 100, 2.3), APU12_PIN_TO_VI );
	apu12set( VREG_APU_GP, APU12_FV, 14.5, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
	
	if( product == A491061 )
		apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	
	custMap.reset();
	tmMap.reset();

	//////////////////////////////////////
	// Power-up the DUT
	if( product == A491061 )
		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_OFF, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "-", DIG_HI, DIG_LO, MS_ALL );
	}

	lwait( 1 MS );
	Test_Mode_Key();	// unlock the test mode registers
	lwait( 1 MS );


    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC

void	measure_VDS_using_QMS( double sim_results[3][NUM_SITES], VDS_TYPE vds_threshold , VDS_CHOICE vds_choice, int &dsIndex)
{
	enum tjaaComparatorCode
	{
		HSAonSDO = 0x4d,
		HSBonSDO,
		HSConSDO,
		LSAonSDO,
		LSBonSDO,
		LSConSDO
	};

	bool usePeakForVDSThresholds = false;


	SPU_TYPE	VBB_spu, SA_spu, SB_spu, SC_spu;
	SA_spu = SPU_B_GP;
	SB_spu = SPU_C_GP;
	SC_spu = SPU_D_GP;

	char	awg_pattern_S[20],
			sequenceName[20];

	double target_value[6] = {  1.2,  0.45,  1.0,  2.1,  3.15,  1.75 };

	double start_value;
	
	double threshold[NUM_SITES];

	int	clock_channel[NUM_SITES] = { MCU_CH2, MCU_CH3, MCU_CH4, MCU_CH5 },
		SA_spu_array[NUM_SITES] = { 1, 9, 27, 37 },
		SB_spu_array[NUM_SITES] = { 2, 10, 30, 38 },
		SC_spu_array[NUM_SITES] = { 3, 11, 31, 39 },
		site,
		startPoint,
		stopPoint;

	RESULTS_STR	firstEdge[NUM_SITES],
				lastEdge[NUM_SITES];

	AWGGen localAWG;

	
	switch ( vds_threshold )
	{
		case VDS_1P2V :
			localAWG  = vds_choice == VDS_H ? VDS_1p20V_HS : VDS_1p20V_LS;
			break;
		case VDS_0P45V :
			localAWG  = vds_choice == VDS_H ? VDS_0p45V_HS : VDS_0p45V_LS;
			break;
		case VDS_1P0V :
			localAWG  = vds_choice == VDS_H ? VDS_1p00V_HS : VDS_1p00V_LS;
			break;
		case VDS_2P1V :
			localAWG  = vds_choice == VDS_H ? VDS_2p10V_HS : VDS_2p10V_LS;
			break;
		case VDS_3P15V :
			localAWG  = vds_choice == VDS_H ? VDS_3p15V_HS : VDS_3p15V_LS;
			break;
		case VDS_MAXTHRESH :
			localAWG  = VDS_MaxThresh;
	}

	strcpy ( awg_pattern_S, localAWG.cAwgName );
	strcpy ( sequenceName, localAWG.cSeq );
	start_value = localAWG.dSegmentStartValue[0];
	startPoint = localAWG.iSegmentStartPt[0];
	stopPoint = localAWG.iSegmentStopPt[0];

	sp100set( SA_spu, SP_FVAWG, start_value, SP_10V, SP_2MA );
	sp100set( SB_spu, SP_FVAWG, start_value, SP_10V, SP_2MA );
	sp100set( SC_spu, SP_FVAWG, start_value, SP_10V, SP_2MA );

	sp100awgselect(SA_spu, awg_pattern_S  );
	sp100awgselect(SB_spu, awg_pattern_S  );
	sp100awgselect(SC_spu, awg_pattern_S  );

	for ( unsigned int phase = PhaseA; phase < NUM_PHASES; phase++ )
	{
		switch (phase)
		{
			case PhaseA :
				mcuconnect ( MCU_CH0, "GROUP%d, GROUP%d", SA_spu, SDO_QMS_GP );
				tmMap.dtmux.b.tmux_sel = vds_choice == VDS_H ? HSAonSDO : LSAonSDO;
				break;
			case PhaseB :
				mcuconnect ( MCU_CH0, "GROUP%d, GROUP%d", SB_spu, SDO_QMS_GP );
				tmMap.dtmux.b.tmux_sel = vds_choice == VDS_H ? HSBonSDO : LSBonSDO;
				break;
			case PhaseC :
				mcuconnect ( MCU_CH0, "GROUP%d, GROUP%d", SC_spu, SDO_QMS_GP );
				tmMap.dtmux.b.tmux_sel = vds_choice == VDS_H ? HSConSDO : LSConSDO;
		}

		serial.write(tmMap.dtmux);
		serial.run();

		lwait( 5 MS );	
		mcurun( sequenceName, MCU_NODIGITAL );

		namearray( "VDSMON", NAMEARRAY_QMS_DSP, SDO_QMS_GP, 1 );
		dspduplicate( "VDSMON", "dVDSMON", 2, localAWG.iTotalNumPts );
		dspsubtract( "VDSMON", "dVDSMON", "dVDSMON", 1, localAWG.iTotalNumPts-1 );
		dspabsval( "dVDSMON", "dVDSMONabsval", 1, localAWG.iTotalNumPts-1 );

		if ( usePeakForVDSThresholds )
			Results(dsppeakat( "dVDSMONabsval", 1, localAWG.iTotalNumPts-1, PEAK_HI ), firstEdge, NUM_SITES, 1, 100);
		else
		{
			Results(dspwhereat("VDSMON", startPoint, localAWG.iTotalNumPts-1 , 1.5 ), firstEdge, NUM_SITES, 1, 100);
			Results(dspwhereat("VDSMON", localAWG.iTotalNumPts-1, startPoint , 1.5 ), lastEdge, NUM_SITES, 1, 110);
		}
	
		FOR_EACH_SITE (site)
		{	
			if ( (firstEdge[site].value > startPoint) && (firstEdge[site].value < stopPoint) )
				threshold [site] = localAWG.AWGLoopUp(firstEdge[site].value) * (vds_choice == VDS_H ? -1.0 : 1.0);
			else
				threshold [site] = -99.0;
/*
				if ( (firstEdge[site].value > startPoint) && (firstEdge[site].value < stopPoint)
					&& (lastEdge[site].value > startPoint) && (lastEdge[site].value < stopPoint) 
					&& (lastEdge[site].value >= firstEdge[site].value ))
					threshold [site] = localAWG.AWGLoopUp ((firstEdge[site].value + lastEdge[site].value ) / 2.0 ) * (vds_choice == VDS_H ? -1.0 : 1.0);
				else
					threshold [site] = -99.0;
*/
			msLogResult(site, dsIndex, threshold[site]);
		}
		dsIndex++;

		if(fastBin()) return;

		if( vds_threshold != VDS_MAXTHRESH )
		{
			FOR_EACH_SITE (site)
			{
				threshold [site] -= target_value[vds_threshold];
				threshold [site] *= 1.0E3;
				msLogResult(site, dsIndex, threshold[site]);
				sim_results[phase][site] = threshold[site];
			}
			dsIndex++;
			if(fastBin()) return;
		}

		switch (phase)
		{
			case PhaseA :
				mcuconnect ( MCU_CHLOFF, "GROUP%d, GROUP%d", SA_spu, SDO_QMS_GP );
				sp100set( SA_spu, SP_FV, 0.0, SP_10V, SP_2MA );
				break;
			case PhaseB :
				mcuconnect ( MCU_CHLOFF, "GROUP%d, GROUP%d", SB_spu, SDO_QMS_GP );
				sp100set( SB_spu, SP_FV, 0.0, SP_10V, SP_2MA );
				break;
			case PhaseC :
				mcuconnect ( MCU_CHLOFF, "GROUP%d, GROUP%d", SC_spu, SDO_QMS_GP );
				sp100set( SC_spu, SP_FV, 0.0, SP_10V, SP_2MA );
		}
	}
}

void	measure_VDS( double sim_results[3][NUM_SITES], VDS_TYPE vds_threshold , VDS_CHOICE vds_choice, int &dsIndex)
{
	SPU_TYPE	VBB_spu, SA_spu, SB_spu, SC_spu;
	SA_spu = SPU_B_GP;
	SB_spu = SPU_C_GP;
	SC_spu = SPU_D_GP;


	char *awg_pattern_SA[2][6] = 	
				{
					{ VDS_1p20V_HSA_AWG, VDS_0p45V_HSA_AWG, VDS_1p00V_HSA_AWG, VDS_2p10V_HSA_AWG, VDS_3p15V_HSA_AWG, VDS_MaxThreshA_AWG },
					{ VDS_1p20V_LSA_AWG, VDS_0p45V_LSA_AWG, VDS_1p00V_LSA_AWG, VDS_2p10V_LSA_AWG, VDS_3p15V_LSA_AWG, VDS_MaxThreshA_AWG },
				};
	char *awg_pattern_SB[2][6] = 	
				{
					{ VDS_1p20V_HSB_AWG, VDS_0p45V_HSB_AWG, VDS_1p00V_HSB_AWG, VDS_2p10V_HSB_AWG, VDS_3p15V_HSB_AWG, VDS_MaxThreshB_AWG },
					{ VDS_1p20V_LSB_AWG, VDS_0p45V_LSB_AWG, VDS_1p00V_LSB_AWG, VDS_2p10V_LSB_AWG, VDS_3p15V_LSB_AWG, VDS_MaxThreshB_AWG },
				};
	char *awg_pattern_SC[2][6] = 	
				{
					{ VDS_1p20V_HSC_AWG, VDS_0p45V_HSC_AWG, VDS_1p00V_HSC_AWG, VDS_2p10V_HSC_AWG, VDS_3p15V_HSC_AWG, VDS_MaxThreshC_AWG },
					{ VDS_1p20V_LSC_AWG, VDS_0p45V_LSC_AWG, VDS_1p00V_LSC_AWG, VDS_2p10V_LSC_AWG, VDS_3p15V_LSC_AWG, VDS_MaxThreshC_AWG },
				};	

	double target_value[6] = {  1.2,  0.45,  1.0,  2.1,  3.15,  1.75 };
	
	double start_value[2][6] =
				{
					{ VDS_1p20V_HSC_AWG_Data[0], VDS_0p45V_HSC_AWG_Data[0], VDS_1p00V_HSC_AWG_Data[0], VDS_2p10V_HSC_AWG_Data[0], VDS_3p15V_HSC_AWG_Data[0], VDS_MaxThreshC_AWG_Data[0] },
					{ VDS_1p20V_LSC_AWG_Data[0], VDS_0p45V_LSC_AWG_Data[0], VDS_1p00V_LSC_AWG_Data[0], VDS_2p10V_LSC_AWG_Data[0], VDS_3p15V_LSC_AWG_Data[0], VDS_MaxThreshC_AWG_Data[0] },
				};	

	char *digital_pattern[2] = 	{ "VDS_HS_Monitor", "VDS_LS_Monitor" };

	int	clock_channel[NUM_SITES] = { MCU_CH2, MCU_CH3, MCU_CH4, MCU_CH5 },
		psq_select[NUM_SITES] = { MCU_CLKPSQ0, MCU_CLKPSQ1, MCU_CLKPSQ2, MCU_CLKPSQ3 },
		SA_spu_array[NUM_SITES] = { 1, 9, 27, 37 },
		SB_spu_array[NUM_SITES] = { 2, 10, 30, 38 },
		SC_spu_array[NUM_SITES] = { 3, 11, 31, 39 },
		num_fails, site;

	DPIN_FAILSTR	FailData[3];
	ACCUMULATOR_STR	accumA[NUM_SITES], accumB[NUM_SITES], accumC[NUM_SITES];
	RESULTS_STR	results[NUM_SITES];

	sp100set( SA_spu, SP_FVAWG, start_value[vds_choice][vds_threshold], SP_10V, SP_2MA );
	sp100set( SB_spu, SP_FVAWG, start_value[vds_choice][vds_threshold], SP_10V, SP_2MA );
	sp100set( SC_spu, SP_FVAWG, start_value[vds_choice][vds_threshold], SP_10V, SP_2MA );

	sp100awgselect(SA_spu, awg_pattern_SA[vds_choice][vds_threshold]  );
	sp100awgselect(SB_spu, awg_pattern_SB[vds_choice][vds_threshold]  );
	sp100awgselect(SC_spu, awg_pattern_SC[vds_choice][vds_threshold]  );

	FOR_EACH_SITE( site )
	{
		mcumode	(clock_channel[site], MCU_CLK, 2, psq_select[site], MCU_TRIGNORMAL, 0.0 );
		mcuconnect( clock_channel[site], "SP100_%d, SP100_%d, SP100_%d", SA_spu_array[site], SB_spu_array[site], SC_spu_array[site] );
	}
	
    lwait( 5 MS );	
	mcurun( MCU_NOANALOG, digital_pattern[vds_choice] );
	namearray( awg_pattern_SA[vds_choice][vds_threshold], NAMEARRAY_SP100_AWG, SA_spu, 1 );
	namearray( awg_pattern_SB[vds_choice][vds_threshold], NAMEARRAY_SP100_AWG, SB_spu, 1 );
	namearray( awg_pattern_SC[vds_choice][vds_threshold], NAMEARRAY_SP100_AWG, SC_spu, 1 );


	FOR_EACH_SITE( site )
	{
		num_fails = dpingetfaildata( "SDO", FailData, 3, site );

		if( num_fails == 3 )
		{
			accumA[site].start = accumA[site].stop = 250 - FailData[0].loop_count;
			accumB[site].start = accumB[site].stop = 250 + 250 - FailData[1].loop_count;
			accumC[site].start = accumC[site].stop = 500 + 250 - FailData[2].loop_count;
		}
		else
		{
			accumA[site].start = accumA[site].stop = 1;
			accumB[site].start = accumB[site].stop = 1;
			accumC[site].start = accumC[site].stop = 1;
		}

	}



	if( drv.Which_Plot(	PLOT_STB_STG_THRESHOLDS) )
	{
		double	locationA[NUM_SITES][1], 
				locationB[NUM_SITES][1], 
				locationC[NUM_SITES][1];

		PLOT_ANNOT_STR	paStruct[NUM_SITES];
 
		paStruct[0].color = 0; //Red
		paStruct[1].color = 3; //Yellow
		paStruct[2].color = 5; //White
		paStruct[3].color = 6; //Grey

		paStruct[0].lineType = paStruct[1].lineType = paStruct[2].lineType = paStruct[3].lineType = 1;

		sprintf_s( paStruct[0].lineText, 32, "|t Site 1");
		sprintf_s( paStruct[1].lineText, 32, "|H Site 2");
		sprintf_s( paStruct[2].lineText, 32, "|b Site 3");
		sprintf_s( paStruct[3].lineText, 32, "|h Site 4");
		
		 for( site =MS_SITE1; site<NUM_SITES;site++)
		 {
            if(msSiteStat(site))
			{
				locationA[site][0] = accumA[site].start;
				locationB[site][0] = accumB[site].start;
				locationC[site][0] = accumC[site].start;
			}
			else
			{
				locationA[site][0] = 1;
				locationB[site][0] = 251;
				locationC[site][0] = 551;
			}
		 }

		plotsetunits( awg_pattern_SA[vds_choice][vds_threshold],PLOT_SAMPLES, NULL );	//to get the annotation lines below, this has to be samples
		plotsetunits( awg_pattern_SB[vds_choice][vds_threshold],PLOT_SAMPLES, NULL );	//to get the annotation lines below, this has to be samples
		plotsetunits( awg_pattern_SC[vds_choice][vds_threshold],PLOT_SAMPLES, NULL );	//to get the annotation lines below, this has to be samples
		plotsetannotation(awg_pattern_SA[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationA[0], 1, NULL );
		plotsetannotation(awg_pattern_SB[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationB[0], 1, NULL );
		plotsetannotation(awg_pattern_SC[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationC[0], 1, NULL );
		
		plotsetannotation(awg_pattern_SA[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationA[0], 1, &paStruct[0] );
		plotsetannotation(awg_pattern_SA[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationA[1], 1, &paStruct[1] );
		plotsetannotation(awg_pattern_SA[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationA[2], 1, &paStruct[2] );
		plotsetannotation(awg_pattern_SA[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationA[3], 1, &paStruct[3] );
		plotoverlay( awg_pattern_SA[vds_choice][vds_threshold], SHOW_OVERLAY );
		plotsetannotation(awg_pattern_SA[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationA[0], 1, &paStruct[0] );
		plotsetannotation(awg_pattern_SA[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationA[1], 1, &paStruct[1] );
		plotsetannotation(awg_pattern_SA[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationA[2], 1, &paStruct[2] );
		plotsetannotation(awg_pattern_SA[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationA[3], 1, &paStruct[3] );
		
		plotsetannotation(awg_pattern_SB[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationB[0], 1, &paStruct[0] );
		plotsetannotation(awg_pattern_SB[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationB[1], 1, &paStruct[1] );
		plotsetannotation(awg_pattern_SB[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationB[2], 1, &paStruct[2] );
		plotsetannotation(awg_pattern_SB[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationB[3], 1, &paStruct[3] );
		plotoverlay( awg_pattern_SB[vds_choice][vds_threshold], SHOW_OVERLAY );
		plotsetannotation(awg_pattern_SB[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationB[0], 1, &paStruct[0] );
		plotsetannotation(awg_pattern_SB[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationB[1], 1, &paStruct[1] );
		plotsetannotation(awg_pattern_SB[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationB[2], 1, &paStruct[2] );
		plotsetannotation(awg_pattern_SB[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationB[3], 1, &paStruct[3] );

		plotsetannotation(awg_pattern_SC[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationC[0], 1, &paStruct[0] );
		plotsetannotation(awg_pattern_SC[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationC[1], 1, &paStruct[1] );
		plotsetannotation(awg_pattern_SC[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationC[2], 1, &paStruct[2] );
		plotsetannotation(awg_pattern_SC[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationC[3], 1, &paStruct[3] );
		plotoverlay( awg_pattern_SC[vds_choice][vds_threshold], SHOW_OVERLAY );
		plotsetannotation(awg_pattern_SC[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationC[0], 1, &paStruct[0] );
		plotsetannotation(awg_pattern_SC[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationC[1], 1, &paStruct[1] );
		plotsetannotation(awg_pattern_SC[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationC[2], 1, &paStruct[2] );
		plotsetannotation(awg_pattern_SC[vds_choice][vds_threshold], PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationC[3], 1, &paStruct[3] );
	}

	groupsetaccumulator( accumA, NUM_SITES );
	average( awg_pattern_SA[vds_choice][vds_threshold], USE_ACCUM, USE_ACCUM );
	groupgetresults( results, NUM_SITES );
	if( vds_choice == VDS_H )
		msScaleDataAll( -1, results, NUM_SITES );
	msLogResultAll( dsIndex++, results );

/*	// For debug
	tmMap.dtmux.b.tmux_sel = 77;	// VDS HA OV on SDO
	serial.write(tmMap.dtmux);
	serial.run();

	tmMap.int_test0.b.tmux_mode = 0;	//add 5 us debounce filter onto VDS Monitor output
	serial.write( tmMap.int_test0 );
	serial.run();

	tmMap.int_test0.b.tmux_mode = 1;	//add 5 us debounce filter onto VDS Monitor output
	serial.write( tmMap.int_test0 );
	serial.run();
*/
	if(fastBin()) return;
	if( vds_threshold != VDS_MAXTHRESH )
	{
		msOffsetDataAll( -1*target_value[vds_threshold], results, NUM_SITES );
		msScaleDataAll( 1E3, results, NUM_SITES );
		msLogResultAll( dsIndex++, results );

		FOR_EACH_SITE( site )
		{
			sim_results[0][site] = results[site].value;
		}

		if(fastBin()) return;
	}

	groupsetaccumulator( accumB, NUM_SITES );
	average( awg_pattern_SB[vds_choice][vds_threshold], USE_ACCUM, USE_ACCUM );
	groupgetresults( results, NUM_SITES );
	if( vds_choice == VDS_H )
		msScaleDataAll( -1, results, NUM_SITES );
	msLogResultAll( dsIndex++, results );
	if(fastBin()) return;
	if( vds_threshold != VDS_MAXTHRESH )
	{
		msOffsetDataAll( -1*target_value[vds_threshold], results, NUM_SITES );
		msScaleDataAll( 1E3, results, NUM_SITES );
		msLogResultAll( dsIndex++, results );

		FOR_EACH_SITE( site )
		{
			sim_results[1][site] = results[site].value;
		}

		if(fastBin()) return;
	}

	groupsetaccumulator( accumC, NUM_SITES );
	average( awg_pattern_SC[vds_choice][vds_threshold], USE_ACCUM, USE_ACCUM );
	groupgetresults( results, NUM_SITES );
	if( vds_choice == VDS_H )
		msScaleDataAll( -1, results, NUM_SITES );
	msLogResultAll( dsIndex++, results );
	if(fastBin()) return;
	if( vds_threshold != VDS_MAXTHRESH )
	{
		msOffsetDataAll( -1*target_value[vds_threshold], results, NUM_SITES );
		msScaleDataAll( 1E3, results, NUM_SITES );
		msLogResultAll( dsIndex++, results );

		FOR_EACH_SITE( site )
		{
			sim_results[2][site] = results[site].value;
		}

		if(fastBin()) return;
	}

	FOR_EACH_SITE( site )
	{
		mcuconnect( MCU_CHLOFF, "SP100_%d, SP100_%d, SP100_%d", SA_spu_array[site], SB_spu_array[site], SC_spu_array[site] );
	}

	mcumode( MCU_CH2, MCU_CLK, 2, MCU_CLKPSQ0, MCU_TRIGNORMAL, 0.0 );
	// ch3 PSQ1 clock for digitizing.
	mcumode( MCU_CH3, MCU_CLK, 2, MCU_CLKPSQ1, MCU_TRIGNORMAL, 0.0 );
	// ch4 PSQ2 clock for digitizing.
	mcumode( MCU_CH4, MCU_CLK, 2, MCU_CLKPSQ2, MCU_TRIGNORMAL, 0.0 );
	// ch5 HCM Pattern clock 0.5kHz
	mcumode( MCU_CH5, MCU_CLK, 50000, MCU_CLKB, MCU_TRIGNORMAL, 0.0 );

	sp100set( SA_spu, SP_FV, 0.0, SP_10V, SP_2MA );
	sp100set( SB_spu, SP_FV, 0.0, SP_10V, SP_2MA );
	sp100set( SC_spu, SP_FV, 0.0, SP_10V, SP_2MA );

}
void	measure_OffState_OpenLoad( int &dsIndex)
{
	SPU_TYPE	VBB_spu, SA_spu, SB_spu, SC_spu;
	SA_spu = SPU_B_GP;
	SB_spu = SPU_C_GP;
	SC_spu = SPU_D_GP;
	

	char *awg_pattern_SA = OL_OFFSTATE_SA_AWG;
			
	char *awg_pattern_SC = OL_OFFSTATE_SC_AWG;	
	
	double start_value = OL_OFFSTATE_SA_AWG_Data[0];

	char *digital_pattern = "OL_OffState";

	int	clock_channel[NUM_SITES] = { MCU_CH2, MCU_CH3, MCU_CH4, MCU_CH5 },
		psq_select[NUM_SITES] = { MCU_CLKPSQ0, MCU_CLKPSQ1, MCU_CLKPSQ2, MCU_CLKPSQ3 },
		SA_spu_array[NUM_SITES] = { 1, 9, 27, 37 },
		SB_spu_array[NUM_SITES] = { 2, 10, 30, 38 },
		SC_spu_array[NUM_SITES] = { 3, 11, 31, 39 },
		num_fails, site;

	DPIN_FAILSTR	FailData[2];
	ACCUMULATOR_STR	accumA[NUM_SITES], accumC[NUM_SITES];
	RESULTS_STR	results[NUM_SITES], offset_SB[NUM_SITES];

	sp100set( SA_spu, SP_FVAWG, start_value, SP_10V, SP_2MA );
	sp100set( SB_spu, SP_FI, 0.820, SP_10V, SP_20MA );
	sp100set( SC_spu, SP_FVAWG, start_value, SP_10V, SP_2MA );

	sp100awgselect(SA_spu, awg_pattern_SA );
	sp100awgselect(SC_spu, awg_pattern_SC );
	
	FOR_EACH_SITE( site )
	{
		mcumode	(clock_channel[site], MCU_CLK, 2, psq_select[site], MCU_TRIGNORMAL, 0.0 );
		mcuconnect( clock_channel[site], "SP100_%d, SP100_%d", SA_spu_array[site], SC_spu_array[site] );
	}
	
	lwait( 1 MS );
	mcurun( MCU_NOANALOG, digital_pattern );
	namearray( awg_pattern_SA, NAMEARRAY_SP100_AWG, SA_spu, 1 );
	namearray( awg_pattern_SC, NAMEARRAY_SP100_AWG, SC_spu, 1 );

	sp100mv( SB_spu, SP_MV_1X, SP_MI_1X, 21, 13.0 );
	groupgetresults( offset_SB, NUM_SITES );

	FOR_EACH_SITE( site )
	{
		num_fails = dpingetfaildata( "SDO", FailData, 2, site );

		if( num_fails == 2 )
		{
			accumA[site].start = accumA[site].stop = 250 - FailData[0].loop_count;
			accumC[site].start = accumC[site].stop = 500 + 250 - FailData[1].loop_count;
		}
		else
		{
			accumA[site].start = accumA[site].stop = 1;
			accumC[site].start = accumC[site].stop = 1;
		}

	}

	if( drv.Which_Plot(	PLOT_STB_STG_THRESHOLDS) )
	{
		double	locationA[NUM_SITES][1], 
				locationC[NUM_SITES][1];

		PLOT_ANNOT_STR	paStruct[NUM_SITES];
 
		paStruct[0].color = 0; //Red
		paStruct[1].color = 3; //Yellow
		paStruct[2].color = 5; //White
		paStruct[3].color = 6; //Grey

		paStruct[0].lineType = paStruct[1].lineType = paStruct[2].lineType = paStruct[3].lineType = 1;

		sprintf_s( paStruct[0].lineText, 32, "|t Site 1");
		sprintf_s( paStruct[1].lineText, 32, "|H Site 2");
		sprintf_s( paStruct[2].lineText, 32, "|b Site 3");
		sprintf_s( paStruct[3].lineText, 32, "|h Site 4");
		
		 for( site =MS_SITE1; site<NUM_SITES;site++)
		 {
            if(msSiteStat(site))
			{
				locationA[site][0] = accumA[site].start;
				locationC[site][0] = accumC[site].start;
			}
			else
			{
				locationA[site][0] = 1;
				locationC[site][0] = 551;
			}
		 }

		plotsetunits( awg_pattern_SA,PLOT_SAMPLES, NULL );	//to get the annotation lines below, this has to be samples
		plotsetunits( awg_pattern_SC,PLOT_SAMPLES, NULL );	//to get the annotation lines below, this has to be samples
		plotsetannotation(awg_pattern_SA, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationA[0], 1, NULL );
		plotsetannotation(awg_pattern_SC, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationC[0], 1, NULL );
		
		plotsetannotation(awg_pattern_SA, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationA[0], 1, &paStruct[0] );
		plotsetannotation(awg_pattern_SA, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationA[1], 1, &paStruct[1] );
		plotsetannotation(awg_pattern_SA, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationA[2], 1, &paStruct[2] );
		plotsetannotation(awg_pattern_SA, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationA[3], 1, &paStruct[3] );
		plotoverlay( awg_pattern_SA, SHOW_OVERLAY );
		plotsetannotation(awg_pattern_SA, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationA[0], 1, &paStruct[0] );
		plotsetannotation(awg_pattern_SA, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationA[1], 1, &paStruct[1] );
		plotsetannotation(awg_pattern_SA, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationA[2], 1, &paStruct[2] );
		plotsetannotation(awg_pattern_SA, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationA[3], 1, &paStruct[3] );
		
		plotsetannotation(awg_pattern_SC, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationC[0], 1, &paStruct[0] );
		plotsetannotation(awg_pattern_SC, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationC[1], 1, &paStruct[1] );
		plotsetannotation(awg_pattern_SC, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationC[2], 1, &paStruct[2] );
		plotsetannotation(awg_pattern_SC, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationC[3], 1, &paStruct[3] );
		plotoverlay( awg_pattern_SC, SHOW_OVERLAY );
		plotsetannotation(awg_pattern_SC, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationC[0], 1, &paStruct[0] );
		plotsetannotation(awg_pattern_SC, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationC[1], 1, &paStruct[1] );
		plotsetannotation(awg_pattern_SC, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationC[2], 1, &paStruct[2] );
		plotsetannotation(awg_pattern_SC, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationC[3], 1, &paStruct[3] );
	}

	groupsetaccumulator( accumA, NUM_SITES );
	average( awg_pattern_SA, USE_ACCUM, USE_ACCUM );
	groupgetresults( results, NUM_SITES );
	FOR_EACH_SITE( site )
	{
		results[site].value -= offset_SB[site].value;
	}
	msLogResultAll( dsIndex++, results );
	if(fastBin()) return;

	groupsetaccumulator( accumC, NUM_SITES );
	average( awg_pattern_SC, USE_ACCUM, USE_ACCUM );
	groupgetresults( results, NUM_SITES );
	FOR_EACH_SITE( site )
	{
		results[site].value -= offset_SB[site].value;
	}
	msLogResultAll( dsIndex++, results );
	if(fastBin()) return;

	FOR_EACH_SITE( site )
	{
		mcuconnect( MCU_CHLOFF, "SP100_%d, SP100_%d", SA_spu_array[site], SC_spu_array[site] );
	}

	mcumode( MCU_CH2, MCU_CLK, 2, MCU_CLKPSQ0, MCU_TRIGNORMAL, 0.0 );
	// ch3 PSQ1 clock for digitizing.
	mcumode( MCU_CH3, MCU_CLK, 2, MCU_CLKPSQ1, MCU_TRIGNORMAL, 0.0 );
	// ch4 PSQ2 clock for digitizing.
	mcumode( MCU_CH4, MCU_CLK, 2, MCU_CLKPSQ2, MCU_TRIGNORMAL, 0.0 );
	// ch5 HCM Pattern clock 0.5kHz
	mcumode( MCU_CH5, MCU_CLK, 50000, MCU_CLKB, MCU_TRIGNORMAL, 0.0 );

	sp100set( SA_spu, SP_FV, 0.0, SP_10V, SP_2MA );
	sp100set( SB_spu, SP_FV, 0.0, SP_10V, SP_2MA );
	sp100set( SC_spu, SP_FV, 0.0, SP_10V, SP_2MA );

}
void	measure_phase_comp( int &dsIndex)
{
#define NUM_PHASES 3

	enum gateLogicPins { salPin, sblPin, sclPin };
	enum vioLevels { vio3p3V, vio5p0V };

	SPU_TYPE	VBB_spu, SA_spu, SB_spu, SC_spu;
	SA_spu = SPU_B_GP;
	SB_spu = SPU_C_GP;
	SC_spu = SPU_D_GP;

	const double	sxVoltageHigh	= 7.0,	// 1 V above 50% of Vbb.
					sxVoltageLow	= 5.0;	// 1 V below 50% of Vbb

	char *awg_pattern_SA  = PHASE_COMPA_AWG;
	char *awg_pattern_SB  = PHASE_COMPB_AWG;
	char *awg_pattern_SC  = PHASE_COMPC_AWG;
	double start_value    = PHASE_COMPC_AWG_Data[0];
	char *digital_pattern = "Phase_Monitor";

	int	clock_channel[NUM_SITES] = { MCU_CH2, MCU_CH3, MCU_CH4, MCU_CH5 },
		psq_select[NUM_SITES] = { MCU_CLKPSQ0, MCU_CLKPSQ1, MCU_CLKPSQ2, MCU_CLKPSQ3 },
		SA_spu_array[NUM_SITES] = { 1, 9, 27, 37 },
		SB_spu_array[NUM_SITES] = { 2, 10, 30, 38 },
		SC_spu_array[NUM_SITES] = { 3, 11, 31, 39 },
		num_fails, site,
		phase, vioLevel;

	DPIN_FAILSTR	FailData[3];
	ACCUMULATOR_STR	accumA[NUM_SITES], accumB[NUM_SITES], accumC[NUM_SITES];
	RESULTS_STR	results[NUM_SITES], sxlOutputLowVoltage[NUM_PHASES*NUM_SITES], sxlOutputHighVoltageVio3p3[NUM_PHASES*NUM_SITES], sxlOutputHighVoltageVio5p0[NUM_PHASES*NUM_SITES],
				sxlIscVio3p3[NUM_PHASES*NUM_SITES], sxlIscVio5p0[NUM_PHASES*NUM_SITES];

	sp100set( SA_spu, SP_FVAWG, start_value, SP_10V, SP_2MA );
	sp100set( SB_spu, SP_FVAWG, start_value, SP_10V, SP_2MA );
	sp100set( SC_spu, SP_FVAWG, start_value, SP_10V, SP_2MA );

	sp100awgselect(SA_spu, awg_pattern_SA );
	sp100awgselect(SB_spu, awg_pattern_SB );
	sp100awgselect(SC_spu, awg_pattern_SC );
	
	FOR_EACH_SITE( site )
	{
		mcumode	(clock_channel[site], MCU_CLK, 2, psq_select[site], MCU_TRIGNORMAL, 0.0 );
		mcuconnect( clock_channel[site], "SP100_%d, SP100_%d, SP100_%d", SA_spu_array[site], SB_spu_array[site], SC_spu_array[site] );
	}
	
	lwait( 1 MS );
	mcurun( MCU_NOANALOG, digital_pattern );
	namearray( awg_pattern_SA, NAMEARRAY_SP100_AWG, SA_spu, 1 );
	namearray( awg_pattern_SB, NAMEARRAY_SP100_AWG, SB_spu, 1 );
	namearray( awg_pattern_SC, NAMEARRAY_SP100_AWG, SC_spu, 1 );

	FOR_EACH_SITE( site )
	{
		num_fails = dpingetfaildata( "SDO", FailData, 3, site );

		if( num_fails == 3 )
		{
			accumA[site].start = accumA[site].stop = 300 - FailData[0].loop_count;
			accumB[site].start = accumB[site].stop = 300 + 300 - FailData[1].loop_count;
			accumC[site].start = accumC[site].stop = 300 + 300 + 300 - FailData[2].loop_count;
		}
		else
		{
			accumA[site].start = accumA[site].stop = 1;
			accumB[site].start = accumB[site].stop = 1;
			accumC[site].start = accumC[site].stop = 1;
		}

	}

	if( drv.Which_Plot(	PLOT_STB_STG_THRESHOLDS) )
	{
		double	locationA[NUM_SITES][1], 
				locationB[NUM_SITES][1], 
				locationC[NUM_SITES][1];

		PLOT_ANNOT_STR	paStruct[NUM_SITES];
 
		paStruct[0].color = 0; //Red
		paStruct[1].color = 3; //Yellow
		paStruct[2].color = 5; //White
		paStruct[3].color = 6; //Grey

		paStruct[0].lineType = paStruct[1].lineType = paStruct[2].lineType = paStruct[3].lineType = 1;

		sprintf_s( paStruct[0].lineText, 32, "|t Site 1");
		sprintf_s( paStruct[1].lineText, 32, "|H Site 2");
		sprintf_s( paStruct[2].lineText, 32, "|b Site 3");
		sprintf_s( paStruct[3].lineText, 32, "|h Site 4");
		
		 for( site =MS_SITE1; site<NUM_SITES;site++)
		 {
            if(msSiteStat(site))
			{
				locationA[site][0] = accumA[site].start;
				locationB[site][0] = accumB[site].start;
				locationC[site][0] = accumC[site].start;
			}
			else
			{
				locationA[site][0] = 1;
				locationB[site][0] = 300;
				locationC[site][0] = 600;
			}
		 }

		plotsetunits( awg_pattern_SA,PLOT_SAMPLES, NULL );	//to get the annotation lines below, this has to be samples
		plotsetunits( awg_pattern_SB,PLOT_SAMPLES, NULL );	//to get the annotation lines below, this has to be samples
		plotsetunits( awg_pattern_SC,PLOT_SAMPLES, NULL );	//to get the annotation lines below, this has to be samples
		plotsetannotation(awg_pattern_SA, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationA[0], 1, NULL );
		plotsetannotation(awg_pattern_SB, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationB[0], 1, NULL );
		plotsetannotation(awg_pattern_SC, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationC[0], 1, NULL );
		
		plotsetannotation(awg_pattern_SA, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationA[0], 1, &paStruct[0] );
		plotsetannotation(awg_pattern_SA, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationA[1], 1, &paStruct[1] );
		plotsetannotation(awg_pattern_SA, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationA[2], 1, &paStruct[2] );
		plotsetannotation(awg_pattern_SA, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationA[3], 1, &paStruct[3] );
		plotoverlay( awg_pattern_SA, SHOW_OVERLAY );
		plotsetannotation(awg_pattern_SA, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationA[0], 1, &paStruct[0] );
		plotsetannotation(awg_pattern_SA, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationA[1], 1, &paStruct[1] );
		plotsetannotation(awg_pattern_SA, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationA[2], 1, &paStruct[2] );
		plotsetannotation(awg_pattern_SA, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationA[3], 1, &paStruct[3] );
		
		plotsetannotation(awg_pattern_SB, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationB[0], 1, &paStruct[0] );
		plotsetannotation(awg_pattern_SB, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationB[1], 1, &paStruct[1] );
		plotsetannotation(awg_pattern_SB, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationB[2], 1, &paStruct[2] );
		plotsetannotation(awg_pattern_SB, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationB[3], 1, &paStruct[3] );
		plotoverlay( awg_pattern_SB, SHOW_OVERLAY );
		plotsetannotation(awg_pattern_SB, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationB[0], 1, &paStruct[0] );
		plotsetannotation(awg_pattern_SB, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationB[1], 1, &paStruct[1] );
		plotsetannotation(awg_pattern_SB, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationB[2], 1, &paStruct[2] );
		plotsetannotation(awg_pattern_SB, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationB[3], 1, &paStruct[3] );

		plotsetannotation(awg_pattern_SC, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationC[0], 1, &paStruct[0] );
		plotsetannotation(awg_pattern_SC, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationC[1], 1, &paStruct[1] );
		plotsetannotation(awg_pattern_SC, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationC[2], 1, &paStruct[2] );
		plotsetannotation(awg_pattern_SC, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_ON, locationC[3], 1, &paStruct[3] );
		plotoverlay( awg_pattern_SC, SHOW_OVERLAY );
		plotsetannotation(awg_pattern_SC, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationC[0], 1, &paStruct[0] );
		plotsetannotation(awg_pattern_SC, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationC[1], 1, &paStruct[1] );
		plotsetannotation(awg_pattern_SC, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationC[2], 1, &paStruct[2] );
		plotsetannotation(awg_pattern_SC, PLOT_VERTICAL_LINES, PLOT_ANNOTATE_CLEAR, locationC[3], 1, &paStruct[3] );
	}

	groupsetaccumulator( accumA, NUM_SITES );
	average( awg_pattern_SA, USE_ACCUM, USE_ACCUM );
	groupgetresults( results, NUM_SITES );
	msScaleDataAll( 100.0/12.0, results, NUM_SITES );	//percent of VBB
	msLogResultAll( dsIndex++, results );
	if(fastBin()) return;

	groupsetaccumulator( accumB, NUM_SITES );
	average( awg_pattern_SB, USE_ACCUM, USE_ACCUM );
	groupgetresults( results, NUM_SITES );
	msScaleDataAll( 100.0/12.0, results, NUM_SITES );	//percent of VBB
	msLogResultAll( dsIndex++, results );
	if(fastBin()) return;

	groupsetaccumulator( accumC, NUM_SITES );
	average( awg_pattern_SC, USE_ACCUM, USE_ACCUM );
	groupgetresults( results, NUM_SITES );
	msScaleDataAll( 100.0/12.0, results, NUM_SITES );	//percent of VBB
	msLogResultAll( dsIndex++, results );
	if(fastBin()) return;

	FOR_EACH_SITE( site )
	{
		mcuconnect( MCU_CHLOFF, "SP100_%d, SP100_%d, SP100_%d", SA_spu_array[site], SB_spu_array[site], SC_spu_array[site] );
	}

	mcumode( MCU_CH2, MCU_CLK, 2, MCU_CLKPSQ0, MCU_TRIGNORMAL, 0.0 );
	// ch3 PSQ1 clock for digitizing.
	mcumode( MCU_CH3, MCU_CLK, 2, MCU_CLKPSQ1, MCU_TRIGNORMAL, 0.0 );
	// ch4 PSQ2 clock for digitizing.
	mcumode( MCU_CH4, MCU_CLK, 2, MCU_CLKPSQ2, MCU_TRIGNORMAL, 0.0 );
	// ch5 HCM Pattern clock 0.5kHz
	mcumode( MCU_CH5, MCU_CLK, 50000, MCU_CLKB, MCU_TRIGNORMAL, 0.0 );

	if ( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		/////////////////////////////////////////////
		// measure SxL output voltage with 1 mA load
		if( location == PROBETEST )
			cbitclose( C41_APUTOCSXO_OR_CP2_CP6_SC_GP, C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP, C40_APUTOCSXM_OR_CP3_SB_CP5_GP );
		// first, output low.

		sp100set( SA_spu, SP_FV, sxVoltageLow, SP_10V, SP_2MA );
		sp100set( SB_spu, SP_FV, sxVoltageLow, SP_10V, SP_2MA );
		sp100set( SC_spu, SP_FV, sxVoltageLow, SP_10V, SP_2MA );

		apu12set(  SXL_PINS_GP, APU12_FI, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		//apu12adcmode(  SXL_PINS_GP, APU12_MV, 1 );

		lwait ( 1 MSEC );

		apu12mv( SXL_PINS_GP, 21, 13.0 );
		groupgetresults( sxlOutputLowVoltage, NUM_PHASES*NUM_SITES );

		// Now, output high at both levels of Vio

		sp100set( SA_spu, SP_FV, sxVoltageHigh, SP_10V, SP_2MA );
		sp100set( SB_spu, SP_FV, sxVoltageHigh, SP_10V, SP_2MA );
		sp100set( SC_spu, SP_FV, sxVoltageHigh, SP_10V, SP_2MA );

		apu12set(  SXL_PINS_GP, APU12_FI, -1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

		for ( vioLevel = vio3p3V; vioLevel <= vio5p0V; vioLevel++ )
		{
			custMap.config6.b7.VLR = vioLevel == vio3p3V ? 0 : 1;
			serial.write (custMap.config6);
			serial.run();

			lwait ( 1 MSEC );

			apu12mv( SXL_PINS_GP, 21, 13.0 );
			groupgetresults( vioLevel == vio3p3V ? sxlOutputHighVoltageVio3p3 : sxlOutputHighVoltageVio5p0, NUM_PHASES*NUM_SITES );

			// Now short SDO to ground and see how much current it can pull
			apu12set( SXL_PINS_GP, APU12_FV, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
			lwait (3 MS);

			apu12mi(SXL_PINS_GP, APU12_MI_1X, 32 , 10.0 );
			groupgetresults( vioLevel == vio3p3V ? sxlIscVio3p3 : sxlIscVio5p0, NUM_PHASES*NUM_SITES );

			apu12set(  SXL_PINS_GP, APU12_FI, -1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		}

		//////////////////////
		// clean up

		custMap.config6.b7.VLR = 0;
		serial.write (custMap.config6);
		serial.run();

		apu12set( SXL_PINS_GP, APU12_FI, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		//apu12adcmode( SXL_PINS_GP, APU12_ADC_OFF, 1 );	
		apu12set(  SXL_PINS_GP, APU12_OFF, 0.0, APU12_10V, APU12_200MA, APU12_PIN_TO_VI );
		
		if( location == PROBETEST )
		cbitopen( C41_APUTOCSXO_OR_CP2_CP6_SC_GP, C36_APUTO_CSXP_OR_CP4_CP1_TSTPNT_GP, C40_APUTOCSXM_OR_CP3_SB_CP5_GP );
	}

	sp100set( SA_spu, SP_FV, 0.0, SP_10V, SP_2MA );
	sp100set( SB_spu, SP_FV, 0.0, SP_10V, SP_2MA );
	sp100set( SC_spu, SP_FV, 0.0, SP_10V, SP_2MA );

	if ( product == A491071_5 || product == A491071_3 || product == A491071 )
	{
		SetSubTestNumber( SubTestNmbr[dsIndex] );

		for( phase = salPin; phase <= sclPin; phase++ )
		{
			FOR_EACH_SITE ( site )
				msLogResult( site, dsIndex, sxlOutputLowVoltage[site*NUM_PHASES + phase].value );
			dsIndex++;
			SetSubTestNumber( SubTestNmbr[dsIndex] );
		}

		for( phase = salPin; phase <= sclPin; phase++ )
		{
			FOR_EACH_SITE ( site )
				msLogResult( site, dsIndex, sxlOutputHighVoltageVio3p3[site*NUM_PHASES + phase].value );
			dsIndex++;
			SetSubTestNumber( SubTestNmbr[dsIndex] );
		}

		for( phase = salPin; phase <= sclPin; phase++ )
		{
			FOR_EACH_SITE ( site )
				msLogResult( site, dsIndex, sxlOutputHighVoltageVio5p0[site*NUM_PHASES + phase].value );
			dsIndex++;
			SetSubTestNumber( SubTestNmbr[dsIndex] );
		}

		for( phase = salPin; phase <= sclPin; phase++ )
		{
			FOR_EACH_SITE ( site )
				msLogResult( site, dsIndex, sxlIscVio3p3[site*NUM_PHASES + phase].value );
			dsIndex++;
			SetSubTestNumber( SubTestNmbr[dsIndex] );
		}

		for( phase = salPin; phase <= sclPin; phase++ )
		{
			FOR_EACH_SITE ( site )
				msLogResult( site, dsIndex, sxlIscVio5p0[site*NUM_PHASES + phase].value );
			dsIndex++;
			SetSubTestNumber( SubTestNmbr[dsIndex] );
		}
	}
	else
	{
		dsIndex += 15;
		SetSubTestNumber( SubTestNmbr[dsIndex] );
	}
}


// Test Function: VGS_Qual_Time
ETS_PRGFLOW_FUNC VGS_Qual_Time( int DSIndex, LPCTSTR TestLabel )
{
    //////////////////////////////////////
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );
     
    if( location == PROBETEST )
		return( msSiteStat( MS_ALL ) ); // Return w/status		
	
	// Taken from 49106 design intent
	//  The output from each VGS undervoltage comparator is filtered by a VGS fault qualifier circuit. This circuit 
	// uses a timer to verify that the output from the comparator is indicating a valid VGS fault. The duration of 
	// the VGS fault qualifying timer, tVDQ, is determined by the contents of the TVD[5:0] variable. tVDQ is approximately 
	// defined as:
	//
	// tvdq = n x100 nS
	//
	// where n is a positive integer defined by TVD[5:0]
	//
	// The qualifier can operate in one of two ways, debounce mode or blanking mode, selected by the VDQ bit.
	//
	// In debounce mode (the default setting) a timer is started each time the comparator output indicates a VGS fault detection 
	// when the corresponding MOSFET is active. This timer is reset when the comparator changes back to indicate VGS is within 1V 
	// of the voltage on the Cx terminal (high-side gate drives) or VREG (low-side gate drives). If the debounce timer reaches the 
	// end of the timeout period, set by tVDQ, then the VGS fault is considered valid and the AMT49106 follows the fault action 
	// described above.
	//
	// In blanking mode (optional), a timer is started when any gate drive is turned on or turned off. The outputs from the VGS 
	// undervoltage comparators for all MOSFETs are ignored (blanked) for the duration of the timer’s active period, set by tVDQ. 
	// If any gate drive changes state while a blanking period is in progress, the timer is re-triggered, resulting in an extended 
	// overall blanking time. If any comparator output indicates a VGS fault and the blanking timer is not active, then the VGS fault 
	// is considered valid and the AMT49106 follows the fault action described above.
	//
	// The VDQ and TVD[5:0] qualifier parameters apply to both the VGS undervoltage and VDS overvoltage monitors.

	////////////////////////////////////////////////
	// Test procedures based on 4918 method
	//
	//1.	Set LSSx = Sx = GND.
	//2.	Set the dead time to non-zero value (this change may not be in the 4918 code, I need to update)
	//3.	Connect resource to Vbb, force 12V.
	//4.	Force RESET=EN=5V
	//5.	Program Vreg to 11V.
	//6.	Connect resource to Vreg, force 12V.
	//7.	Connect floating resource from Vreg to GLA.
	//8.	Mask all faults except VGS UVLO (on all drivers).
	//9.	Clear all faults.
	//10.	Set LA and HB high – both GHB and GLA should high.
	//11.	Set slew current on GLx to min value. Set slew current on GHx to max. 
	//12.	Set GLA 2V below Vreg to trip VGS UVLO. Note FGSU=1, so both GHB and GLA will drive low.
	//13.	Set GLA to 10V below Vreg (GLA is still driving low).
	//14.	Read DIAG 0 register. This will reset the fault. The GHB and GLA will attempt to turn on again, then turn off once VGS qual timer expires.
	//

	// As 491061, at the beginning of test, we have 
	// VBB = 12V, VOOR = 3V, VREG = 14.5V, VIO = 3V

	//
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 0  | VBB Capacitor               | Closed|  |  | 32 | QMS                      | Open                         |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 1  | Vreg\CP Capacitors          | Closed   |  | 33 | QMS                      | Open                         |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 2  | VCP\CP Capacitors           | Closed|  |  | 34 | QMS                      | Open                         |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 3  | EPAD to Ground or APU       | Open     |  | 35 | QMS                      | Open                         |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 4  | APU floating on MPU         | Open     |  | 36 | APU to P                 | Open                         |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 5  | MTX to MPU\HCM              | Open     |  | 37 | APU Div on P             | Open                         |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 6  | DPIN Bypass Gxy for TDR     | Closed   |  | 38 | M \ P Common             | Closed                       |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 7  | DPIN GH Mux                 | Open     |  | 39 | Snubber                  | Open                         |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 8  | DPIN GH Mux                 | Open     |  | 40 | APU to M                 | Open                         |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 9  | DPIN GL Mux                 | Open     |  | 41 | APU to O                 | Open                         |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 10 | DPIN GL Mux                 | Open     |  | 42 | Buff on O                | Open                         |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 11 | APU to STR, SCK, SDI        | Open     |  | 43 | CS Buffer to Div         | Open                         |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 12 | DPIN or APU to DIAG         | Open     |  | 44 | CS Buffer Mux            | Open                         |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 13 | APU to DIAG                 | Open     |  | 45 | CS Buffer Mux            | Open                         |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 14 | APU to SDO                  | Open     |  | 46 | D15 Mux                  | Open                         |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 15 | DPIN to SDO BUFF IN TDR     | Open     |  | 47 | D15 Mux                  | Open                         |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 16 | SDO to Buffer or D3         | Closed   |  | 48 | SDO QMS Disconnect       | Open                         |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 17 | SDO to Buffer or QMS        | Closed   |  | 49 | VBRG to VBB              | Closed                       |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 18 | Input DPIN Disconnect       | Closed   |  | 50 | 49107 Probe A            | Set by Product in Probe Only |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 19 | APU to EN, HA, LA, HB or xx | Closed   |  | 51 | 49107 Probe B            | Set by Product in Probe Only |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 20 | APU to LB, HC, LC or xx     | Closed   |  | 52 | 49107 Probe C            | Set by Product in Probe Only |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 21 | GH to HCM or DPIN           | Open     |  | 53 | Spare                    | Open                         |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 22 | GL to HCM or DPIN           | Open     |  | 54 | Spare                    | Open                         |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 23 | HCM to C or S               | Open     |  | 55 | Spare                    | Open                         |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 24 | APU to S                    | Open     |  | 56 | Cap to GH                | Open                         |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 25 | SPU to out                  | Open     |  | 57 | S to GND                 | Closed                       |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 26 | SPU to out                  | Open     |  | 58 | Cap to GL                | Open                         |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 27 | SPU to out                  | Open     |  | 59 | LSS to GND               | Closed                       |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 28 | SPU to out                  | Open     |  | 60 | CSM to GND               | Closed                       |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 29 | QMS                         | Open     |  | 61 |                          | Open                         |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 30 | QMS                         | Open     |  | 62 | DUT Free Clock (removed) | Open                         |
	//+----+-----------------------------+----------------------------------------------------------------------------+
	//| 31 | QMS                         | Open     |  | 63 | GPM Enable               | Closed                       |
	//+----+-----------------------------+----------------------------------------------------------------------------+


	//                   K RELAY STATUS                         |                     M RELAY STATUS                       |
	// 1     .                    |17     .                     |1      .    GPM1_QMS0_DISC_U|17     .    GPM17_QMS1_DISC_|
	// 2     .                    |18     .                     |2      X    GPM2_APU10_DISC_|18     X    GPM18_APU34_DISC|
	// 3     .                    |19     .                     |3      .    GPM3_SPUA_DISC_U|19     .    GPM19_SPUA_DISC_|
	// 4     .                    |20     .                     |4      .    GPM4_QMS0_DISC_U|20     .    GPM20_QMS1_DISC_|
	// 5     .                    |21     .    GPK21_QMS0L_GND_ |5      X    GPM5_APU11_DISC_|21     X    GPM21_APU35_DISC|
	// 6     .                    |22     .    GPK22_SPUAL_GND_ |6      .    GPM6_SPUB_DISC_U|22     .    GPM22_SPUB_DISC_|
	// 7     .                    |23     .    GPK23_SPUBL_GND_ |7      .    GPM7_HCM12_HCM13|23     .                    |
	// 8     .                    |24     .    GPK24_QMS2L_GND_ |8      .    GPM8_HCM14_HCM15|24     .                    |
	// 9     .                    |25     .    GPK25_SPUCL_GND_ |9      .    GPM9_QMS2_DISC_U|25     .    GPM25_QMS3_DISC_|
	//10     .                    |26     .    GPK26_SPUDL_GND_ |10     X    GPM10_APU22_DISC|26     X    GPM26_APU46_DISC|
	//11     .                    |27     .    GPK27_QMS1L_GND_ |11     .    GPM11_SPUC_DISC_|27     .    GPM27_SPUC_DISC_|
	//12     .                    |28     .    GPK28_SPUAL_GND_ |12     .    GPM12_QMS2_DISC_|28     .    GPM28_QMS3_DISC_|
	//13     .                    |29     .    GPK29_SPUBL_GND_ |13     X    GPM13_APU23_DISC|29     X    GPM29_APU47_DISC|
	//14     .                    |30     .    GPK30_QMS3L_GND_ |14     .    GPM14_SPUD_DISC_|30     .    GPM30_SPUD_DISC_|
	//15     .                    |31     .    GPK31_SPUCL_GND_ |15     .    GPM15_HCM0_HCM1_|31     .    GPM31_MPU88AL_PG|
	//16     .                    |32     .    GPK32_SPUDL_GND_ |16     .    GPM16_HCM2_HCM3_|32     .    GPM32_MPU89BL_PG|

    /////////////////////////

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

	cbitclose(	C12_DIAGTOAPU_OR_DPIN_GP,
				//C21_GHXTOAPU_HCM_OR_DPIN_GP,
				//C22_GLXTOAPU_HCM_OR_DPIN_GP,
				C6_DPINTOGXYDIV_OR_DIRECT_GP,
				C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP);
				//C9_DPINMUXTOGLB_OR_GLA_GLC_GP  );

	cbitopen(	C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_GP, C10_DPINMUXTOGLA_OR_GLB_GLC_GP, C22_GLXTOAPU_HCM_OR_DPIN_GP);//, C58_CAPDISC_OR_GLX_GP );

	hcmuxoff(	MPUX_3_HCM_GP, HCMxD_Relay, HCMUX_RESET_OFF);

	qtmumode( DIG_QTMU_DIGQTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );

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

	if( temperature == HOT )
		setSPIHalfSpeed();

	if ( product == A491071_5 )
	{
		custMap.config6.b7.VLR = 0;
		serial.write( custMap.config6 );
		serial.run();
	}

	//Clear all faults.


	Disable_QnA_WD();

	custMap.Mask0.frame.fields.content = 0xFFF;	//mask all faults
	custMap.Mask1.frame.fields.content = 0xFFF; //mask all faults
	custMap.Mask2.frame.fields.content = 0xFFF; //mask all faults
	custMap.SOFault0.frame.fields.content = 0;	//do not stop on fault
	custMap.SOFault1.frame.fields.content = 0;	//do not stop on fault
	
	custMap.SOFault1.bcom.FGSU = 1; // FGSU set, so VGS UV can turn off output 	

	//Allow VGS UVLO (on all drivers).
	custMap.Mask0.bcom.ALU = 0;
	custMap.Mask0.bcom.BLU = 0;
	custMap.Mask0.bcom.CLU = 0;
	custMap.Mask0.bcom.AHU = 0;
	custMap.Mask0.bcom.BHU = 0;
	custMap.Mask0.bcom.CHU = 0;

	serial.write( custMap.Mask0 );
	serial.write( custMap.Mask1 );
	serial.write( custMap.Mask2 );
	serial.write( custMap.SOFault0 );
	serial.write( custMap.SOFault1 );

	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.read (custMap.config2);

	serial.run( );

	int iDefaultTVD = custMap.config2.bcom.TVD;


	custMap.config7.bcom.THF = 0xF;
	custMap.config7.bcom.THR = 0xF;
	custMap.config10.bcom.TLF = 0xF;
	custMap.config10.bcom.TLR = 0xF;

	custMap.config8.bcom.IHR1	= 1;	// Set high-side off-to-on transition slew current to -16 mA
	custMap.config8.bcom.IHF1	= 1;	// Set high-side on-to-off transition slew current to 16 mA
	custMap.config9.bcom.IHR2	= 1;	// Set high-side off-to-on Miller region slew current to -16 mA
	custMap.config9.bcom.IHF2	= 1;	// Set high-side on-to-off Miller region slew current to 16 mA
	custMap.config11.bcom.ILR1	= 1;	// Set low-side off-to-on transition slew current to -16 mA
	custMap.config11.bcom.ILF1	= 1;	// Set low-side on-to-off transition slew current to 16 mA
	custMap.config12.bcom.ILR2	= 1;	// Set low-side off-to-on Miller region slew current to -16 mA
	custMap.config12.bcom.ILF2	= 1;	// Set low-side on-to-off Miller region slew current to 16 mA

	serial.write (custMap.config7);
	serial.write (custMap.config8);
	serial.write (custMap.config9);
	serial.write (custMap.config10);
	serial.write (custMap.config11);
	serial.write (custMap.config12);

	serial.run( );
	lwait( 1 MS );

	////////////////////////////////////////////////////////////////////////////////
	// This is the VGS UV qualify timer test

	//===============================================================================================================
	// PE's note
	//  Setup MPU to force UV condition. This is the tricky part. Let’s say in order to to set UV condition on GLA, 
	//I cannot just force a voltage on UV. GLA is tied to ground and slew current control is not in force. I will end 
	//up pouring > 150 mA of current. So I had to:
	//a.	Set the qualify timer to max
	//b.	Turn on GLA via LA pin, then force UV by MPU, this will create an UV fault, and the slew current control is 
	//now in force. GLA holds at that voltage.
	//c.	Turn off GLA via LA pin, GLA still holds at UV voltage, slew current control is still in force. 
	//d.	Read registers to clear out the fault created in the previous step, now the DUT is ready for turning on GLA 
	//again, with pre-existing, stable UV condition
	//e.    Now run a vector to turn on both 
	// End of PE's note
	//===============================================================================================================
	
	cbitclose(	C22_GLXTOAPU_HCM_OR_DPIN_GP, // GLx to DPIN
				//C6_DPINTOGXYDIV_OR_DIRECT_GP, // DPIN directly to GLx
				C10_DPINMUXTOGLA_OR_GLB_GLC_GP); // GLx DPIN to GLB

	cbitopen(	C9_DPINMUXTOGLB_OR_GLA_GLC_GP,	// Just to be sure...
				C6_DPINTOGXYDIV_OR_DIRECT_GP, 
				C21_GHXTOAPU_HCM_OR_DPIN_GP );
	


	// Geneic QTMU setup, for the GLx DPIN (D13)
	double	vreg		= 14.5;

	double gate_hi = 0.70*vreg/2.0;		
	double gate_lo = 0.30*vreg/2.0;

	dpinrcvset("GLx", DPIN_RCV_IO,	gate_hi, gate_lo, MS_ALL );

	qtmustart( DIG_QTMU_DIGQTMU_GP, "GLx", QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
	qtmustop( DIG_QTMU_DIGQTMU_GP, "GLx", QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );

	// MPUL off GND, then go to HCM14IN/2IN/6IN/10IN
	gprclosem(GPM31_MPU88AL_PGND_MPU88ALDIF_GP, GPM32_MPU89BL_PGND_MPU89BLDIF_GP, GPM7_HCM12_HCM13_MPU88H_OR_MPU88L_GP, GPM15_HCM0_HCM1_MPU89H_OR_MPU89L_GP);
	

	///////////////////////////////////
	// UV on GHA, measuring on GLB
	///////////////////////////////////

	// HCM 12/0/4/8 to GHA
	hcmuxon(MPUH_0_HCM_GP, HCM_CA_OR_SA_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );

	// HCM 13/1/5/9 to CA
	hcmuxon(MPUX_1_HCM_GP, HCM_GHA_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );
	lwait (3 MS);


	// Set blank time to max, so to mitigate the UV forcing
	custMap.config2.bcom.VDQ = 0;		// blank 
	custMap.config2.bcom.TVD = 0x3F;	// 6 bits of TVD
	serial.write (custMap.config2);
	serial.run();
	lwait (1 MS);

	// GHA is now on

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "100000", DIG_HI, DIG_LO, MS_ALL );
	
	// Creating the UV condition via MPU
	mpuset(MPU_MPU_GP, MPU_FV_LO_CHAN, MPU_10V_4A, -3.0, 0.150, -0.800 );
	lwait (1 MSEC);
	
	// Turn off the GHA for now, MPU should hold GHA at UV voltage, keeping the 
	// slew current control in force
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

	// Read the fault
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( );


	// Now set the blank time back to default
	custMap.config2.bcom.VDQ = 0;		// blank 
	custMap.config2.bcom.TVD = iDefaultTVD;	// 6 bits of TVD
	serial.write (custMap.config2);
	serial.run();
	lwait (1 MS);

	qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO");

	// Enable GHA/GLB via HA/LB pins
	// If it goes right, we'd see GLB turning on briefly, before turning off as 
	// GHA qualify timer kicks in
	mcurun(MCU_NOANALOG, "Vgs_QualTime_GHA" );

	qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 5000, -1, -1, 1 );

	RESULTS_STR	rsVgsUVQualTimerGHA	[NUM_SITES];
	groupgetresults( rsVgsUVQualTimerGHA, NUM_SITES );
	msScaleDataAll( 1E-3, rsVgsUVQualTimerGHA, NUM_SITES );	//to us
	msLogResultAll( DSIndex++, rsVgsUVQualTimerGHA );

	// so that residue voltage on MPU pins wouldn't kill the next test
	mpuset(MPU_MPU_GP, MPU_FV_LO_CHAN, MPU_10V_4A, 0.0, 0.150, -0.800 );
	lwait (1 MS);

	// Read the fault
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( );

	// clean up

	// disable qtmu between relay switching
	qtmuarm( DIG_QTMU_DIGQTMU_GP, "OFF");

	////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
	lwait (1 MS);

	//mpuset(MPU_MPU_GP, MPU_OFF, MPU_10V_4A, 0.0, 0.150, -0.500 );
	mpuset(MPU_MPU_GP, MPU_FI_LO_CHAN, MPU_10V_4A, 0.0, 0.150, -0.500 );

	// HCM 12/0/4/8 off GHA
	hcmuxoff(MPUH_0_HCM_GP, HCM_CA_OR_SA_RELAY, HCMUX_RESET_OFF);

	// HCM 13/1/5/9 off CA
	hcmuxoff(MPUX_1_HCM_GP, HCM_GHA_RELAY, HCMUX_RESET_OFF);
	lwait (3 MS);

	//////////////////////////////////////////////
	// End of GHA VGS UV qualify timer measurement

	///////////////////////////////////
	// UV on GHB, measuring on GLC
	///////////////////////////////////


	// Move DPIN from GLB to GLC
	cbitclose(	C9_DPINMUXTOGLB_OR_GLA_GLC_GP);
	lwait (3 MS);

	// GHB needs to be on before connecting HCMs

	// Read the fault
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( );
lwait( 500 MS );
	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "001000", DIG_HI, DIG_LO, MS_ALL );
	lwait (1 MS);

	// HCM 12/0/4/8 to GHB
	hcmuxon(MPUH_0_HCM_GP, HCM_CB_OR_SB_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );

	// HCM 13/1/5/9 to CB
	hcmuxon(MPUX_1_HCM_GP, HCM_GHB_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );
	lwait (3 MS);


	// Set blank time to max, so to mitigate the UV forcing
	custMap.config2.bcom.VDQ = 0;		// blank 
	custMap.config2.bcom.TVD = 0x3F;	// 6 bits of TVD
	serial.write (custMap.config2);
	serial.run();
	lwait (1 MS);

	
	// Creating the UV condition via MPU
	mpuset(MPU_MPU_GP, MPU_FV_LO_CHAN, MPU_10V_4A, -3.0, 0.150, -0.800 );
	lwait (1 MSEC);
	
	// Turn off the GHA for now, MPU should hold GHA at UV voltage, keeping the 
	// slew current control in force
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

	// Read the fault
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( );


	// Now set the blank time back to default
	custMap.config2.bcom.VDQ = 0;		// blank 
	custMap.config2.bcom.TVD = iDefaultTVD;	// 6 bits of TVD
	serial.write (custMap.config2);
	serial.run();
	lwait (1 MS);

	qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO");

	// Enable GHA/GLB via HA/LB pins
	// If it goes right, we'd see GLB turning on briefly, before turning off as 
	// GHA qualify timer kicks in
	mcurun(MCU_NOANALOG, "Vgs_QualTime_GHB" );

	qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 5000, -1, -1, 1 );

	RESULTS_STR	rsVgsUVQualTimerGHB	[NUM_SITES];
	groupgetresults( rsVgsUVQualTimerGHB, NUM_SITES );
	msScaleDataAll( 1E-3, rsVgsUVQualTimerGHB, NUM_SITES );	//to us
	msLogResultAll( DSIndex++, rsVgsUVQualTimerGHB );

	// so that residue voltage on MPU pins wouldn't kill the next test
	mpuset(MPU_MPU_GP, MPU_FV_LO_CHAN, MPU_10V_4A, 0.0, 0.150, -0.800 );
	lwait (1 MS);

	// Read the fault
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( );

	// clean up

	// disable qtmu between relay switching
	qtmuarm( DIG_QTMU_DIGQTMU_GP, "OFF");

	////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
	lwait (1 MS);

	//mpuset(MPU_MPU_GP, MPU_FI_LO_CHAN, MPU_10V_4A, 0.0, 0.150, -0.500 );

	// HCM 12/0/4/8 off GHB
	hcmuxoff(MPUH_0_HCM_GP, HCM_CB_OR_SB_RELAY, HCMUX_RESET_OFF);

	// HCM 13/1/5/9 off CB
	hcmuxoff(MPUX_1_HCM_GP, HCM_GHB_RELAY, HCMUX_RESET_OFF);
	lwait (3 MS);

	mpuset(MPU_MPU_GP, MPU_OFF, MPU_10V_4A, 0.0, 0.150, -0.500 );

	//////////////////////////////////////////////
	// End of GHB VGS UV qualify timer measurement



	///////////////////////////////////
	// UV on GHC, measuring on GLA
	///////////////////////////////////

	// Move DPIN from GLC to GLA
	cbitopen(	C10_DPINMUXTOGLA_OR_GLB_GLC_GP);
	lwait (3 MS);

	// GHC needs to be on before connecting HCMs

	// Read the fault
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( );
	lwait (3 MS);

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000010", DIG_HI, DIG_LO, MS_ALL );
	lwait (5 MS);

	// HCM 12/0/4/8 to GHC
	hcmuxon(MPUH_0_HCM_GP, HCM_CC_OR_SC_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );

	// HCM 13/1/5/9 to CC
	hcmuxon(MPUX_1_HCM_GP, HCM_GHC_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );
	lwait (3 MS);


	// Set blank time to max, so to mitigate the UV forcing
	custMap.config2.bcom.VDQ = 0;		// blank 
	custMap.config2.bcom.TVD = 0x3F;	// 6 bits of TVD
	serial.write (custMap.config2);
	serial.run();
	lwait (1 MS);

	
	// Creating the UV condition via MPU
	mpuset(MPU_MPU_GP, MPU_FV_LO_CHAN, MPU_10V_4A, -3.0, 0.150, -0.800 );
	lwait (1 MSEC);
	
	// Turn off the GHC for now, MPU should hold GHC at UV voltage, keeping the 
	// slew current control in force
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

	// Read the fault
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( );

	// Now set the blank time back to default
	custMap.config2.bcom.VDQ = 0;		// blank 
	custMap.config2.bcom.TVD = iDefaultTVD;	// 6 bits of TVD
	serial.write (custMap.config2);
	serial.run();
	lwait (1 MS);

	qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO");

	// Enable GHA/GLB via HA/LB pins
	// If it goes right, we'd see GLB turning on briefly, before turning off as 
	// GHA qualify timer kicks in
	mcurun(MCU_NOANALOG, "Vgs_QualTime_GHC" );

	qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 5000, -1, -1, 1 );

	RESULTS_STR	rsVgsUVQualTimerGHC	[NUM_SITES];
	groupgetresults( rsVgsUVQualTimerGHC, NUM_SITES );
	msScaleDataAll( 1E-3, rsVgsUVQualTimerGHC, NUM_SITES );	//to us
	msLogResultAll( DSIndex++, rsVgsUVQualTimerGHC );

	// so that residue voltage on MPU pins wouldn't kill the next test
	mpuset(MPU_MPU_GP, MPU_FV_LO_CHAN, MPU_10V_4A, 0.0, 0.150, -0.800 );
	lwait (1 MS);

	// Read the fault
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( );

	// clean up

	// disable qtmu between relay switching
	qtmuarm( DIG_QTMU_DIGQTMU_GP, "OFF");

	////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
	lwait (1 MS);

	//mpuset(MPU_MPU_GP, MPU_OFF, MPU_10V_4A, 0.0, 0.150, -0.500 );
	mpuset(MPU_MPU_GP, MPU_FI_LO_CHAN, MPU_10V_4A, 0.0, 0.150, -0.500 );

	//////////////////////////////////////////////
	// End of GHC VGS UV qualify timer measurement


	// Clean up so to get ready for the GLx qualify timer tests

	cbitopen(	C22_GLXTOAPU_HCM_OR_DPIN_GP, // GLx to DPIN
				C9_DPINMUXTOGLB_OR_GLA_GLC_GP,
				C10_DPINMUXTOGLA_OR_GLB_GLC_GP); 

	lwait (3 MS );

	// HCM 12/0/4/8 off GHC
	hcmuxoff(MPUH_0_HCM_GP, HCM_CC_OR_SC_RELAY, HCMUX_RESET_OFF);

	// HCM 13/1/5/9 off CC
	hcmuxoff(MPUX_1_HCM_GP, HCM_GHC_RELAY, HCMUX_RESET_OFF);

	gpropenm(GPM31_MPU88AL_PGND_MPU88ALDIF_GP, GPM32_MPU89BL_PGND_MPU89BLDIF_GP, GPM7_HCM12_HCM13_MPU88H_OR_MPU88L_GP, GPM15_HCM0_HCM1_MPU89H_OR_MPU89L_GP);
	lwait (3 MS);

	//	For the low side VGS UV, turn on the low side gate drive, connect a voltage source between 
	// GLx and VREG. 


	//	Connect floating resource from Vreg to GLA.
	// 
	// For site 1 (rest of sites are grouped)
	// Vreg: MPU_88 L -(KM8-C)-> HCM15_IN -(HCM)-> HCM15D -> Vreg
	// GLA : MPU_88 H -> HCM14_IN -(HCM)-> HCM14A -(K22-O)-> GLA

	// MPUL off GND, then go to HCM14IN/2IN/6IN/10IN
	gprclosem(GPM31_MPU88AL_PGND_MPU88ALDIF_GP, GPM32_MPU89BL_PGND_MPU89BLDIF_GP, GPM8_HCM14_HCM15_MPU88H_OR_MPU88L_GP, GPM16_HCM2_HCM3_MPU89H_OR_MPU89L_GP);


	///////////////////////////////////
	// UV on GLA, measuring on GHB
	///////////////////////////////////

	// Connect GHx DPIN (D12) to GHB
	cbitopen (	C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP );
	cbitclose( C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_GP, C21_GHXTOAPU_HCM_OR_DPIN_GP );
	lwait (3 MS);

	// GLA has to be on first

	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( );

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "010000", DIG_HI, DIG_LO, MS_ALL );
	lwait (3 MS);

	// HCM 14/2/6/10 to GLA
	hcmuxon(MPUH_2_HCM_GP, HCM_GLA_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );

	// HCM 15/2/7/11 to VREG
	hcmuxon(MPUX_3_HCM_GP, HCM_VREG_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );

	lwait (3 MS);

	// Conditioning GHx DPIN, it was used a voltage reference for the SDO
	dpinviset( "GHx", DPIN_OFF, 0.0, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	

	gate_hi = 0.50*vreg/2.0;		
	gate_lo = 0.30*vreg/2.0;
	
	dpinrcvset("GHx", DPIN_RCV_IO,	gate_hi, gate_lo, MS_ALL );

	qtmustart( DIG_QTMU_DIGQTMU_GP, "GHx", QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
	qtmustop( DIG_QTMU_DIGQTMU_GP, "GHx", QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );

	lwait (3 MSEC);

	// Set blank time to max, so to mitigate the UV forcing

	custMap.config2.bcom.VDQ = 0;		// blank 
	custMap.config2.bcom.TVD = 0x3F;	// 6 bits of TVD
	serial.write (custMap.config2);
	serial.run();
	lwait (1 MS);

	
	// Turn off the GHC for now, MPU should hold GHC at UV voltage, keeping the 
	// slew current control in force
	mpuset(MPU_MPU_GP, MPU_FV_LO_CHAN, MPU_10V_4A, -3.0, 0.150, -0.800 );
	lwait (1 MSEC);
	
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

	// Read the fault
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( );

	// Now set the blank time back to default

	custMap.config2.bcom.VDQ = 0;		// blank 
	custMap.config2.bcom.TVD = iDefaultTVD;	// 6 bits of TVD
	serial.write (custMap.config2);
	serial.run();
	lwait (1 MS);

	qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO");

	// Enable GHB/GLA via HB/LA pins
	// If it goes right, we'd see GHC turning on briefly, before turning off as 
	// GLA qualify timer kicks in
	mcurun(MCU_NOANALOG, "Vgs_QualTime_GLA" );
	qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 5000, -1, -1, 1 );

	RESULTS_STR	rsVgsUVQualTimerGLA [NUM_SITES];
	groupgetresults( rsVgsUVQualTimerGLA, NUM_SITES );
	msScaleDataAll( 1E-3, rsVgsUVQualTimerGLA, NUM_SITES );	//to us
	msLogResultAll( DSIndex++, rsVgsUVQualTimerGLA );

	// so that residue voltage on MPU pins wouldn't kill the next test
	mpuset(MPU_MPU_GP, MPU_FV_LO_CHAN, MPU_10V_4A, 0.0, 0.150, -0.800 );
	lwait (1 MS);

	// Read the fault
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( );

	// clean up

	// disable qtmu between relay switching
	qtmuarm( DIG_QTMU_DIGQTMU_GP, "OFF");

	////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
	lwait (1 MS);

	mpuset(MPU_MPU_GP, MPU_OFF, MPU_10V_4A, 0.0, 0.150, -0.500 );

	// HCM 15/2/7/11
	hcmuxoff(MPUX_3_HCM_GP, HCM_VREG_RELAY, HCMUX_WAIT_OFF);
	// HCM 14/2/6/10
	hcmuxoff(MPUH_2_HCM_GP, HCM_GLA_RELAY,  HCMUX_WAIT_OFF );

	// End of GLA qualify timer test
	////////////////////////////////

	///////////////////////////////////
	// UV on GLB, measuring on GHC
	///////////////////////////////////

	// Connect GHx DPIN (D12) to GHC
	cbitclose( C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP);
	lwait (3 MS);

	// GLB has to be on first

	// Read the fault
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( );

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000100", DIG_HI, DIG_LO, MS_ALL );
	lwait (3 MS);

	// HCM 14/2/6/10 to GLB
	hcmuxon(MPUH_2_HCM_GP, HCM_GLB_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );

	// HCM 15/2/7/11 to VREG
	hcmuxon(MPUX_3_HCM_GP, HCM_VREG_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );

	lwait (3 MS);


	// Set blank time to max, so to mitigate the UV forcing
	custMap.config2.bcom.VDQ = 0;		// blank 
	custMap.config2.bcom.TVD = 0x3F;	// 6 bits of TVD
	serial.write (custMap.config2);
	serial.run();
	lwait (1 MS);

	
	// Turn off the GHC for now, MPU should hold GHC at UV voltage, keeping the 
	// slew current control in force
	mpuset(MPU_MPU_GP, MPU_FV_LO_CHAN, MPU_10V_4A, -3.0, 0.150, -0.800 );
	lwait (1 MSEC);
	
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

	// Read the fault
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( );

	// Now set the blank time back to default

	custMap.config2.bcom.VDQ = 0;		// blank 
	custMap.config2.bcom.TVD = iDefaultTVD;	// 6 bits of TVD
	serial.write (custMap.config2);
	serial.run();
	lwait (1 MS);

	qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO");

	// Enable GHC/GLB via HC/LB pins
	// If it goes right, we'd see GHC turning on briefly, before turning off as 
	// GLB qualify timer kicks in
	mcurun(MCU_NOANALOG, "Vgs_QualTime_GLB" );
	qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 5000, -1, -1, 1 );

	RESULTS_STR	rsVgsUVQualTimerGLB [NUM_SITES];
	groupgetresults( rsVgsUVQualTimerGLB, NUM_SITES );
	msScaleDataAll( 1E-3, rsVgsUVQualTimerGLB, NUM_SITES );	//to us
	msLogResultAll( DSIndex++, rsVgsUVQualTimerGLB );

	// so that residue voltage on MPU pins wouldn't kill the next test
	mpuset(MPU_MPU_GP, MPU_FV_LO_CHAN, MPU_10V_4A, 0.0, 0.150, -0.800 );
	lwait (1 MS);

	// Read the fault
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( );

	// clean up

	// disable qtmu between relay switching
	qtmuarm( DIG_QTMU_DIGQTMU_GP, "OFF");

	////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
	lwait (1 MS);

	mpuset(MPU_MPU_GP, MPU_OFF, MPU_10V_4A, 0.0, 0.150, -0.500 );

	// HCM 15/2/7/11
	hcmuxoff(MPUX_3_HCM_GP, HCM_VREG_RELAY, HCMUX_WAIT_OFF);
	// HCM 14/2/6/10
	hcmuxoff(MPUH_2_HCM_GP, HCM_GLB_RELAY,  HCMUX_WAIT_OFF );

	// End of GLB qualify timer test
	////////////////////////////////

	///////////////////////////////////
	// UV on GLC, measuring on GHA
	///////////////////////////////////

	// Connect GHx DPIN (D12) to GHA
	cbitopen( C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_GP);
	lwait (3 MS);

	// GLC has to be on first

	// Read the fault
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( );

	//////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000001", DIG_HI, DIG_LO, MS_ALL );
	lwait (3 MS);

	// HCM 14/2/6/10 to GLC
	hcmuxon(MPUH_2_HCM_GP, HCM_GLC_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );

	// HCM 15/2/7/11 to VREG
	hcmuxon(MPUX_3_HCM_GP, HCM_VREG_RELAY, HCMUX_RESET_OFF, HCMUX_WAIT_OFF );

	lwait (3 MS);


	// Set blank time to max, so to mitigate the UV forcing
	custMap.config2.bcom.VDQ = 0;		// blank 
	custMap.config2.bcom.TVD = 0x3F;	// 6 bits of TVD
	serial.write (custMap.config2);
	serial.run();
	lwait (1 MS);

	
	// Turn off the GHA for now, MPU should hold GHA at UV voltage, keeping the 
	// slew current control in force
	mpuset(MPU_MPU_GP, MPU_FV_LO_CHAN, MPU_10V_4A, -3.0, 0.150, -0.800 );
	lwait (1 MSEC);
	
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

	// Read the fault
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( );

	// Now set the blank time back to default

	custMap.config2.bcom.VDQ = 0;		// blank 
	custMap.config2.bcom.TVD = iDefaultTVD;	// 6 bits of TVD
	serial.write (custMap.config2);
	serial.run();
	lwait (1 MS);

	qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO");

	// Enable GHA/GLC via HC/LB pins
	// If it goes right, we'd see GHA turning on briefly, before turning off as 
	// GLC qualify timer kicks in
	mcurun(MCU_NOANALOG, "Vgs_QualTime_GLC" );
	qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 5000, -1, -1, 1 );

	RESULTS_STR	rsVgsUVQualTimerGLC [NUM_SITES];
	groupgetresults( rsVgsUVQualTimerGLC, NUM_SITES );
	msScaleDataAll( 1E-3, rsVgsUVQualTimerGLC, NUM_SITES );	//to us
	msLogResultAll( DSIndex++, rsVgsUVQualTimerGLC );

	// so that residue voltage on MPU pins wouldn't kill the next test
	mpuset(MPU_MPU_GP, MPU_FV_LO_CHAN, MPU_10V_4A, 0.0, 0.150, -0.800 );
	lwait (1 MS);

	// Read the fault
	serial.read( custMap.Diag0 );
	serial.read( custMap.Diag1 );
	serial.read( custMap.Diag2 );
	serial.read( custMap.Status );
	serial.run( );

	// clean up

	// disable qtmu between relay switching
	qtmuarm( DIG_QTMU_DIGQTMU_GP, "OFF");

	////////////////////////////////////
	//	                           H H H
	//	                           A B C
	//	                           |L|L|L
	//							   |A|B|C
	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
	lwait (1 MS);

	mpuset(MPU_MPU_GP, MPU_OFF, MPU_10V_4A, 0.0, 0.150, -0.500 );

	// HCM 15/2/7/11
	hcmuxoff(MPUX_3_HCM_GP, HCM_VREG_RELAY, HCMUX_WAIT_OFF);
	// HCM 14/2/6/10
	hcmuxoff(MPUH_2_HCM_GP, HCM_GLC_RELAY,  HCMUX_WAIT_OFF );

	// End of GLC qualify timer test
	////////////////////////////////

	// Restore all relays
	gpropenm(GPM31_MPU88AL_PGND_MPU88ALDIF_GP, GPM32_MPU89BL_PGND_MPU89BLDIF_GP, GPM8_HCM14_HCM15_MPU88H_OR_MPU88L_GP, GPM16_HCM2_HCM3_MPU89H_OR_MPU89L_GP);
	lwait (3 MSEC);
	cbitopen( C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP, C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_GP, C21_GHXTOAPU_HCM_OR_DPIN_GP );
	lwait (3 MS );

	// The end of the VGS UV qualify timer test
	//////////////////////////////////////////////////////////////////////////////


	////////////////////////////////////////////////////////////////////////////////
	// This is the VDS OV qualify timer test
	if (true)
	{
		// This test is very similiar to the VGS UV above, though the setup is a bit simpler
		// OV is created by forcing SA below VBRG (for the GHx pins) or above VBRG (for the GLx pins)
		// Then Hx and Lx pins are called to turn on the GHx and GLx. As the OV condition exists and
		// the DUT in blanket mode, the output will run for a period controlled by the qualify timer
		// then shut off.
		// Once again the GHx pins under OV condition do not have clean transitions. GLx pin in a 
		// different phase has to be used for a clean signal. Therefore the VGS UV setup is borrowed here
		// GHA OV -> monitor on GLB, GHB OV -> GLC, GHC OV -> GLA

		// The GLx pins do have clean transition, no need to monitor on different pins
		// GLA OV -> monitor on GLA, GLB OV -> GLB, GLC OV -> GLC

		// open Sx
		cbitopen( C57_GNDDISC_OR_SX_USRBIT_S1 ); 

		// connect SPU from VBRG (spu-L) to SA (spu-h) on SA, SB, SC
		cbitclose(	C25_SPUDISC_OR_VBRG_SX_GP,
					C27_SPUDISC_OR_CX_SX_GP,
					C28_SPUTOCX_OR_SX_GP );		

		// lift off low sides of SPUs
		gprclosek(	GPK_SPUBTOGNDORDIFF_GP,
					GPK_SPUCTOGNDORDIFF_GP,
					GPK_SPUDTOGNDORDIFF_GP );

		lwait (3 MS);

		sp100set( SPU_B_GP, SP_FV, 0.0, SP_10V, SP_2MA );
		sp100set( SPU_C_GP, SP_FV, 0.0, SP_10V, SP_2MA );
		sp100set( SPU_D_GP, SP_FV, 0.0, SP_10V, SP_2MA );

		custMap.Mask0.frame.fields.content = 0xFFF;	//mask all faults
		custMap.Mask1.frame.fields.content = 0xFFF; //mask all faults
		custMap.Mask2.frame.fields.content = 0xFFF; //mask all faults
		custMap.SOFault0.frame.fields.content = 0;	//do not stop on fault
		custMap.SOFault1.frame.fields.content = 0;	//do not stop on fault

		custMap.SOFault1.bcom.FDSO = 1; // FSDO set, so VDS OV can turn off output 	

		//Allow VDS OVLO (on all drivers).
		custMap.Mask1.bcom.ALO = 0;
		custMap.Mask1.bcom.BLO = 0;
		custMap.Mask1.bcom.CLO = 0;
		custMap.Mask1.bcom.AHO = 0;
		custMap.Mask1.bcom.BHO = 0;
		custMap.Mask1.bcom.CHO = 0;

		serial.write( custMap.Mask0 );
		serial.write( custMap.Mask1 );
		serial.write( custMap.Mask2 );
		serial.write( custMap.SOFault0 );
		serial.write( custMap.SOFault1 );

		serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
		serial.read (custMap.config2);

		serial.run( );

		cbitopen( C6_DPINTOGXYDIV_OR_DIRECT_GP );

		// DPINs on both GHx and GLx
		// GLx DPIN to GLB
		cbitclose( C21_GHXTOAPU_HCM_OR_DPIN_GP, C22_GLXTOAPU_HCM_OR_DPIN_GP, C10_DPINMUXTOGLA_OR_GLB_GLC_GP);
		cbitopen (C9_DPINMUXTOGLB_OR_GLA_GLC_GP);
		lwait( 3 MS );



		gate_hi = 0.85*vreg/2.0;		
		gate_lo = 0.15*vreg/2.0;

		dpinrcvset("GLx", DPIN_RCV_IO,	gate_hi, gate_lo, MS_ALL );

		qtmustart( DIG_QTMU_DIGQTMU_GP, "GLx", QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
		qtmustop( DIG_QTMU_DIGQTMU_GP, "GLx", QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );


		///////////////////////////////////////////////////////////////
		// GHA VDS OV qualify timer test

		//High Side VDS, hold Sx beyond OV thresold and turn on GHA
		sp100set( SPU_B_GP, SP_FV, -2.0, SP_10V, SP_2MA );

		qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO");

		mcurun(MCU_NOANALOG, "Vgs_QualTime_GHA" );
		lwait (1 MS);

		qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 5000, -1, -1, 1 );

		RESULTS_STR	rsVdsOVQualTimerGHA	[NUM_SITES];
		groupgetresults( rsVdsOVQualTimerGHA, NUM_SITES );
		msScaleDataAll( 1E-3, rsVdsOVQualTimerGHA, NUM_SITES );	//to us
		msLogResultAll( DSIndex++,  rsVdsOVQualTimerGHA );

		////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
		lwait (1 MS);

		// Remove OV condition
		sp100set( SPU_B_GP, SP_FV, 0.0, SP_10V, SP_2MA );

		// read and clear the fault

		serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
		serial.read (custMap.config2);

		serial.run( );

		// disable qtmu between relay switching
		qtmuarm( DIG_QTMU_DIGQTMU_GP, "OFF");

		// End of GHA VDS OV qualify timer test
		////////////////////////////////////////////

		///////////////////////////////////////////////////////////////
		// GHB VDS OV qualify timer test

		//High Side VDS, hold Sx beyond OV thresold and turn on GHB
		sp100set( SPU_C_GP, SP_FV, -2.0, SP_10V, SP_2MA );

		// Move GLx DPIN to GLC
		cbitclose (C9_DPINMUXTOGLB_OR_GLA_GLC_GP);

		//cbitclose( C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_GP);
		//cbitopen (C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP);

		lwait (3 MS);


		qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO");

		mcurun(MCU_NOANALOG, "Vgs_QualTime_GHB" );
		lwait (1 MS);

		qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 5000, -1, -1, 1 );

		RESULTS_STR	rsVdsOVQualTimerGHB	[NUM_SITES];
		groupgetresults( rsVdsOVQualTimerGHB, NUM_SITES );
		msScaleDataAll( 1E-3, rsVdsOVQualTimerGHB, NUM_SITES );	//to us
		msLogResultAll( DSIndex++,  rsVdsOVQualTimerGHB );

		////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
		lwait (1 MS);

		// Remove OV condition
		sp100set( SPU_C_GP, SP_FV, 0.0, SP_10V, SP_2MA );

		// read and clear the fault

		serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
		serial.read (custMap.config2);

		serial.run( );

		// disable qtmu between relay switching
		qtmuarm( DIG_QTMU_DIGQTMU_GP, "OFF");

		// End of GHB VDS OV qualify timer test
		////////////////////////////////////////////

		///////////////////////////////////////////////////////////////
		// GHC VDS OV qualify timer test

		//High Side VDS, hold Sx beyond OV thresold and turn on GHC
		sp100set( SPU_D_GP, SP_FV, -2.0, SP_10V, SP_2MA );

		// Move GLx DPIN to GLA
		cbitopen (C10_DPINMUXTOGLA_OR_GLB_GLC_GP);

		lwait (3 MS);


		qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO");

		mcurun(MCU_NOANALOG, "Vgs_QualTime_GHC" );
		lwait (1 MS);

		qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 5000, -1, -1, 1 );

		RESULTS_STR	rsVdsOVQualTimerGHC	[NUM_SITES];
		groupgetresults( rsVdsOVQualTimerGHC, NUM_SITES );
		msScaleDataAll( 1E-3, rsVdsOVQualTimerGHC, NUM_SITES );	//to us
		msLogResultAll( DSIndex++,  rsVdsOVQualTimerGHC );

		////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
		lwait (1 MS);

		// Remove OV condition
		sp100set( SPU_D_GP, SP_FV, 0.0, SP_10V, SP_2MA );

		// read and clear the fault

		serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
		serial.read (custMap.config2);

		serial.run( );

		// disable qtmu between relay switching
		qtmuarm( DIG_QTMU_DIGQTMU_GP, "OFF");

		// End of GHC VDS OV qualify timer test
		////////////////////////////////////////////

		// Gettting ready for the low side
		sp100set( SPU_B_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
		sp100set( SPU_C_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
		sp100set( SPU_D_GP, SP_OFF, 0.0, SP_10V, SP_2MA );


		// Putting the SPUL on the GND again
		gpropenk(	GPK_SPUBTOGNDORDIFF_GP,
					GPK_SPUCTOGNDORDIFF_GP,
					GPK_SPUDTOGNDORDIFF_GP );

		lwait (3 MS);

		// Getting SPUs ready
		sp100set( SPU_B_GP, SP_FV, 0.0, SP_10V, SP_2MA );
		sp100set( SPU_C_GP, SP_FV, 0.0, SP_10V, SP_2MA );
		sp100set( SPU_D_GP, SP_FV, 0.0, SP_10V, SP_2MA );


		dpinrcvset("GLx", DPIN_RCV_IO,	gate_hi, gate_lo, MS_ALL );

		qtmustart( DIG_QTMU_DIGQTMU_GP, "GLx", QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
		qtmustop( DIG_QTMU_DIGQTMU_GP, "GLx", QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );

		///////////////////////////////////////////////////////////////
		// GLA VDS OV qualify timer test

		// Now creating VDS OV on the GLA
		sp100set( SPU_B_GP, SP_FV, 2.0, SP_10V, SP_2MA );

		qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO");

		////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "010000", DIG_HI, DIG_LO, MS_ALL );
		lwait (1 MS);

		qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 5000, -1, -1, 1 );

		RESULTS_STR	rsVdsOVQualTimerGLA	[NUM_SITES];
		groupgetresults( rsVdsOVQualTimerGLA, NUM_SITES );
		msScaleDataAll( 1E-3, rsVdsOVQualTimerGLA, NUM_SITES );	//to us
		msLogResultAll( DSIndex++,  rsVdsOVQualTimerGLA );

		////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

		// Remove OV condition
		sp100set( SPU_B_GP, SP_FV, 0.0, SP_10V, SP_2MA );

		// read and clear the fault
		serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
		serial.read (custMap.config2);

		serial.run( );

		// disable qtmu between relay switching
		qtmuarm( DIG_QTMU_DIGQTMU_GP, "OFF");

		// End of GLA VDS OV qualify timer test
		////////////////////////////////////////////

		///////////////////////////////////////////////////////////////
		// GLB VDS OV qualify timer test

		cbitopen (C9_DPINMUXTOGLB_OR_GLA_GLC_GP);
		cbitclose (C10_DPINMUXTOGLA_OR_GLB_GLC_GP);
		lwait (3 MS);

		// Now creating VDS OV on the GLB
		sp100set( SPU_C_GP, SP_FV, 2.0, SP_10V, SP_2MA );

		qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO");

		////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "000100", DIG_HI, DIG_LO, MS_ALL );
		lwait (1 MS);

		qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 5000, -1, -1, 1 );

		RESULTS_STR	rsVdsOVQualTimerGLB	[NUM_SITES];
		groupgetresults( rsVdsOVQualTimerGLB, NUM_SITES );
		msScaleDataAll( 1E-3, rsVdsOVQualTimerGLB, NUM_SITES );	//to us
		msLogResultAll( DSIndex++,  rsVdsOVQualTimerGLB );

		////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

		// Remove OV condition
		sp100set( SPU_C_GP, SP_FV, 0.0, SP_10V, SP_2MA );

		// read and clear the fault
		serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
		serial.read (custMap.config2);

		serial.run( );

		// disable qtmu between relay switching
		qtmuarm( DIG_QTMU_DIGQTMU_GP, "OFF");

		// End of GLB VDS OV qualify timer test
		////////////////////////////////////////////

		///////////////////////////////////////////////////////////////
		// GLC VDS OV qualify timer test

		cbitclose (C9_DPINMUXTOGLB_OR_GLA_GLC_GP);
		lwait (3 MS);

		// Now creating VDS OV on the GLC
		sp100set( SPU_D_GP, SP_FV, 2.0, SP_10V, SP_2MA );

		qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO");

		////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "000001", DIG_HI, DIG_LO, MS_ALL );
		lwait (1 MS);

		qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 5000, -1, -1, 1 );

		RESULTS_STR	rsVdsOVQualTimerGLC	[NUM_SITES];
		groupgetresults( rsVdsOVQualTimerGLC, NUM_SITES );
		msScaleDataAll( 1E-3, rsVdsOVQualTimerGLC, NUM_SITES );	//to us
		msLogResultAll( DSIndex++,  rsVdsOVQualTimerGLC );

		////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

		// Remove OV condition
		sp100set( SPU_D_GP, SP_FV, 0.0, SP_10V, SP_2MA );

		// read and clear the fault
		serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
		serial.read (custMap.config2);

		serial.run( );

		// disable qtmu between relay switching
		qtmuarm( DIG_QTMU_DIGQTMU_GP, "OFF");

		// End of GLC VDS OV qualify timer test
		////////////////////////////////////////////

		sp100set( SPU_B_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
		sp100set( SPU_C_GP, SP_OFF, 0.0, SP_10V, SP_2MA );
		sp100set( SPU_D_GP, SP_OFF, 0.0, SP_10V, SP_2MA );

		cbitclose(	C6_DPINTOGXYDIV_OR_DIRECT_GP,
					C57_GNDDISC_OR_SX_GP);
		cbitopen(	C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP, 
					C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_GP, 
					C9_DPINMUXTOGLB_OR_GLA_GLC_GP, 
					C10_DPINMUXTOGLA_OR_GLB_GLC_GP, 
					C21_GHXTOAPU_HCM_OR_DPIN_GP, 
					C22_GLXTOAPU_HCM_OR_DPIN_GP, 
					C25_SPUDISC_OR_VBRG_SX_GP,
					C27_SPUDISC_OR_CX_SX_GP,
					C28_SPUTOCX_OR_SX_GP );		
		lwait (3 MS);

	}
	else                                                                                                                                                                                                                                                                                       
	{
		DSIndex += 6;
	}

	// The end of the VDS OV qualify timer test
	////////////////////////////////////////////////////////////////////////////////


	///////////////////////////////////////////////////////
	// This is the overcurrent qualify timer test

	if (product == A491061 )
	{

		cbitopen( C38_CSXP_CSXM_DISC_OR_COMMON_GP, C6_DPINTOGXYDIV_OR_DIRECT_GP  );
		cbitclose( C37_CSXPTOAPU_OR_DIV_GP, C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP, C21_GHXTOAPU_HCM_OR_DPIN_GP );
		lwait (3 MS);

		custMap.Mask0.frame.fields.content = 0xFFF;	//mask all faults
		custMap.Mask1.frame.fields.content = 0xFFF; //mask all faults
		custMap.Mask2.frame.fields.content = 0xFFF; //mask all faults
		custMap.SOFault0.frame.fields.content = 0;	//do not stop on fault
		custMap.SOFault1.frame.fields.content = 0;	//do not stop on fault
		
		custMap.SOFault1.b6.FOC = 1; // FOC set, so OC can turn off output 	

		serial.write( custMap.Mask0 );
		serial.write( custMap.Mask1 );
		serial.write( custMap.Mask2 );
		serial.write( custMap.SOFault0 );
		serial.write( custMap.SOFault1 );

		serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
		serial.read (custMap.config2);

		serial.run( );


		// be wary of glitches! Need to carefully select thresholds 
		// or we are going to get glitches instead of actual reading
		gate_hi = 0.85*vreg/2.0;		
		gate_lo = 0.15*vreg/2.0;
		
		dpinrcvset("GHx", DPIN_RCV_IO,	gate_hi, gate_lo, MS_ALL );

		qtmustart( DIG_QTMU_DIGQTMU_GP, "GHx", QTMU_RCVL, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
		qtmustop( DIG_QTMU_DIGQTMU_GP, "GHx", QTMU_RCVH, QTMU_NEG, 0, QTMU_NOFILTER, 0.0 );

		// Blank mode on
		custMap.config0.b6.OCQ = 1;
		serial.write (custMap.config0);

		// OCT to 200 mV
		custMap.config1.b6.OCT = 1;
		serial.write (custMap.config1);
		serial.run( );


		////////////////////////////////////
		// CS1 OC timer

		// 400 mV should be over the 200 mV preset OCT level
		// note that the 9:1 divider is on
		apu12set( CS1P_APU_GP, APU12_FV, 4.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		lwait (1 MS);
		qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO");

		// Attempt to enable GHA via HA pin

		//////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "100000", DIG_HI, DIG_LO, MS_ALL );
		lwait (1 MS);

		qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 20000);

		RESULTS_STR	rsOCQualTimerCS1	[NUM_SITES];
		groupgetresults( rsOCQualTimerCS1, NUM_SITES );
		msScaleDataAll( 1E-3, rsOCQualTimerCS1, NUM_SITES );
		msLogResultAll( DSIndex++, rsOCQualTimerCS1 );

		////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

		// Remove OC condition
		apu12set( CS1P_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		lwait (1 MS);
		apu12set( CS1P_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		lwait (1 MS);

		// Read the fault
		serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
		serial.run( );
	
		// disable qtmu between relay switching
		qtmuarm( DIG_QTMU_DIGQTMU_GP, "OFF");

		// End of CS1 OC timer
		////////////////////////////////////

		////////////////////////////////////
		// CS2 OC timer

		// 400 mV should be over the 200 mV preset OCT level
		// note that the 9:1 divider is on
		apu12set( CS2P_APU_GP, APU12_FV, 4.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		lwait (1 MS);

		qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO");

		// Attempt to enable GHA via HA pin

		//////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "100000", DIG_HI, DIG_LO, MS_ALL );
		lwait (1 MS);

		qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 20000);

		RESULTS_STR	rsOCQualTimerCS2	[NUM_SITES];
		groupgetresults( rsOCQualTimerCS2, NUM_SITES );
		msScaleDataAll( 1E-3, rsOCQualTimerCS2, NUM_SITES );
		msLogResultAll( DSIndex++, rsOCQualTimerCS2 );

		// Remove OC condition
		apu12set( CS2P_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		lwait (1 MS);
		apu12set( CS2P_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		lwait (1 MS);

		////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

		// Read the fault
		serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
		serial.run( );

		// disable qtmu between relay switching
		qtmuarm( DIG_QTMU_DIGQTMU_GP, "OFF");

		// End of CS2 OC timer
		////////////////////////////////////

		////////////////////////////////////
		// CS3 OC timer

		// 400 mV should be over the 200 mV preset OCT level
		// note that the 9:1 divider is on
		apu12set( CS3P_APU_GP, APU12_FV, 4.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		lwait (1 MS);

		qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO");

		// Attempt to enable GHA via HA pin

		//////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "100000", DIG_HI, DIG_LO, MS_ALL );
		lwait (1 MS);

		qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 20000);

		RESULTS_STR	rsOCQualTimerCS3	[NUM_SITES];
		groupgetresults( rsOCQualTimerCS3, NUM_SITES );
		msScaleDataAll( 1E-3, rsOCQualTimerCS3, NUM_SITES );
		msLogResultAll( DSIndex++, rsOCQualTimerCS3 );

		// Remove OC condition
		apu12set( CS3P_APU_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		lwait (1 MS);
		apu12set( CS3P_APU_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		lwait (1 MS);

		////////////////////////////////////
		//	                           H H H
		//	                           A B C
		//	                           |L|L|L
		//							   |A|B|C
		dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

		// Read the fault
		serial.read( custMap.Diag0 );
		serial.read( custMap.Diag1 );
		serial.read( custMap.Diag2 );
		serial.read( custMap.Status );
		serial.run( );

		// disable qtmu between relay switching
		qtmuarm( DIG_QTMU_DIGQTMU_GP, "OFF");

		// End of CS3 OC timer
		////////////////////////////////////

		cbitclose( C38_CSXP_CSXM_DISC_OR_COMMON_GP, C6_DPINTOGXYDIV_OR_DIRECT_GP  );
		cbitopen( C37_CSXPTOAPU_OR_DIV_GP, C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP, C21_GHXTOAPU_HCM_OR_DPIN_GP );
		lwait (3 MS);
	}
	else
	{
		DSIndex += 3;
	}

	// The end of overcurrent qualify timer test
	///////////////////////////////////////////////////////

	cbitopen(	C12_DIAGTOAPU_OR_DPIN_GP,
				C21_GHXTOAPU_HCM_OR_DPIN_GP,
				C22_GLXTOAPU_HCM_OR_DPIN_GP,
				C6_DPINTOGXYDIV_OR_DIRECT_GP,
				C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP); 
				//C9_DPINMUXTOGLB_OR_GLA_GLC_GP  );



	lwait (3 MS);

	dpinviset( "GHx", DPIN_LOAD, DIG_HI*0.5, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Reference for SDO Buffer, 500 Ohm R pullup to Voltage source

	qtmumode( DIG_QTMU_DIGQTMU_GP, QTMU_OFF, QTMU_ARMOUTOFF );

	if( temperature == HOT )
		setSPIDefaultSpeed();

	//////////////////////////////////////
	// Power-down the DUT
	if( product == A491061 )
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	else
	{
		apu12set( RESETN_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		apu12set( POK_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	}	

	return( msSiteStat( MS_ALL ) ); // Return w/status

}// END_ETS_PRGFLOW_FUNC


	////////////////////////////////////////////////////////////////////////////////
	// This is the VDS OV qualify timer test

	// Steps:
	// 1. Enable GHA via HA pin
	// 2. Set TM:   mon_gha_vds_ov 	77	analog monitor	High Side A vds overvoltage
	// 3. Set QTMU to watch for SDO going high as start, GHA going low as stop
	// 4. Write YDO, get QTMU results
	// 5. Clean up



	//custMap.config2.bcom.VDQ = 0;		// blank 
	//custMap.config2.bcom.TVD = 0x0F;	// 6 bits of TVD
	//serial.write (custMap.config2);
	//serial.run();
	//lwait (1 MS);

	//// 1. Enable GHA via HA pin
	////////////////////////////////////////
	////	                           H H H
	////	                           A B C
	////	                           |L|L|L
	////							   |A|B|C
	//dpinforce("GATE_CONTROL_ALL", "100000", DIG_HI, DIG_LO, MS_ALL );
	//lwait (1 MS);

	////custMap.config2.bcom.VDQ = 0;		// blank 
	////custMap.config2.bcom.TVD = 0x01;	// 6 bits of TVD
	////serial.write (custMap.config2);
	////serial.run();
	////lwait (1 MS);


	//// 2. Set TM:   mon_gha_vds_ov 	77	analog monitor	High Side A vds overvoltage
	////tmMap.dtmux.b.tmux_sel = MON_GHA_VDS_OV; // mon_gha_vds_ov 	77	analog monitor	High Side A vds overvoltage
	////serial.write( tmMap.dtmux );
	////serial.run();
	////lwait (1 MS);

	//// 3. Set QTMU to watch for SDO going high as start, GHA going low as stop
	//// Already set in the previous test
	////qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO");

	//// 4. Write YGU, get QTMU results
	////custMap.verifyCmd0.bcom.YDO = 1;
	//custMap.verifyCmd0.bcom.YGU = 1;
	//serial.write (custMap.verifyCmd0);
	//serial.run ();


	////qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 5000);

	////RESULTS_STR	rsVdsOVQualTimer	[NUM_SITES];
	////groupgetresults( rsVdsOVQualTimer, NUM_SITES );

	//// 5. Clean up
	////tmMap.dtmux.b.tmux_sel = 0;
	////serial.write( tmMap.dtmux );

	//custMap.verifyCmd0.bcom.YDO = 0;
	//custMap.verifyCmd0.bcom.YGU = 0;
	//serial.write (custMap.verifyCmd0);

	//serial.read( custMap.Diag0 );
	//serial.read( custMap.Diag1 );
	//serial.read( custMap.Diag2 );
	//serial.read( custMap.Status );
	//serial.run( );


	////////////////////////////////////////
	////	                           H H H
	////	                           A B C
	////	                           |L|L|L
	////							   |A|B|C
	//dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );
	//lwait (1 MS);

	// The end of the VDS OV qualify timer test
	////////////////////////////////////////////////////////////////////////////////

	
	//if (false)
	//{

	//	//2.	Set the dead time to non-zero value (this change may not be in the 4918 code, I need to update)
	//	//3.	Connect resource to Vbb, force 12V.
	//	// Already on 12V

	//	// get the DPIN on GHx
	//	cbitclose (C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_GP, C21_GHXTOAPU_HCM_OR_DPIN_GP);
	//	lwait (3 MSEC);

	//	//4.	Force RESET=EN=5V
	//	if( product == A491061 )
	//		apu12set( VIO_APU_GP, APU12_FV, VIO_MIN, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	//	//////////////////////////////////////
	//	// Power-up the DUT
	//	if( product == A491061 )
	//		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	//	else
	//	{
	//		apu12set( RESETN_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//		apu12set( POK_APU_GP, APU12_FV, DIG_HI, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//		dpinforce( "Enable", "1", DIG_HI, DIG_LO, MS_ALL );
	//	}	

	//	//////////////////////////////////////
	//	//	                           H H H
	//	//	                           A B C
	//	//	                           |L|L|L
	//	//							   |A|B|C
	//	dpinforce("GATE_CONTROL_ALL", "000000", DIG_HI, DIG_LO, MS_ALL );

	//	//5.	Program Vreg to 11V.
	//	//6.	Connect resource to Vreg, force 12V.
	//	double dVregForced = 12.0;
	//	apu12set( VREG_APU_GP, APU12_FV, dVregForced, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );

	//	//7.	Connect floating resource from Vreg to GLA.
	//	// For site 1 (rest of sites are grouped)
	//	// Vreg: MPU_88 L -(KM8-C)-> HCM15_IN -(HCM)-> HCM15D -> Vreg
	//	// GLA : MPU_88 H -> HCM14_IN -(HCM)-> HCM14A -(K22-O)-> GLA
	//	gprclosem(GPM8_HCM14_HCM15_MPU88H_OR_MPU88L_GP);

	//	// HCM 15/2/7/11
	//	hcmuxon(MPUX_3_HCM_GP, HCM_VREG_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_ON );
	//	// HCM 14/2/6/10
	//	hcmuxon(MPUH_2_HCM_GP, HCM_GLA_RELAY, HCMUX_RESET_ON, HCMUX_WAIT_ON );
	//	lwait (3 MSEC);

	//	//8.	Mask all faults except VGS UVLO (on all drivers).

	//	// 8A first wash everything


	//	custMap.Mask0.frame.fields.content = custMap.Mask1.frame.fields.content = custMap.Mask2.frame.fields.content = 0x1FF;
	//	custMap.SOFault0.frame.fields.content = custMap.SOFault1.frame.fields.content = 0;


	//	//except VGS UVLO (on all drivers).
	//	custMap.Mask0.frame.fields.content |= 0x15;
	//	// CLU Phase C low-side VGS undervoltage is bit 5
	//	// BLU Phase B low-side VGS undervoltage is bit 3
	//	// ALU Phase A low-side VGS undervoltage is bit 1

	//	Disable_QnA_WD();

	//	serial.write( custMap.Mask0 );
	//	serial.write( custMap.Mask1 );
	//	serial.write( custMap.Mask2 );
	//	serial.write( custMap.SOFault0 );
	//	serial.write( custMap.SOFault1 );

	//	//9.	Clear all faults.
	//	serial.read( custMap.Diag0 );
	//	serial.read( custMap.Diag1 );
	//	serial.read( custMap.Diag2 );
	//	serial.read( custMap.Status );
	//	serial.run( );


	//	// Set VDQ to max
	//	custMap.config2.bcom.VDQ = 0x1F;
	//	serial.write (custMap.config2);
	//	serial.run( );



	//	//10.	Set LA and HB high – both GHB and GLA should high.
	//	//////////////////////////////////////
	//	//	                           H H H
	//	//	                           A B C
	//	//	                           |L|L|L
	//	//							   |A|B|C
	//	dpinforce("GATE_CONTROL_ALL", "011000", DIG_HI, DIG_LO, MS_ALL );
	//	lwait (1 MSEC);	

	//	//11.	Set slew current on GLx to min value. Set slew current on GHx to max. 
	//	custMap.config8.bcom.IHF1 = 0x0f;
	//	custMap.config8.bcom.IHR1 = 0x0f;

	//	custMap.config11.bcom.ILF1 = 0x00;
	//	custMap.config11.bcom.ILR1 = 0x00;

	//	serial.write( custMap.config8 );
	//	serial.write( custMap.config11 );

	//	serial.run( );

	//	//12.	Set GLA 2V below Vreg to trip VGS UVLO. Note FGSU=1, so both GHB and GLA will drive low.

	//	// Since I have the low side on the VREG and high side on GLA
	//	mpuset(MPU_MPU_GP, MPU_FV_LO_CHAN, MPU_10V_400MA, 2.0, 0.100, -0.100 );
	//	lwait (1 MSEC);


	//	//13.	Set GLA to 10V below Vreg (GLA is still driving low).
	//	mpuset(MPU_MPU_GP, MPU_FV_LO_CHAN, MPU_10V_400MA, 10.0, 0.100, -0.100 );
	//	lwait (1 MSEC);

	//	double gate_hi = 0.75*dVregForced/2;
	//	double gate_lo = 0.15*dVregForced/2;


	//	//14.	Read DIAG 0 register. This will reset the fault. The GHB and GLA will attempt to turn on again, then turn off once VGS qual timer expires.
	//	dpinrcvset("GHx", DPIN_RCV_IO, gate_hi, gate_lo, MS_ALL );	

	//	qtmumode( DIG_QTMU_DIGQTMU_GP, QTMU_TIMER, QTMU_ARMOUTOFF );

	//	// first turn on
	//	qtmustart( DIG_QTMU_DIGQTMU_GP, "GHx", QTMU_RCVL, QTMU_POS, 0, 35 , 0.0 );
	//	// then turn off
	//	qtmustop( DIG_QTMU_DIGQTMU_GP, "GHx", QTMU_RCVH, QTMU_NEG, 0, 35 , 0.0 );

	//	qtmuarm( DIG_QTMU_DIGQTMU_GP, "AUTO", 1, QTMU_EDGE, QTMU_POS );
	//	lwait( 1 MS );

	//	serial.read ( custMap.Diag0);

	//	qtmumt( DIG_QTMU_DIGQTMU_GP, QTMU_READTIME, 500 );

	//	qtmuarm	( DIG_QTMU_DIGQTMU_GP, "OFF", 1, QTMU_EDGE, QTMU_POS );


	//	/////////////////////////
	//	// Log the results
	//	//msLogResultAll( DSIndex );


	//	/////////////////////////
	//	// Clean Up Code

	//	//////////////////////////////////////
	//	// Power-down the DUT
	//	if( product == A491061 )
	//		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	//	else
	//	{
	//		apu12set( RESETN_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//		apu12set( POK_APU_GP, APU12_FV, DIG_LO, APU12_10V, APU12_1MA, APU12_PIN_TO_VI );
	//		dpinforce( "Enable", "0", DIG_HI, DIG_LO, MS_ALL );
	//	}	


	//	mpuset(MPU_MPU_GP, MPU_OFF, MPU_10V_400MA, 10.0, 0.100, -0.100 );

	//	cbitopen (C8_DPINMUXTOSDO_GHA_OR_GHB_GHC_GP, C21_GHXTOAPU_HCM_OR_DPIN_GP);

	//	// HCM 15/2/7/11
	//	hcmuxoff(MPUX_3_HCM_GP, HCM_VREG_RELAY, HCMUX_WAIT_ON);
	//	// HCM 14/2/6/10
	//	hcmuxoff(MPUH_2_HCM_GP, HCM_GLA_RELAY,  HCMUX_WAIT_ON );

	//	gpropenm(GPM8_HCM14_HCM15_MPU88H_OR_MPU88L_GP);
	//	lwait (3 MSEC);
	//}


//} // END_ETS_PRGFLOW_FUNC
