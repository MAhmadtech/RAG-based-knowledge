#include	"includes.h"

/*==========================================================================
FUNCTION:		Setup_DSS()

DESCRIPTION		Load all DSS vectors and initialize DSS formats.

===========================================================================*/
void Setup_DSS()
{

	dssload("NUL");								// Clear any previous vector files

	if ( dssload( GetTestMainVariable(VEC_FILE) ) )
	{	
		etsMessageBox("Could Not Initialize Vector File !!", MB_OK | MB_ICONSTOP);
		return;													// Abort Run of xx.DLL and exit TestExecutive
	}

	double mclk_freq = MASTER_CLOCK_FREQ_20MHZ; 
	mclkset				( mclk_freq); 							
	DssTiming			( mclk_freq, 
						  DEFAULT_DSS_DIVIDER);					// set up the TG's to 300kHz

	dssdrvlevel			( DSS_VPAIR0,	2.85, 0.0);				// set the digital drive levels High = 2.8V, Low = 0V
	dssdrvlevel			( DSS_VPAIR1,	2.85, 0.0);				// set the digital drive levels High = 2.8V, Low = 0V
	dssdrvlevelconnect	( DSS_VPAIR0,	"DRV_ALL");
	dssrcvlevel			( 1.65);								// Sets the receiver threshold level to 1.65V

	tgconnect( TG12, "DRV0, DRV8, DRV16, DRV24, DRV4, DRV12, DRV20, DRV28" );
	tgconnect( TG13, "DRV1, DRV9, DRV17, DRV25, DRV5, DRV13, DRV21, DRV29" );
	tgconnect( TG14, "DRV2, DRV10, DRV18, DRV26, DRV6, DRV14, DRV22, DRV30" );
	tgconnect( TG15, "DRV3, DRV11, DRV19, DRV27, DRV7, DRV15, DRV23, DRV31" );

	tgtiming(DSS_RCV, TGRCV0_3, TG_OFF, NULL);
	tgtiming(DSS_RCV, TGRCV4_7, TG_OFF, NULL);
	tgtiming(DSS_RCV, TGRCV8_11, TG_OFF, NULL);
	tgtiming(DSS_RCV, TGRCV12_15, TG_OFF, NULL);
	tgtiming(DSS_RCV, TGRCV16_19, TG_OFF, NULL);
	tgtiming(DSS_RCV, TGRCV20_23, TG_OFF, NULL);
	tgtiming(DSS_RCV, TGRCV24_27, TG_OFF, NULL);
	tgtiming(DSS_RCV, TGRCV28_31, TG_OFF, NULL);

	for (int which_tag=1; which_tag<=NUM_TAGS; which_tag++)
	{	
		switch( which_tag )
		{
			case DSS_NORM:
			case SPD_ZERO:
			case SPD_ONE:
				vecload		(which_tag);
				vecformat	(which_tag,VEC_NF,"DRV0-DRV31");
			break;
			case WRITE_2BYTE:
			case WRITE_3BYTE:
			case WRITE_SPECIAL:
			case READ_2BYTE:
			case READ_3BYTE:
			//case READ_ALL_24_EE_REGISTERS:
			case READ_ALL_32_EE_REGISTERS:
			case READ_ALL_20_CHECKERBOARD:
			case READ_ALL_20_REVERSECHECKERBOARD:
			case READ_ALL_20_HIGH:
			case READ_ALL_20_LOW:			
			case FG_low:
				vecload		(which_tag);	
				vecformat	(which_tag,VEC_NF,"DRV1, DRV9, DRV17, DRV25");	//SPD
				vecformat	(which_tag,VEC_NR,"DRV3, DRV11, DRV19, DRV27");	//FG
			break;
			case DCONOFF:
			case IDDQ:
			case PRESHOVE:
			case SHOVE:
				vecload(which_tag);
				vecformat(which_tag,VEC_NF,"DRV0-DRV31");
			break;
		}
	}
	//veccontrol( PreSHOVE_IDDQ, 1, PreSHOVE_IDDQ_STOP, LOOP_OFF );
	return;
}	// End of Setup_DSS()

/*==========================================================================
FUNCTION:		DssTiming()
				
DESCRIPTION		This function sets up the timing for the digital drivers and receivers
===========================================================================*/
void DssTiming(double mclk_freq, unsigned long dss_divider)
{
	mclk_freq *= 1E6;		
	tgmode(dss_divider,0);
	double period = (dss_divider / mclk_freq) * 1E9;	// period in nanoseconds
}
	
/*==========================================================================
FUNCTION:		Mclksetup()
				
DESCRIPTION		Sets up the master clock channels

===========================================================================*/

void Mclksetup(char * iddq_seq)
{
	char	buff[50],
			qms_buff[4000],	//Iddq sequence
			qms2_buff[4000];//Pre-SHOVE Iddq sequence

	//char	big_buff[700];

	// Set master clock and dividers to defaults
	mclkset(DEFAULT_MASTER_CLOCK_FREQ);
	mclkmode(MCLK_CH0, MCLK_CLOCK, MCLK_CH0_DEFAULT_DIVIDER, 0.0);	// 100KHz
	//mclkmode(MCLK_CH1, MCLK_CLOCK, MCLK_CH1_DEFAULT_DIVIDER, 0.0);	// 100KHz
	mclkmode(MCLK_CH1, MCLK_CLOCK, DIVIDER_200KHZ_FROM_20MHZ_MASTER, 0.0);	// 200KHz  ??
	mclkmode(MCLK_CH2, MCLK_CLOCK, MCLK_CH2_DEFAULT_DIVIDER, 0.0);	// 100KHz
	mclkmode(MCLK_CH3, MCLK_CLOCK, MCLK_CH3_DEFAULT_DIVIDER, 0.0);	// 100KHz
	mclkmode(MCLK_CH4, MCLK_CLOCK, MCLK_CH4_DEFAULT_DIVIDER, 0.0);	// 100KHz
	mclkmode(MCLK_CH5, MCLK_CLOCK, MCLK_CH5_DEFAULT_DIVIDER, 0.0);	// 100KHz

	sprintf( qms_buff, "1 OFF, \
						5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, \
						5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, \
						5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, \
						5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, \
						5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, \
						5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, \
						5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, \
						5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, \
						5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, \
						5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, \
						5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, \
						5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, \
						5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, \
						5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, \
						5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, \
						1 OFF ");

	//Pre-SHOVE sequence, 15 measurments
	sprintf( qms2_buff, "1 OFF, \
						5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, \
						5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 156 OFF, 5 ON, 1 OFF");

	/************************************- Load Master Clock Sequences for MCLK_CH0 -***************************************/
	mclksequence(MCLK_ALL, "CLEAR");	

	for (int sequence=0; sequence<=NUM_SEQ; sequence++ )
	{
		switch(sequence)
		{
			case DSS_SEQ:												
				mclksequence(MCLK_CH0, "1 ON");
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case VBB_UVLO_SEQ:												
				sprintf( buff, "%d ON", VBB_UVLO_PTS);
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case VREG_UVLO_SEQ:												
				sprintf( buff, "%d ON", VREG_UVLO_PTS);
				mclksequence(MCLK_CH0, buff);
				sprintf( buff, "%d ON", 10*VREG_UVLO_PTS);
				mclksequence(MCLK_CH1, buff);		
				break;
			case VREG_OVLO_SEQ:												
				sprintf( buff, "%d ON", VREG_OVLO_PTS);
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case BEMF_SEQ:												
				sprintf( buff, "%d ON", BEMF_PTS);
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case ZERO_VBB_SEQ:												
				sprintf( buff, "%d ON", ZERO_VBB_PTS);
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case RDSON_SEQ:												
				sprintf( buff, "%d ON", RDSON_PTS);
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");							
				break;
			case TSD_SEQ:												
				sprintf( buff, "%d ON", TSD_PTS);
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case VBB_CL_SEQ:												
				sprintf( buff, "%d ON", VREG_CL_PTS);
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case VDS_LOW_1_SEQ:												
				sprintf( buff, "%d ON", VDS_LOW_1_PTS);
				mclksequence(MCLK_CH0, buff);	
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case VDS_HIGH_SEQ:												
				sprintf( buff, "%d ON", VDS_HIGH_PTS);
				mclksequence(MCLK_CH0, buff);
				//sprintf( buff, "%d ON", 2*VDS_HIGH_PTS);
				//mclksequence(MCLK_CH1, buff);	
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case IDDQ_SEQ:
				//Sequence for QMS pins
				mclksequence(MCLK_CH0, "1 OFF"); 
				mclksequence(MCLK_CH1, qms_buff);
				break;
			case PWM_SEQ:												
				sprintf( buff, "%d ON", PWM_PTS);
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case FG_SEQ:												
				sprintf( buff, "%d ON", FG_PTS);
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case CP_SEQ:												
				sprintf( buff, "%d ON", 1500);
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case CPTIME_SEQ:
				sprintf( buff, "%d ON", CPTIME_PTS);
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case VCPCLAMP_SEQ:
				sprintf( buff, "%d ON", VCPCLAMP_PTS);
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case ADC_SEQ:												
				sprintf( buff, "%d ON", ADC_INT_PTS);	
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case STRTUP_SEQ:												
				sprintf( buff, "%d ON", STRTUP_PTS);	
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case OUT_M_PAT_CAP_SEQ:												
				sprintf( buff, "%d ON", OUT_M_PAT_CAP_PTS);
				mclksequence(MCLK_CH0, buff);	
				mclksequence(MCLK_CH1, "1 OFF");							
				break;
			case OUT_STARTUP_FUNC_SEQ:		
				sprintf( buff, "%d OFF, %d ON", 600, STARTUP_CAP_PTS);	// 7 ms delay out a,c @200kHz		// was 200
				//sprintf( buff, "%d OFF, %d ON", STARTUP_PTS_DELAY_A_C, STARTUP_CAP_PTS);	// was 7844
				mclksequence(MCLK_CH0, buff );
				sprintf( buff, "%d OFF, %d ON", 600, STARTUP_CAP_PTS);	// 6msec  delay outb @100kHz
				//sprintf( buff, "%d OFF, %d ON", STARTUP_PTS_DELAY_B, STARTUP_CAP_PTS);	// was 7844
				mclksequence(MCLK_CH1, buff );
				break;
			case OCL_SEQ:
				sprintf( buff, "%d ON", OCL_AWG_PTS);	
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case DUTY_SEQ:
				sprintf( buff, "%d ON", DUTY_PTS);	//
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case FIRST15IQ_SEQ:
				mclksequence(MCLK_CH0,"1 OFF, 1 ON, 387 OFF, 1 ON, 387 OFF, 1 ON, 387 OFF, 1 ON, 387 OFF, 1 ON, 387 OFF, 1 ON, 387 OFF, 1 ON, 387 OFF, 1 ON, 387 OFF, 1 ON, 387 OFF, 1 ON, 387 OFF, 1 ON, 387 OFF, 1 ON, 387 OFF, 1 ON, 387 OFF, 1 ON, 387 OFF, 1 ON, 387 OFF");							
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case VCP_UVLO_SEQ:
				sprintf( buff, "%d ON", VCP_UVLO_PTS);	//
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case VBB_OVLO_19V_SEQ:
				sprintf( buff, "%d ON", VBB_OVLO_19V_PTS);	//
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case VBB_OVLO_40V_SEQ:
				sprintf( buff, "%d ON", VBB_OVLO_40V_PTS);	//
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case VREG_LL_SEQ:
				sprintf( buff, "%d ON", VREG_LLREG_PTS);	//
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case VBB_IBB_SEQ:
				sprintf( buff, "%d ON", VBB_IBB_PTS);	//
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case WAKE_SEQ:
				sprintf( buff, "%d ON", WAKE_THRESH_PTS);	//
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case VDS_VOCL_SEQ:
				sprintf( buff, "%d ON", VOCL_7LVL_PTS);	//
				mclksequence(MCLK_CH0, buff);
				sprintf( buff, "%d ON", 2*VOCL_7LVL_PTS);	//
				mclksequence(MCLK_CH1, buff);
				break;
			case BEMF40V_SEQ:												
				sprintf( buff, "%d ON", BEMF_40V_FALL_PTS);
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case OCL_TRIP_SEQ:												
				sprintf( buff, "%d ON", OCL_TRIP_PTS);
				mclksequence(MCLK_CH0, buff);
				sprintf( buff, "%d ON", 5*OCL_TRIP_PTS);	//
				mclksequence(MCLK_CH1, buff);
			break;
			case VREF_OCL_SEQ:												
				sprintf( buff, "%d ON", VBB_SWEEP_PTS);
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
				break;
			case VBB_8V_UVLO_SEQ:												
				sprintf( buff, "%d ON", VBB_UVLO_8V_PTS);
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
			break;
			case VBBRAMP_SEQ:
				sprintf( buff, "%d ON", VBBRAMP_PTS);
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
			break;
			case VDS_OCLSEL_SEQ:
				sprintf( buff, "%d ON", OCL_TMVDS_PTS);
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
			break;
			case PRE_SHOVE_SEQ:
				//Sequence for QMS pins
				mclksequence(MCLK_CH0, "1 OFF"); 
				mclksequence(MCLK_CH1, qms2_buff);
				break;
			case BEMF_5p5V_0MV_SEQ:
				sprintf( buff, "%d ON", sizeof(BEMF_5p5V_FALL_0mV_AWG_Data)/sizeof(double)); 
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
			break;
			case BEMF_5p5V_200MV_SEQ:
				sprintf( buff, "%d ON", sizeof(BEMF_5p5V_FALL_200mV_AWG_Data)/sizeof(double)); 
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
			break;
			case BEMF_5p5V_50MV_SEQ:
				sprintf( buff, "%d ON", sizeof(BEMF_5p5V_FALL_50mV_AWG_Data)/sizeof(double)); 
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
			break;
			case BEMF_5p5V_300MV_SEQ:
				sprintf( buff, "%d ON", sizeof(BEMF_5p5V_FALL_300mV_AWG_Data)/sizeof(double)); 
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
			break;
			case BEMF_5p5V_550MV_SEQ:
				sprintf( buff, "%d ON", sizeof(BEMF_5p5V_FALL_550mV_AWG_Data)/sizeof(double)); 
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
			break;

			case BEMF_40V_0MV_SEQ:
				sprintf( buff, "%d ON", sizeof(BEMF_40V_FALL_0mV_AWG_Data)/sizeof(double)); 
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
			break;
			case BEMF_40V_200MV_SEQ:
				sprintf( buff, "%d ON", sizeof(BEMF_40V_FALL_200mV_AWG_Data)/sizeof(double)); 
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
			break;
			case BEMF_40V_50MV_SEQ:
				sprintf( buff, "%d ON", sizeof(BEMF_40V_FALL_50mV_AWG_Data)/sizeof(double)); 
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
			break;
			case BEMF_40V_300MV_SEQ:
				sprintf( buff, "%d ON", sizeof(BEMF_40V_FALL_300mV_AWG_Data)/sizeof(double)); 
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
			break;
			case BEMF_40V_550MV_SEQ:
				sprintf( buff, "%d ON", sizeof(BEMF_40V_FALL_550mV_AWG_Data)/sizeof(double)); 
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
			break;
			case VBB_COMP_SEQ:
				sprintf( buff, "%d ON", sizeof(VBB_40V_90PCT_AWG_Data)/sizeof(double)); 
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
			break;
			case LOGIC_THRESHOLD_SEQ:
				sprintf( buff, "%d ON", sizeof(LOGIC_THRESHOLD_AWG_Data)/sizeof(double)); 
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
			break;
			case LOGIC_ILIMIT_SEQ:
				sprintf( buff, "%d ON", sizeof(LOGIC_ILIMIT_AWG_Data)/sizeof(double)); 
				mclksequence(MCLK_CH0, buff);
				mclksequence(MCLK_CH1, "1 OFF");
			break;

			default:									//	Default Sequence
				mclksequence(MCLK_CH0, "1 ON");
				mclksequence(MCLK_CH1, "1 OFF");
			break;
		}
	}
} // end of Mclksetup()
