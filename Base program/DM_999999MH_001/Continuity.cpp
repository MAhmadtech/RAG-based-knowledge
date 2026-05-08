#include	"includes.h"

enum CBITCONTACTGROUP
{
	OddsOn = 0,
	EvensOn,
	OddsOff,
	EvensOff, 
	ALL_OFF,
};

// prototypes
// Split the code here between the DFT method and the AHB method which requires some DFT testing for the MV simulation and ref cell erase
int	CBITGROUPSET( CBITCONTACTGROUP group);

// Test Function: Continuity
ETS_PRGFLOW_FUNC Continuity( int DSIndex, LPCTSTR TestLabel )
{
	CPP_TT_LOGGING(1, 1, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation.
	mark(0);
// Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	test_block=CONTACT_TESTS; 

	dpinforce( DPU_ALL_PINS, "-------- -------- -------- -------- -------- -------- -------- --------", 1.8, 0.0, MS_ALL );

	int						site=0,
							Idx,
							DSIdx=0;

	double					vdiode		= 99,
							ipin		= 99,
							vcont		= -0.2,	
							icont		= -0.2,
							FIMV_test_time,
							FVMI_test_time,
							program_test_time = 0;

	RESULTS_STR contact_single_pin[NUM_SITES],
				contact_group_odd_fvmi_neg[NUM_SITES*10],
				contact_group_odd_fvmi_pos[NUM_SITES*10],
				contact_group_even_fvmi_neg[NUM_SITES*9],
				contact_group_even_fvmi_pos[NUM_SITES*9];

	alarmset( ALARM_CLAMP, OFF );
	alarmset( ALARM_OVERRANGE, OFF );

	dpinviset("PWM",DPIN_OFF,3,DPIN_8V,DPIN_512UA,DPIN_CLAMP_OFF,DPIN_CLAMP_OFF,MS_ALL);
	dpinviset("GPBUF",DPIN_OFF,3,DPIN_8V,DPIN_512UA,DPIN_CLAMP_OFF,DPIN_CLAMP_OFF,MS_ALL);

	int	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_50KHZ));
	dpinperiod( dss_divider ); //50KHz

	//Unconnect pins
	cbitclose(	CBIT_38_Connect_APU_to_Unconnected_Pins_to_check_for_shorts);				// PINS 4, 24, 25, and 28 to APU19

	alarmset( ALARM_TEMPERATURE, OFF );

if( Post_Cont )
{
// Zero out all the power pins before going to Post-Continuity & then turn them off
	gprclosek(	GPK4_Connect_APU_to_OUTA,
				GPK5_Connect_APU_to_OUTB,
				GPK6_Connect_APU_to_OUTC,
				GPK7_Connect_SPU_to_VBB1 ); //connect SPU to VBB1
	cbitclose(	CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources, //connect OUTX to alternate line
				CBIT_34_Connect_APUs_to_CA_CB_and_CC); //connect APUs to CA, CB and CC

	lwait(1 MSEC);
	sp100set(	VBB1_SPU_GP,			SP_FV,		0.0, SP_10V, SP_2A );

	apu12set(	VREF_APU0_GP,			APU12_FV,	0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set(	VREG_APU1_GP,			APU12_FV,	0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set(	OUTA_APU14_GP,			APU12_FV,	0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set(	OUTB_APU15_GP,			APU12_FV,	0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set(	OUTC_APU16_GP,			APU12_FV,	0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set(	CA_APU17_GP,			APU12_FV,	0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set(	CB_APU18_GP,			APU12_FV,	0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set(	CC_UNCONNECT_APU19_GP,	APU12_FV,	0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	lwait(1 MSEC);

	sp100set(	VBB1_SPU_GP,			SP_OFF,		0.0, SP_10V, SP_2A );

	apu12set(	VREF_APU0_GP,			APU12_OFF,	0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set(	VREG_APU1_GP,			APU12_OFF,	0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set(	OUTA_APU14_GP,			APU12_OFF,	0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set(	OUTB_APU15_GP,			APU12_OFF,	0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set(	OUTC_APU16_GP,			APU12_OFF,	0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set(	CA_APU17_GP,			APU12_OFF,	0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set(	CB_APU18_GP,			APU12_OFF,	0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );
	apu12set(	CC_UNCONNECT_APU19_GP,	APU12_OFF,	0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI );

	gpropenk(	GPK4_Connect_APU_to_OUTA,
				GPK5_Connect_APU_to_OUTB,
				GPK6_Connect_APU_to_OUTC,
				GPK7_Connect_SPU_to_VBB1 ); //connect SPU to VBB1
	cbitopen(	CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources, //connect OUTX to alternate line
				CBIT_34_Connect_APUs_to_CA_CB_and_CC); //connect APUs to CA, CB and CC
}
//     _____            _   _             _ _             ______ _____   __  ____      __
//    / ____|          | | (_)           (_) |           |  ____|_   _| |  \/  \ \    / /
//   | |     ___  _ __ | |_ _ _ __  _   _ _| |_ _   _    | |__    | |   | \  / |\ \  / / 
//   | |    / _ \| '_ \| __| | '_ \| | | | | __| | | |   |  __|   | |   | |\/| | \ \/ /  
//   | |___| (_) | | | | |_| | | | | |_| | | |_| |_| |_  | |     _| |_  | |  | |  \  /   
//    \_____\___/|_| |_|\__|_|_| |_|\__,_|_|\__|\__, ( ) |_|    |_____| |_|  |_|   \/    
//                                               __/ |/                                  
//                                              |___/                                    
//
// Test all pins for Continuity - FI=-1mA, MV --> Reading the ESD diode
// Sx pins need to be connected to GND to check GHx, without that GHx reads open
//	
	CBITGROUPSET(ALL_OFF); //Reset everything back to default just in case something was left on

	if(0)
	{
		hcmuxon( MPUH_HCM12_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Connect HS of MPU to VBB
		hcmuxon( MPU_HCM13_GP, HCMxC_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Connect LS of MPU to OUTC

		hcmuxon( MPU_HCM13_GP, HCMxA_Relay, HCMUX_RESET_ON, HCMUX_WAIT_OFF );	//Connect LS of MPU to OUTA

		hcmuxoff( MPUH_HCM12_GP, HCMxA_Relay, HCMUX_WAIT_OFF );	//Connect LS of MPU to OUTC
		hcmuxoff( MPU_HCM13_GP, HCMxC_Relay, HCMUX_WAIT_OFF );	//Connect LS of MPU to OUTC

		hcmuxoff( MPU_HCM13_GP, HCMxA_Relay, HCMUX_WAIT_OFF );	//Connect LS of MPU to OUTC
	}

	CBITGROUPSET(OddsOn);

	//Test each pin individually
	//PIN 1
	apu12set(nFLT_APU4_GP, APU12_FI, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force -I 
	lwait(1 MSEC);
	apu12mv(nFLT_APU4_GP, 20, 13.0);													//Measure
	groupgetresults(contact_single_pin, NUM_SITES);				
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);							//Log results
	apu12set(nFLT_APU4_GP, APU12_OFF, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Turn off APU

	//PIN 3
	apu12set(FG_APU3_GP, APU12_FI, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );		// Force -I
	lwait(1 MSEC);
	apu12mv(FG_APU3_GP, 20, 13.0);														//Measure
	groupgetresults(contact_single_pin, NUM_SITES);				
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);							//Log results
	apu12set(FG_APU3_GP, APU12_OFF, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Turn off APU

	//PIN 9
	apu12set(CA_APU17_GP, APU12_FI, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force -I
	lwait(1 MSEC);
	apu12mv(CA_APU17_GP, 20, 13.0);														//Measure
	groupgetresults(contact_single_pin, NUM_SITES);				
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);							//Log results
	apu12set(CA_APU17_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force to 0V
	lwait(1 MSEC);
	apu12set(CA_APU17_GP, APU12_OFF, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Turn off APU

	//PIN 11
	apu12set(OUTB_APU15_GP, APU12_FI, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force -I
	lwait(1 MSEC);
	apu12mv(OUTB_APU15_GP, 20, 13.0);													//Measure
	groupgetresults(contact_single_pin, NUM_SITES);				
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);							//Log results
	apu12set(OUTB_APU15_GP, APU12_OFF, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Turn off APU

	//PIN 13
	apu12set(OUTC_APU16_GP, APU12_FI, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force -I
	lwait(1 MSEC);
	apu12mv(OUTC_APU16_GP, 20, 13.0);													//Measure
	groupgetresults(contact_single_pin, NUM_SITES);				
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);							//Log results
	apu12set(OUTC_APU16_GP, APU12_OFF, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Turn off APU


	//PIN 17
	apu12set(SENP_OUTC_APU12_GP, APU12_FI, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force -I 
	lwait(1 MSEC);
	apu12mv(SENP_OUTC_APU12_GP, 20, 13.0);												//Measure
	groupgetresults(contact_single_pin, NUM_SITES);				
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);							//Log results
	apu12set(SENP_OUTC_APU12_GP, APU12_OFF, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Turn off APU

	//PIN 19
	apu12set(VREF_APU0_GP, APU12_FI, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force -I
	lwait(1 MSEC);
	apu12mv(VREF_APU0_GP, 20, 13.0);													//Measure
	groupgetresults(contact_single_pin, NUM_SITES);				
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);							//Log results
	apu12set(VREF_APU0_GP, APU12_OFF, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Turn off APU

	//PIN 21
	apu12set(NC1_APU7_GP, APU12_FI, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force -I
	lwait(1 MSEC);
	apu12mv(NC1_APU7_GP, 20, 13.0);														//Measure
	groupgetresults(contact_single_pin, NUM_SITES);				
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);							//Log results
	apu12set(NC1_APU7_GP, APU12_OFF, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Turn off APU

	//PIN 23
	apu12set(ROSC_APU5_GP, APU12_FI, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force -I
	lwait(1 MSEC);
	apu12mv(ROSC_APU5_GP, 20, 13.0);													//Measure
	groupgetresults(contact_single_pin, NUM_SITES);				
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);							//Log results
	apu12set(ROSC_APU5_GP, APU12_OFF, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Turn off APU

	//PIN 27
	apu12set(CS_APU9_GP, APU12_FI, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );		// Force -I
	lwait(1 MSEC);
	apu12mv(CS_APU9_GP, 40, 13.0);														//Measure
	groupgetresults(contact_single_pin, NUM_SITES);	
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);							//Log results
	apu12set(CS_APU9_GP, APU12_OFF, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Turn off APU

	CBITGROUPSET(OddsOff);

	CBITGROUPSET(EvensOn);
	lwait(5 MSEC);

	//PIN 2
	apu12set(PWM_APU2_GP, APU12_FI, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force -I
	lwait(1 MSEC);
	apu12mv(PWM_APU2_GP, 20, 13.0);														//Measure
	groupgetresults(contact_single_pin, NUM_SITES);				
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);							//Log results
	apu12set(PWM_APU2_GP, APU12_OFF, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Turn off APU

	//PIN 6
	apu12set(VREG_APU1_GP, APU12_FI, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force -I 
	lwait(1 MSEC);
	apu12mv(VREG_APU1_GP, 20, 13.0);											//Measure
	groupgetresults(contact_single_pin, NUM_SITES);				
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);				//Log results
	apu12set(VREG_APU1_GP, APU12_OFF, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Turn off APU

	//PIN 10
	apu12set(OUTA_APU14_GP, APU12_FI, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force -I
	lwait(1 MSEC);
	apu12mv(OUTA_APU14_GP, 20, 13.0);											//Measure
	groupgetresults(contact_single_pin, NUM_SITES);				
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);				//Log results
	apu12set(OUTA_APU14_GP, APU12_OFF, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Turn off APU

	//PIN 12
	apu12set(CB_APU18_GP, APU12_FI, -0.5, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force -I 
	lwait(1 MSEC);
	apu12mv(CB_APU18_GP, 20, 13.0);											//Measure
	groupgetresults(contact_single_pin, NUM_SITES);				
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);				//Log results
	apu12set(CB_APU18_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force to 0V
	lwait(1 MSEC);
	apu12set(CB_APU18_GP, APU12_OFF, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Turn off APU

	//PIN 14
	apu12set(CC_UNCONNECT_APU19_GP, APU12_FI, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force -I
	lwait(1 MSEC);
	apu12mv(CC_UNCONNECT_APU19_GP, 20, 13.0);											//Measure
	groupgetresults(contact_single_pin, NUM_SITES);				
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);				//Log results
	apu12set(CC_UNCONNECT_APU19_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force to 0V
	lwait(1 MSEC);
	apu12set(CC_UNCONNECT_APU19_GP, APU12_OFF, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Turn off APU

	//PIN 18
	apu12set(SENN_APU13_GP, APU12_FI, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force -I
	lwait(1 MSEC);
	apu12mv(SENN_APU13_GP, 50, 13.0);											//Measure
	groupgetresults(contact_single_pin, NUM_SITES);		
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);				//Log results
	apu12set(SENN_APU13_GP, APU12_OFF, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Turn off APU

	//PIN 20
	apu12set(NC2_APU8_GP, APU12_FI, -0.5, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force -I
	lwait(1 MSEC);
	apu12mv(NC2_APU8_GP, 20, 13.0);											//Measure
	groupgetresults(contact_single_pin, NUM_SITES);				
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);				//Log results
	apu12set(NC2_APU8_GP, APU12_OFF, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Turn off APU

	//PIN 22
	apu12set(NC0_APU6_GP, APU12_FI, -0.5, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force -I
	lwait(1 MSEC);
	apu12mv(NC0_APU6_GP, 20, 13.0);											//Measure
	groupgetresults(contact_single_pin, NUM_SITES);				
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);				//Log results
	apu12set(NC0_APU6_GP, APU12_OFF, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Turn off APU

	//PIN 26
	apu12set(MOSI_OUTA_APU10_GP, APU12_FI, -0.5, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force -I
	lwait(1 MSEC);
	apu12mv(MOSI_OUTA_APU10_GP, 20, 13.0);											//Measure
	groupgetresults(contact_single_pin, NUM_SITES);				
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);				//Log results
	apu12set(MOSI_OUTA_APU10_GP, APU12_OFF, icont, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Turn off APU

	CBITGROUPSET(EvensOff);

	//VBB Pins 7 and 16

	//cbitclose(	CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2);	// PIN 7, Disconnect VBB1 from VBB2. VBB1 is already connected to SPU1
	gprclosek(	GPK7_Connect_SPU_to_VBB1);													// Connect SPU0_GP to VBB1
	lwait(3 MSEC);
	//PIN 7
	sp100set(VBB1_SPU_GP, SP_FI, icont, SP_10V, SP_2MA );									// Force -I
	lwait(1 MSEC);
	sp100mv( VBB1_SPU_GP, SP_MV_1X, SP_MI_1X, 20, 13.0 );
	groupgetresults(contact_single_pin, NUM_SITES);				
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);								//Log results
	sp100set(VBB1_SPU_GP, SP_FV, 0, SP_10V, SP_2MA );
	lwait(1 MSEC);
	sp100set(VBB1_SPU_GP, SP_OFF, 0, SP_10V, SP_2MA );										//Turn off SPU
	lwait(1 MSEC);
	gpropenk(	GPK7_Connect_SPU_to_VBB1);													// Disconnect SPU0_GP from VBB1
	cbitclose(	CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA);				// PIN 7, Disconnect VBB1 from VBB2. VBB1 is already connected to SPU1
	lwait(3 MSEC);
	//PIN 16
	sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_FI, icont, SP_10V, SP_2MA );						// Force -I
	lwait(1 MSEC);
	sp100mv( CX_LSS_VBB2_OUTX_SPU_GP, SP_MV_1X, SP_MI_1X, 20, 13.0 );
	groupgetresults(contact_single_pin, NUM_SITES);				
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);								//Log results
	sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0, SP_10V, SP_2MA );							//Turn off SPU

	cbitopen(	CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA );				// PIN 7, Disconnect VBB1 from VBB2. VBB1 is already connected to SPU1
	//			CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2);	//

	//LSS Pins 8 and 15
	cbitclose(	CBIT_5_SPU_to_LSS1,							//connect SPU3GP to LSS1
				CBIT_37_Disconnect_LSS1_from_LSS_2 );		//disconnect LSS from LSS 2

	cbitclose( CBIT_0_LSS1_and_LSS2_FTG );
	lwait(3 MSEC);
	//PIN 8
	sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_FI, icont, SP_10V, SP_2MA );						// Force -I
	lwait(1 MSEC);
	sp100mv( CX_LSS_VBB2_OUTX_SPU_GP, SP_MV_1X, SP_MI_1X, 20, 13.0 );
	groupgetresults(contact_single_pin, NUM_SITES);				
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);								//Log results
	sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0, SP_10V, SP_2MA );							//Turn off SPU

	cbitopen( CBIT_5_SPU_to_LSS1 );												//disconnect SPU from LSS1
	cbitclose( CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA );	//
	lwait(3 MSEC);
	alarmset( ALARM_KELVIN, OFF );

	//PIN 15
	sp100set(VBB_VREG_SPU_GP, SP_FI, icont, SP_10V, SP_2MA );								// Force -I
	lwait(1 MSEC);
	sp100mv( VBB_VREG_SPU_GP, SP_MV_1X, SP_MI_1X, 20, 13.0 );
	groupgetresults(contact_single_pin, NUM_SITES);				
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);								//Log results
	sp100set(VBB_VREG_SPU_GP, SP_OFF, 0, SP_10V, SP_2MA );									//Turn off SPU	

	alarmset( ALARM_KELVIN, ON );

	cbitopen(	CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA,
				CBIT_37_Disconnect_LSS1_from_LSS_2 );	
	cbitopen( CBIT_0_LSS1_and_LSS2_FTG );

	//Unconnected pin check
	cbitclose(	CBIT_38_Connect_APU_to_Unconnected_Pins_to_check_for_shorts );
	lwait(1 MSEC);
	
	//PINS 4, 24, 25, and 28
	apu12set(CC_UNCONNECT_APU19_GP, APU12_FV, 1.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force -I
	lwait(1 MSEC);
	apu12mi(CC_UNCONNECT_APU19_GP, APU12_MI_1X, 20, 13.0 );										//Measure
	groupgetresults(contact_single_pin, NUM_SITES);				
	FOR_EACH_SITE(site)
	{
		contact_single_pin[site].value = 1.0 / contact_single_pin[site].value;					//Calculate the resistance. Should be about 40K Ohms
	}
	msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);				//Log results
	apu12set(CC_UNCONNECT_APU19_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	//Turn off APU
	
	cbitopen(	CBIT_38_Connect_APU_to_Unconnected_Pins_to_check_for_shorts );
	lwait(1 MSEC);

	if fastBin() return msSiteStat(MS_ALL);

	FIMV_test_time = ltime(0);

	if(GetUserSwitch( CHARACTERIZATION ))
	{

		//
		//     _____            _   _             _ _             ________      __  __  __ _____     ________      ________ _   _ 
		//    / ____|          | | (_)           (_) |           |  ____\ \    / / |  \/  |_   _|   |  ____\ \    / /  ____| \ | |
		//   | |     ___  _ __ | |_ _ _ __  _   _ _| |_ _   _    | |__   \ \  / /  | \  / | | |     | |__   \ \  / /| |__  |  \| |
		//   | |    / _ \| '_ \| __| | '_ \| | | | | __| | | |   |  __|   \ \/ /   | |\/| | | |     |  __|   \ \/ / |  __| | . ` |
		//   | |___| (_) | | | | |_| | | | | |_| | | |_| |_| |_  | |       \  /    | |  | |_| |_ _  | |____   \  /  | |____| |\  |
		//    \_____\___/|_| |_|\__|_|_| |_|\__,_|_|\__|\__, ( ) |_|        \/     |_|  |_|_____( ) |______|   \/   |______|_| \_|
		//                                               __/ |/                                 |/                                
		//                                              |___/                                                                     
		//
		// Now force -0.2V on all EVEN pins, measure leakage currents.
		//
		mark(0);

		CBITGROUPSET(OddsOn);
		CBITGROUPSET(EvensOn);
		lwait(5 MSEC);


		apu12set(CONTACT_ODD_APU, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );		// Force ODD pins to 0V
		//sp100set(VBB1_SPU_GP, SP_FV, vcont, SP_10V, SP_2MA );										
		//sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_FV, vcont, SP_10V, SP_2MA );	

		apu12set(CONTACT_EVEN_APU, APU12_FV, vcont, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );		// Force EVEN pins to -0.2V
		//sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_FV, 0.0, SP_10V, SP_2MA );

		lwait(5 MSEC);

		apu12mi(CONTACT_EVEN_APU, APU12_MI_1X, 40, 13.0 );
		groupgetresults(contact_group_even_fvmi_neg, NUM_SITES*9);
		msScaleDataAll(1000, contact_group_even_fvmi_neg, NUM_SITES*9);

		for ( Idx = 0; Idx < 9; Idx++ )
		{
			msLogResultAll( DSIndex++, contact_group_even_fvmi_neg, NUM_SITES*9, Idx, 9);
		}

		if fastBin() return msSiteStat(MS_ALL);

	// Now force 0.2V on all EVEN pins, measure leakage currents. All ODD pins get forced to 0V
	//
		apu12set(CONTACT_EVEN_APU, APU12_FV, -1*vcont, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );	// Force ODD pins to 0.2V
		//sp100set(VBB1_SPU_GP, SP_FV, -1*vcont, SP_10V, SP_2MA );										
		lwait(5 MSEC);

		apu12mi(CONTACT_EVEN_APU, APU12_MI_1X, 40, 13.0 );
		groupgetresults(contact_group_even_fvmi_pos, NUM_SITES*9);
		msScaleDataAll(1000, contact_group_even_fvmi_pos, NUM_SITES*9);

		//log results
		for ( Idx = 0; Idx < 9; Idx++ )
		{
			msLogResultAll( DSIndex++, contact_group_even_fvmi_pos, NUM_SITES*9, Idx, 9);
		}

		if fastBin() return msSiteStat(MS_ALL);

	// Cleanup
		apu12set(CONTACT_ODD_APU, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
		apu12set(CONTACT_EVEN_APU, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );		// Force EVEN pins to 0V

		//
		//
		//     _____            _   _             _ _             ________      __  __  __ _____      ____  _____  _____  
		//    / ____|          | | (_)           (_) |           |  ____\ \    / / |  \/  |_   _|    / __ \|  __ \|  __ \ 
		//   | |     ___  _ __ | |_ _ _ __  _   _ _| |_ _   _    | |__   \ \  / /  | \  / | | |     | |  | | |  | | |  | |
		//   | |    / _ \| '_ \| __| | '_ \| | | | | __| | | |   |  __|   \ \/ /   | |\/| | | |     | |  | | |  | | |  | |
		//   | |___| (_) | | | | |_| | | | | |_| | | |_| |_| |_  | |       \  /    | |  | |_| |_ _  | |__| | |__| | |__| |
		//    \_____\___/|_| |_|\__|_|_| |_|\__,_|_|\__|\__, ( ) |_|        \/     |_|  |_|_____( )  \____/|_____/|_____/ 
		//                                               __/ |/                                 |/                        
		//                                              |___/                                                             

		// Now force -0.2V on all ODD pins, measure leakage currents. All EVEN pins get forced to 0V
		// Sx also gets forced to 0V no matter if ODD or EVEN
		//
		apu12set(CONTACT_EVEN_APU, APU12_FV, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );		// Force EVEN pins to 0V
		apu12set(CONTACT_ODD_APU, APU12_FV, vcont, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );		// Force ODD pins to -0.2V
		lwait(5 MSEC);

		apu12mi(CONTACT_ODD_APU, APU12_MI_1X, 40, 13.0 );
		groupgetresults(contact_group_odd_fvmi_neg, NUM_SITES*10);
		msScaleDataAll(1000, contact_group_odd_fvmi_neg, NUM_SITES*10);
		//log results
		for ( Idx = 0; Idx < 10; Idx++ )
		{
			msLogResultAll( DSIndex++, contact_group_odd_fvmi_neg, NUM_SITES*10, Idx, 10);
		}
		if fastBin() return msSiteStat(MS_ALL);

	//
	// Now force 0.2V on all ODD pins, measure leakage currents. All EVEN pins get forced to 0V
	//
		apu12set(CONTACT_ODD_APU, APU12_FV, -1*vcont, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );	// Force EVEN pins to 0V
		lwait(5 MSEC);

		apu12mi(CONTACT_ODD_APU, APU12_MI_1X, 40, 13.0 );
		groupgetresults(contact_group_odd_fvmi_pos, NUM_SITES*10);
		msScaleDataAll(1000, contact_group_odd_fvmi_pos, NUM_SITES*10);
		//log results
		for ( Idx = 0; Idx < 10; Idx++ )
		{
			msLogResultAll( DSIndex++, contact_group_odd_fvmi_pos, NUM_SITES*10, Idx, 10);
		}
		if fastBin() return msSiteStat(MS_ALL);

	// Cleanup
		apu12set(CONTACT_EVEN_APU, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );
		apu12set(CONTACT_ODD_APU, APU12_OFF, 0.0, APU12_3p6V, APU12_10MA, APU12_PIN_TO_VI );

		CBITGROUPSET(OddsOff);
		CBITGROUPSET(EvensOff);

	//VBB (Pins 7 and 16 )

		//VBB Pins 7 and 16

		cbitclose(	//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	// PIN 7, Disconnect VBB1 from VBB2. VBB1 is already connected to SPU1
					CBIT_5_SPU_to_LSS1 );
		gprclosek(	GPK7_Connect_SPU_to_VBB1);													// Connect SPU0_GP to VBB1

		//PIN 7
		sp100set(VBB1_SPU_GP, SP_FV, vcont, SP_10V, SP_2MA );									// Force -0.2V
		apu12set(VREG_APU1_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );			// Set the neigboring pin to 0V
		sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_FV, 0.0, SP_10V, SP_2MA );							// Set the neigboring pin to 0V
		lwait(5 MSEC);
		sp100mi( VBB1_SPU_GP, SP_MV_1X, SP_MI_1X, 40, 13.0 );
		groupgetresults(contact_single_pin, NUM_SITES);		
		msScaleDataAll( 1000, contact_single_pin, NUM_SITES);		
		msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);								//Log results

		sp100set(VBB1_SPU_GP, SP_FV, -1*vcont, SP_10V, SP_2MA );								// Force 0.2V
		lwait(5 MSEC);
		sp100mi( VBB1_SPU_GP, SP_MV_1X, SP_MI_1X, 40, 13.0 );
		groupgetresults(contact_single_pin, NUM_SITES);				
		msScaleDataAll( 1000, contact_single_pin, NUM_SITES);
		msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);								//Log results

		sp100set(VBB1_SPU_GP, SP_OFF, 0, SP_10V, SP_2MA );										//Turn off SPU
		apu12set(VREG_APU1_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );		// Turn off the neighboring pin
		sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0.0, SP_10V, SP_2MA );						// Turn off the neighboring pin

		//PIN 16
		cbitopen( CBIT_5_SPU_to_LSS1);
		cbitclose(	CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
					CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,
					CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA );
		sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_FV, vcont, SP_10V, SP_2MA );						// Force -0.2V on VBB pin 16
		apu12set(SENP_OUTC_APU12_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force 0V on adjascent pins
		sp100set(VBB_VREG_SPU_GP, SP_FV, 0.0, SP_10V, SP_2MA );									// Force 0V on adjascent pins
		lwait(100 MSEC);		// Need this wait due to cap on pin
		sp100mi( CX_LSS_VBB2_OUTX_SPU_GP, SP_MV_1X, SP_MI_1X, 40, 13.0 );
		groupgetresults(contact_single_pin, NUM_SITES);				
		msScaleDataAll( 1000, contact_single_pin, NUM_SITES);
		msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);	

		sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_FV, -1*vcont, SP_10V, SP_2MA );					// Force 0.2V on VBB pin 16
		lwait(100 MSEC);		// Need this wait due to cap on pin
		sp100mi( CX_LSS_VBB2_OUTX_SPU_GP, SP_MV_1X, SP_MI_1X, 40, 13.0 );
		groupgetresults(contact_single_pin, NUM_SITES);				
		msScaleDataAll( 1000, contact_single_pin, NUM_SITES);
		msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);	

								//Log results
		apu12set(SENP_OUTC_APU12_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force -I on adjascent pins
		sp100set(VBB_VREG_SPU_GP, SP_OFF, 0.0, SP_10V, SP_2MA );								// Force -I on adjascent pins
		sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0, SP_10V, SP_2MA );							//Turn off SPU

		cbitopen(	CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
					CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,
					CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA );

		//LSS Pins 8 and 15
		cbitclose(	CBIT_0_LSS1_and_LSS2_FTG,					//Disconnect LSS from GND
					CBIT_5_SPU_to_LSS1,							//connect SPU3GP to LSS1
					CBIT_37_Disconnect_LSS1_from_LSS_2, 		//disconnect LSS1 from LSS 2
					CBIT_34_Connect_APUs_to_CA_CB_and_CC );

		//PIN 8
		sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_FV, vcont, SP_10V, SP_2MA );					// Force -0.2V on LSS1
		sp100set(VBB1_SPU_GP, SP_FV, 0.0, SP_10V, SP_2MA );									// Force 0V on VBB
		apu12set(CA_APU17_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );		// Force 0V on CA
		lwait(5 MSEC);
		sp100mi( CX_LSS_VBB2_OUTX_SPU_GP, SP_MV_1X, SP_MI_1X, 20, 13.0 );
		groupgetresults(contact_single_pin, NUM_SITES);				
		msScaleDataAll( 1000, contact_single_pin, NUM_SITES);
		msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);							//Log results

		sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_FV, -1*vcont, SP_10V, SP_2MA );				// Force 0.2V on LSS1
		lwait(5 MSEC);
		sp100mi( CX_LSS_VBB2_OUTX_SPU_GP, SP_MV_1X, SP_MI_1X, 20, 13.0 );
		groupgetresults(contact_single_pin, NUM_SITES);				
		msScaleDataAll( 1000, contact_single_pin, NUM_SITES);
		msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);							//Log results

		apu12set(CA_APU17_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );		
		sp100set(VBB1_SPU_GP, SP_OFF, 0.0, SP_10V, SP_2MA );							// Turn off SPU
		sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0, SP_10V, SP_2MA );					//Turn off SPU

		cbitopen( CBIT_5_SPU_to_LSS1 );												//disconnect SPU from LSS1
		cbitclose( CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA );	//

		//PIN 15
		sp100set(VBB_VREG_SPU_GP, SP_FV, vcont, SP_10V, SP_2MA );	
		apu12set(CC_UNCONNECT_APU19_GP, APU12_FV, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// Force 0V on CA
		sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_FV, 0.0, SP_10V, SP_2MA );								// Force 0V on VBB2
		lwait(5 MSEC);
		sp100mi( VBB_VREG_SPU_GP, SP_MV_1X, SP_MI_1X, 20, 13.0 );
		groupgetresults(contact_single_pin, NUM_SITES);				
		msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);								//Log results

		sp100set(VBB_VREG_SPU_GP, SP_FV, -1*vcont, SP_10V, SP_2MA );
		lwait(5 MSEC);
		sp100mi( VBB_VREG_SPU_GP, SP_MV_1X, SP_MI_1X, 20, 13.0 );
		groupgetresults(contact_single_pin, NUM_SITES);	
				
		apu12set(CC_UNCONNECT_APU19_GP, APU12_OFF, 0.0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );	// 
		sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0.0, SP_10V, SP_2MA );							// 
		sp100set(VBB_VREG_SPU_GP, SP_OFF, 0, SP_10V, SP_2MA );										//Turn off SPU	
		msLogResultAll( DSIndex++, contact_single_pin, NUM_SITES);									//Log results

		FVMI_test_time = ltime(0);

		cbitopen(	CBIT_0_LSS1_and_LSS2_FTG,					//Disconnect LSS from GND
					CBIT_34_Connect_APUs_to_CA_CB_and_CC,
					CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,
					CBIT_37_Disconnect_LSS1_from_LSS_2,
					CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA );

		gpropenk(	GPK7_Connect_SPU_to_VBB1);

		FOR_EACH_SITE(site)
		{
			msLogResult( site, DSIndex, FIMV_test_time/1000);  //log test time for FIVM
			msLogResult( site, DSIndex+1, FVMI_test_time/1000);  //log test time for FVMI
		}

		DSIndex+=2;
		SetSubTestNumber( SubTestNmbr[DSIndex] );

	}
	else
	{

		DSIndex+=48;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}

	CPP_TT_LOGGING(1, 0, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation.

	if(!Post_Cont)
		Post_Cont = true;

    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC


// OJO This code is to compare the pre- and post-test Continuity measurements
int	Datalog_contact_tests( int &DSIndex, CONTACT_LEAK_STRUCT results_data_struct[], CONTACT_FUNC_SWITCHES test_flow )
{
	int			site,
				pass_fail_flag[NUM_SITES] = {0, 0, 0, 0};



	if( test_flow.FI_test_EN )
	{
		FOR_EACH_SITE( site )
		{
			//// OS_pre_CP2_1_FI
			//msLogResult( site, DSIndex, results_data_struct[site].CP2.FI_results );
			//// OS_pre_VBB_2_FI
			//msLogResult( site, DSIndex+1, results_data_struct[site].VBB.FI_results );
			//// OS_pre_CP3_3_FI
			//msLogResult( site, DSIndex+2, results_data_struct[site].CP3.FI_results );
			//// OS_pre_CP1_4_FI
			//msLogResult( site, DSIndex+3, results_data_struct[site].CP1.FI_results );
			//// OS_pre_CSM_5_FI
			//msLogResult( site, DSIndex+4, results_data_struct[site].CSM.FI_results );
			//// OS_pre_CSP_6_FI
			//msLogResult( site, DSIndex+5, results_data_struct[site].CSP.FI_results );
			//// OS_pre_CSN_7_FI
			//msLogResult( site, DSIndex+6, results_data_struct[site].CSN.FI_results );
			//// OS_pre_SCK_8_FI
			//msLogResult( site, DSIndex+7, results_data_struct[site].SCK.FI_results );
			//// OS_pre_MOSI_9_FI
			//msLogResult( site, DSIndex+8, results_data_struct[site].MOSI.FI_results );
			//// OS_pre_MISO_10_FI
			//msLogResult( site, DSIndex+9, results_data_struct[site].MISO.FI_results );
			//// OS_pre_DIAG_11_FI
			//msLogResult( site, DSIndex+10, results_data_struct[site].DIAG.FI_results );
			//// OS_pre_SWOUT_12_FI
			//msLogResult( site, DSIndex+11, results_data_struct[site].SWOUT.FI_results );
			//// OS_pre_SWIN_13_FI
			//msLogResult( site, DSIndex+12, results_data_struct[site].SWIN.FI_results );
			//// OS_pre_LSS_15_FI
			//msLogResult( site, DSIndex+13, results_data_struct[site].LSS.FI_results );
			//// OS_pre_SW_16_FI
			//msLogResult( site, DSIndex+14, results_data_struct[site].SW.FI_results );
			//// OS_pre_GW_17_FI
			//msLogResult( site, DSIndex+15, results_data_struct[site].GW.FI_results );
			//// OS_pre_SV_18_FI
			//msLogResult( site, DSIndex+16, results_data_struct[site].SV.FI_results );
			//// OS_pre_GV_19_FI
			//msLogResult( site, DSIndex+17, results_data_struct[site].GV.FI_results );
			//// OS_pre_SU_20_FI
			//msLogResult( site, DSIndex+18, results_data_struct[site].SU.FI_results );
			//// OS_pre_GU_21_FI
			//msLogResult( site, DSIndex+19, results_data_struct[site].GU.FI_results );
			//// OS_pre_VBRG_22_FI
			//msLogResult( site, DSIndex+20, results_data_struct[site].VBRG.FI_results );
			//// OS_pre_SBRG_23_FI
			//msLogResult( site, DSIndex+21, results_data_struct[site].SBRG.FI_results );
			//// OS_pre_GBRG_24_FI
			//msLogResult( site, DSIndex+22, results_data_struct[site].GBRG.FI_results );
			//// OS_pre_GREV_25_FI
			//msLogResult( site, DSIndex+23, results_data_struct[site].GREV.FI_results );
			//// OS_pre_SREV_26_FI
			//msLogResult( site, DSIndex+24, results_data_struct[site].SREV.FI_results );
			//// OS_pre_VCP_27_FI
			//msLogResult( site, DSIndex+25, results_data_struct[site].VCP.FI_results );
			//// OS_pre_CP4_28_FI
			//msLogResult( site, DSIndex+26, results_data_struct[site].CP4.FI_results );

			// OS_pre_CP2_1_FI
			DLog_results_no_bin( DSIndex, site, results_data_struct[site].CP2.FI_results, pass_fail_flag );
			// OS_pre_VBB_2_FI
			DLog_results_no_bin( DSIndex+1, site, results_data_struct[site].VBB.FI_results, pass_fail_flag );
			// OS_pre_CP3_3_FI
			DLog_results_no_bin( DSIndex+2, site, results_data_struct[site].CP3.FI_results, pass_fail_flag );
			// OS_pre_CP1_4_FI
			DLog_results_no_bin( DSIndex+3, site,  results_data_struct[site].CP1.FI_results , pass_fail_flag );
			// OS_pre_CSM_5_FI
			DLog_results_no_bin( DSIndex+4, site, results_data_struct[site].CSM.FI_results, pass_fail_flag );
			// OS_pre_CSP_6_FI
			DLog_results_no_bin( DSIndex+5, site, results_data_struct[site].CSP.FI_results, pass_fail_flag );
			// OS_pre_CSN_7_FI
			DLog_results_no_bin( DSIndex+6, site, results_data_struct[site].CSN.FI_results, pass_fail_flag );
			// OS_pre_SCK_8_FI
			DLog_results_no_bin( DSIndex+7, site, results_data_struct[site].SCK.FI_results, pass_fail_flag );
			// OS_pre_MOSI_9_FI
			DLog_results_no_bin( DSIndex+8, site, results_data_struct[site].MOSI.FI_results, pass_fail_flag );
			// OS_pre_MISO_10_FI
			DLog_results_no_bin( DSIndex+9, site, results_data_struct[site].MISO.FI_results, pass_fail_flag );
			// OS_pre_DIAG_11_FI
			DLog_results_no_bin( DSIndex+10, site, results_data_struct[site].DIAG.FI_results, pass_fail_flag );
			// OS_pre_SWOUT_12_FI
			DLog_results_no_bin( DSIndex+11, site, results_data_struct[site].SWOUT.FI_results, pass_fail_flag );
			// OS_pre_SWIN_13_FI
			DLog_results_no_bin( DSIndex+12, site, results_data_struct[site].SWIN.FI_results, pass_fail_flag );
			// OS_pre_LSS_15_FI
			DLog_results_no_bin( DSIndex+13, site, results_data_struct[site].LSS.FI_results, pass_fail_flag );
			// OS_pre_SW_16_FI
			DLog_results_no_bin( DSIndex+14, site, results_data_struct[site].nFLT.FI_results, pass_fail_flag );
			// OS_pre_GW_17_FI
			DLog_results_no_bin( DSIndex+15, site, results_data_struct[site].GW.FI_results, pass_fail_flag );
			// OS_pre_SV_18_FI
			DLog_results_no_bin( DSIndex+16, site, results_data_struct[site].SV.FI_results, pass_fail_flag );
			// OS_pre_GV_19_FI
			DLog_results_no_bin( DSIndex+17, site, results_data_struct[site].GV.FI_results, pass_fail_flag );
			// OS_pre_SU_20_FI
			DLog_results_no_bin( DSIndex+18, site, results_data_struct[site].SU.FI_results, pass_fail_flag );
			// OS_pre_GU_21_FI
			DLog_results_no_bin( DSIndex+19, site, results_data_struct[site].GU.FI_results, pass_fail_flag );
			// OS_pre_VBRG_22_FI
			DLog_results_no_bin( DSIndex+20, site, results_data_struct[site].VBRG.FI_results, pass_fail_flag );
			// OS_pre_SBRG_23_FI
			DLog_results_no_bin( DSIndex+21, site, results_data_struct[site].SBRG.FI_results, pass_fail_flag );
			// OS_pre_GBRG_24_FI
			DLog_results_no_bin( DSIndex+22, site, results_data_struct[site].GBRG.FI_results, pass_fail_flag );
			// OS_pre_GREV_25_FI
			DLog_results_no_bin( DSIndex+23, site, results_data_struct[site].GREV.FI_results, pass_fail_flag );
			// OS_pre_SREV_26_FI
			DLog_results_no_bin( DSIndex+24, site, results_data_struct[site].SREV.FI_results, pass_fail_flag );
			// OS_pre_VCP_27_FI
			DLog_results_no_bin( DSIndex+25, site, results_data_struct[site].VCP.FI_results, pass_fail_flag );
			// OS_pre_CP4_28_FI
			DLog_results_no_bin( DSIndex+26, site, results_data_struct[site].CP4.FI_results, pass_fail_flag );
		
			// OS_pre_num_fails_FIMV
			msLogResult( site, DSIndex+27, pass_fail_flag[site] );

		}
		DSIndex+=28;
		SetSubTestNumber( SubTestNmbr[DSIndex] );

		if( !Post_Cont )
		{
			// OS_pre_EPAD
			FOR_EACH_SITE( site )
				msLogResult( site, DSIndex, results_data_struct[site].EPAD);
			SetSubTestNumber( SubTestNmbr[++DSIndex] );
		}
	}

	if( test_flow.FV_neg_test_EN )
	{
		FOR_EACH_SITE( site )
		{
			// OS_pre_CP2_1_FI
			msLogResult( site, DSIndex, results_data_struct[site].CP2.FV_neg_results );
			// OS_pre_VBB_2_FI
			msLogResult( site, DSIndex+1, results_data_struct[site].VBB.FV_neg_results );
			// OS_pre_CP3_3_FI
			msLogResult( site, DSIndex+2, results_data_struct[site].CP3.FV_neg_results );
			// OS_pre_CP1_4_FI
			msLogResult( site, DSIndex+3, results_data_struct[site].CP1.FV_neg_results );
			// OS_pre_CSM_5_FI
			msLogResult( site, DSIndex+4, results_data_struct[site].CSM.FV_neg_results );
			// OS_pre_CSP_6_FI
			msLogResult( site, DSIndex+5, results_data_struct[site].CSP.FV_neg_results );
			// OS_pre_CSN_7_FI
			msLogResult( site, DSIndex+6, results_data_struct[site].CSN.FV_neg_results );
			// OS_pre_SCK_8_FI
			msLogResult( site, DSIndex+7, results_data_struct[site].SCK.FV_neg_results );
			// OS_pre_MOSI_9_FI
			msLogResult( site, DSIndex+8, results_data_struct[site].MOSI.FV_neg_results );
			// OS_pre_MISO_10_FI
			msLogResult( site, DSIndex+9, results_data_struct[site].MISO.FV_neg_results );
			// OS_pre_DIAG_11_FI
			msLogResult( site, DSIndex+10, results_data_struct[site].DIAG.FV_neg_results );
			// OS_pre_SWOUT_12_FI
			msLogResult( site, DSIndex+11, results_data_struct[site].SWOUT.FV_neg_results );
			// OS_pre_SWIN_13_FI 
			msLogResult( site, DSIndex+12, results_data_struct[site].SWIN.FV_neg_results );
			// OS_pre_LSS_15_FI
			msLogResult( site, DSIndex+13, results_data_struct[site].LSS.FV_neg_results );
			// OS_pre_SW_16_FI
			msLogResult( site, DSIndex+14, results_data_struct[site].nFLT.FV_neg_results );
			// OS_pre_GW_17_FI
			msLogResult( site, DSIndex+15, results_data_struct[site].GW.FV_neg_results );
			// OS_pre_SV_18_FI
			msLogResult( site, DSIndex+16, results_data_struct[site].SV.FV_neg_results );
			// OS_pre_GV_19_FI
			msLogResult( site, DSIndex+17, results_data_struct[site].GV.FV_neg_results );
			// OS_pre_SU_20_FI
			msLogResult( site, DSIndex+18, results_data_struct[site].SU.FV_neg_results );
			// OS_pre_GU_21_FI
			msLogResult( site, DSIndex+19, results_data_struct[site].GU.FV_neg_results );
			// OS_pre_VBRG_22_FI
			msLogResult( site, DSIndex+20, results_data_struct[site].VBRG.FV_neg_results );
			// OS_pre_SBRG_23_FI
			msLogResult( site, DSIndex+21, results_data_struct[site].SBRG.FV_neg_results );
			// OS_pre_GBRG_24_FI
			msLogResult( site, DSIndex+22, results_data_struct[site].GBRG.FV_neg_results );
			// OS_pre_GREV_25_FI
			msLogResult( site, DSIndex+23, results_data_struct[site].GREV.FV_neg_results );
			// OS_pre_SREV_26_FI
			msLogResult( site, DSIndex+24, results_data_struct[site].SREV.FV_neg_results );
			// OS_pre_VCP_27_FI
			msLogResult( site, DSIndex+25, results_data_struct[site].VCP.FV_neg_results );
			// OS_pre_CP4_28_FI
			msLogResult( site, DSIndex+26, results_data_struct[site].CP4.FV_neg_results );
		}
		DSIndex+=27;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
	}
	return SUCCESS;
}

int	DLog_results_no_bin( int DSIdx, int site, double result, int pass_fail[] )
{
	if( msLogData( site, DLogDesc[DSIdx], DFormat[DSIdx], LimitLo[DSIdx], LimitHi[DSIdx], result, Units[DSIdx] ) !=0 )
		pass_fail[site]++;

	return SUCCESS;

}

int	CBITGROUPSET( CBITCONTACTGROUP group)
{
	if(group == OddsOn)
	{
																							// This is based off of site 1
	cbitclose(	CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF,							// PIN 1, Connect nFLT to APU4
				CBIT_15_Connect_APU_to_FG_and_disconnect_FGBUF,								// PIN 3, Connect FG to APU3
				//PIN 5 is SGND																// PIN 5, SGND
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	// PIN 7, Disconnect VBB1 from VBB2. VBB1 is already connected to SPU1
				CBIT_34_Connect_APUs_to_CA_CB_and_CC,										// PIN 9, Connect CA to APU17
				CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,					// PIN 11, and PIN 13 Connect OUTA,OUTB, and OUTC to APUs. OUTB will connect to APU15 below
				//Pin 13																	// Pin 13, Will be connected to an APU16 by the GPK below
				//CBIT_0_LSS1_and_LSS2_FTG,													// PIN 15, Disconnect LSS2 from GND
				//CBIT_37_Disconnect_LSS1_from_LSS_2,											// PIN 15, Disconnect LSS2 from LSS1
				//CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA,				// PIN 15, Connect LSS2 to SPU2
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,	// PIN 17, Connect SENP to APU12
				CBIT_62_Connect_APU_to_SENN_and_APU_to_SENP,								// PIN 17, Connect SENP to APU12
				//VREF is connected to an APU by default									// PIN 19, VREF
				//NC1 is connected to an APU by default										// PIN 21, NC1
				CBIT_18_Connect_APU_to_ROSC_and_disconnect_DPIN,							// PIN 23, Connect ROSC to APU5
				//Unconnected pins will be tested later										// PINS 4, 24, 25 and 28, UC Connect to APU19
				CBIT_25_Connect_APU_to_CS_and_disconnect_DPIN );							// PIN 27, Connect CS to APU9

	gprclosek(	GPK5_Connect_APU_to_OUTB,													// Connect OUTB to APU15
				GPK6_Connect_APU_to_OUTC);													// Connect OUTC to APU16	
	}

	if(group == EvensOn)
	{
																								// This is based off of site 1
		cbitclose(	CBIT_41_Connect_APU_to_PWM,													// PIN 2, Connect PWM to APU2
					//PIN 4 is Unconnected														// PIN 4, UNCONNECTED
					//PIN 6 is by default connected to an APU									// PIN 6, Connected to APU1
					//CBIT_5_SPU_to_LSS1,															// PIN 8, Connect SPU3 to LSS1
					//CBIT_37_Disconnect_LSS1_from_LSS_2,											// PIN 8, Disconnect LSS1 from LSS2
					CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,					// PIN 10, Disconnect OUTA from buffer. The GPK below connects OUTA APU14
					CBIT_34_Connect_APUs_to_CA_CB_and_CC,										// PIN 12, Connect CB to APU18
					//PIN 14 is connected to an APU from the CBIT above							// PIN 14, Connect CC to APU19
					//CBIT_52_Connect_APU_to_VBB2_and_QMS_to_LSS2_and_APU_to_OUTB,				// PIN 16, Connect VBB2 to APU23
					//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	// PIN 16, Disconnect VBB1 from VBB2
					CBIT_62_Connect_APU_to_SENN_and_APU_to_SENP,								// PIN 18, Connect SENN to APU13
					CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,	// PIN 18, Disconnect SENN from DPIN
					//NC2 is by default connected to APU8										// PIN 20, Connect NC2 to APU8
					//NC0 is by default connected to APU6										// PIN 22, Connect NC0 to APU6
					//PIN 24 is Unconnected														// PIN 24, will test later
					CBIT_26_Connect_APU_to_MOSI_and_disconnect_DPIN);							// PIN 26, Connect MOSI to APU10
					//PIN 28 is Unconnected														// Pin 28, will test later

		gprclosek(	GPK4_Connect_APU_to_OUTA );													// Connect OUTA to APU14
	}

	if(group == OddsOff) //turn off resources and disconnect them
	{
		//PIN 1
		apu12set(nFLT_APU4_GP, APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		//PIN 3
		apu12set(FG_APU3_GP, APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		//PIN 9
		apu12set(CA_APU17_GP, APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		//PIN 11
		apu12set(OUTB_APU15_GP, APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		//PIN 13
		apu12set(OUTC_APU16_GP, APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		//PIN 17
		apu12set(SENP_OUTC_APU12_GP, APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		//PIN 19
		apu12set(VREF_APU0_GP, APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		//PIN 21
		apu12set(NC1_APU7_GP, APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		//PIN 23
		apu12set(ROSC_APU5_GP, APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		//PIN 27
		apu12set(CS_APU9_GP, APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		lwait(1 MSEC);

		cbitopen(	CBIT_16_Connect_APU_to_nFLT_and_disconnect_nFLTBUF,							// PIN 1, Disconnect nFLT to APU4
					CBIT_15_Connect_APU_to_FG_and_disconnect_FGBUF,								// PIN 3, Disconnect FG to APU3
					//PIN 5 is SGND																// PIN 5, SGND
					//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	// PIN 7, Connect VBB1 to VBB2
					CBIT_34_Connect_APUs_to_CA_CB_and_CC,										// PIN 9, Disconnect CA to APU17
					CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,					// PIN 11, and PIN 13 Disconnect OUTA,OUTB, and OUTC from APUs
					//Pin 13																	// Pin 13, Will be connected to an APU16 by the GPK below
					//CBIT_0_LSS1_and_LSS2_FTG,													// PIN 15, Connect LSS2 to GND
					//CBIT_37_Disconnect_LSS1_from_LSS_2,											// PIN 15, Connect LSS2 to LSS1
					//CBIT_51_Connect_SPU_to_VBB2_and_SPU_to_LSS2_and_APU_to_OUTA,				// PIN 15, Disconnect LSS2 from SPU2
					CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,	// PIN 17, Disconnect SENP from APU12
					CBIT_62_Connect_APU_to_SENN_and_APU_to_SENP,								// PIN 17, Connect SENP to APU12
					//VREF is connected to an APU by default									// PIN 19, VREF
					//NC1 is connected to an APU by default										// PIN 21, NC1
					CBIT_18_Connect_APU_to_ROSC_and_disconnect_DPIN,							// PIN 23, Disconnect ROSC from APU5
					//Unconnected pins will be tested later										// PINS 4, 24, 25 and 28, UC Disconnect from APU19
					CBIT_25_Connect_APU_to_CS_and_disconnect_DPIN );							// PIN 27, Disconnect CS from APU9

		gpropenk(	GPK5_Connect_APU_to_OUTB,													// Connect OUTB to APU15
					GPK6_Connect_APU_to_OUTC);													// Connect OUTC to APU16	
	}
	if(group == EvensOff)
	{

		//PIN 2
		apu12set(nFLT_APU4_GP, APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		//PIN 6
		apu12set(FG_APU3_GP, APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		//PIN 10
		//sp100set(VBB1_SPU_GP, SP_OFF, 0, SP_10V, SP_2MA );
		//PIN 12
		apu12set(CA_APU17_GP, APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		//PIN 14
		apu12set(OUTB_APU15_GP, APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		//PIN 18
		apu12set(OUTC_APU16_GP, APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		//PIN 20
		//sp100set(CX_LSS_VBB2_OUTX_SPU_GP, SP_OFF, 0, SP_10V, SP_2MA );
		//PIN 22
		apu12set(SENP_OUTC_APU12_GP, APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );
		//PIN 26
		apu12set(VREF_APU0_GP, APU12_OFF, 0, APU12_10V, APU12_10MA, APU12_PIN_TO_VI );

		cbitopen(	CBIT_41_Connect_APU_to_PWM,													// PIN 2, Disconnect PWM from APU2
					//PIN 4 is Unconnected														// PIN 4, UNCONNECTED
					//PIN 6 is by default connected to an APU									// PIN 6, Connected to APU1
					//CBIT_5_SPU_to_LSS1,														// PIN 8, Disconnect SPU3 from LSS1
					//CBIT_37_Disconnect_LSS1_from_LSS_2,										// PIN 8, Connect LSS1 to LSS2
					CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,					// PIN 10, Connect OUTA to buffer
					CBIT_34_Connect_APUs_to_CA_CB_and_CC,										// PIN 12, Disconnect CB from APU18
					//PIN 14 is connected to an APU from the CBIT above							// PIN 14, Disconnect CC from APU19
					//CBIT_52_Connect_APU_to_VBB2_and_QMS_to_LSS2_and_APU_to_OUTB,				// PIN 16, Disconnect VBB2 from APU23
					//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	// PIN 16, Connect VBB1 to VBB2
					CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,	// PIN 18, Connect SENN to DPIN
					CBIT_62_Connect_APU_to_SENN_and_APU_to_SENP,								// PIN 18, Disconnect SENN from APU13
					//NC2 is by default connected to APU8										// PIN 20, Disconnect NC2 from APU8
					//NC0 is by default connected to APU6										// PIN 22, Disconnect NC0 from APU6
					//PIN 24 is Unconnected														// PIN 24, will test later
					CBIT_26_Connect_APU_to_MOSI_and_disconnect_DPIN);							// PIN 26, Disconnect MOSI from APU10
					//PIN 28 is Unconnected														// Pin 28, will test later

		gpropenk(	GPK4_Connect_APU_to_OUTA );													// Disconnect OUTA from APU14
	}

	if(group == ALL_OFF)
	{
																								// Turn off all resources
		cbitopen(0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15);
		cbitopen(16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31);
		cbitopen(32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47);
		cbitopen(48,49,50,51,52,53,54,55,56,57,58,59,60,61,62);
		gpropenk(1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32);
		gpropenm(1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32);
	}

	return SUCCESS;
}