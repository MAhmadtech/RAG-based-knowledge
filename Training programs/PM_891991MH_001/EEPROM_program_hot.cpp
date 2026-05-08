#include	"includes.h"

// Test Function: EE_Hot
ETS_PRGFLOW_FUNC EE_Hot( int DSIndex, LPCTSTR TestLabel )
{
	//This function programs the BG, OSC, and TSD at HOT prior to the CS Trim section, this is to get around the issue that VOOS and CSC would not be simmed with proper BG values

	//////////////////////////////////////
	// Update test numbering information
	SetTestNumber( TestNmbr[DSIndex] );
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	if (0)        //GetUserSwitch(GP5) )
	{
		lwait(1000 MS);
	}
  	
	if( stop_on_break )
		lwait(1 );
	
	int		i, site;
	unsigned long int	data_test[NUM_SITES][7];
	double vbb;

	if( temperature == HOT )
	{

		FOR_EACH_SITE( site )
		{
			//Reg 15				tocp_clk_divider								rov_sel									ee_cp_freq									tsd									fst_sync								violvl									bias								VBG									OSC
			data_test[site][0] =	part_data[site].tocp_clk_divider_trim<<23	|	part_data[site].rov_sel_trim<<22	|	part_data[site].ee_cp_freq_trim<<20		|	part_data[site].TSD_trim<<18	|	part_data[site].fst_sync_trim<<17	|	part_data[site].violvl_trim<<16		|	part_data[site].bias_trim<<10	|	part_data[site].VBG_trim<<7		|	part_data[site].OSC_trim;
		}

		cbitclose(	C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );


		cbitclose(	C31_AMP_INPUTS_to_GND_DIV_or_APU,
					C0_APU_to_DIAG_or_CS1P,
					C51_QMS_MUX); 

 		lwait(3 MS );

		vbb = VBB_EEPROM;
		sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );

		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "- ------ 1", 5.0, DIG_LO, MS_ALL );	// Wake 
		lwait(3 MS );

		FOR_EACH_SITE( site )
		{
			payload[site] = VRG_8V | VPT_PHASE_DEFAULT /*| VIO_setting*/;	//set VIO to CAS level
		}
		serial_write( CONFIG_6, payload, CUSTOMER_WRITE, MCU_NOANALOG, INITIAL_WRITE );

		//Testmode Access
		cbitopen( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
		lwait(3 MS);

		apu12set( APU20_SDI_CS2M_GP , APU12_FV, V_TM, APU_10V, APU12_100MA, PIN_TO_VI );
		lwait(2 MS);

		apu12set( APU20_SDI_CS2M_GP , APU12_FV, 0, APU_10V, APU_10MA, PIN_TO_VI );
		lwait(2 MS); 

		apu12set( APU20_SDI_CS2M_GP , APU12_OFF, 0, APU_10V, APU_10MA, PIN_TO_VI );
		lwait(2 MS); 

		cbitclose( C1_APU_to_STR_SDI_SCK_or_CS1M_CS2M_CP2 );
		lwait(3 MS);

		Test_Mode_Key();	// unlock the test mode registers
		lwait(2 MS);	

		if( location==PACKAGETEST && temperature==HOT && limits==FT_LIMITS )
		{
			////////////////////////////////////////////////////////
			// Write Trim Data
			////////////////////////////////////////////////////////

			FOR_EACH_SITE( site )
			{
				payload[site] = wrap_bypass | ee_en_inv;	//this sets wrap_bypass and ee_en_inv
			}
			serial_write( TM_R10, payload, TEST_WRITE );

			i=15;	//only the BG register for now

				FOR_EACH_SITE( site )
				{
					payload[site] = i<<1;	//address to program
				}
				serial_write( 0x08, payload, TEST_WRITE );

				FOR_EACH_SITE( site )
				{
					payload[site] = (data_test[site][i-9] & 0x000000FF)<<1;	//data to program
				}
				serial_write( TM_R4, payload, TEST_WRITE );
			
				FOR_EACH_SITE( site )
				{
					payload[site] = ((data_test[site][i-9] & 0x0000FF00)>>8)<<1;	//data to program
				}
				serial_write( TM_R5, payload, TEST_WRITE );

				FOR_EACH_SITE( site )
				{
					payload[site] = ((data_test[site][i-9] & 0x00FF0000)>>16)<<1;	//data to program
				}
				serial_write( TM_R6, payload, TEST_WRITE );

				FOR_EACH_SITE( site )
				{
					payload[site] = ((data_test[site][i-9] & 0x03000000)>>24)<<1;	//data to program
				}
				serial_write( TM_R7, payload, TEST_WRITE );

				FOR_EACH_SITE( site )
				{
					payload[site] = auto_wr;	//sets auto_wr
				}

				serial_write( TM_R13, payload, TEST_WRITE, VPP_SEQ );	
				lwait(50 MS );	

				FOR_EACH_SITE( site )
				{
					payload[site] = 0x000;	//clears auto_wr
				}
				serial_write( TM_R13, payload, TEST_WRITE );
				
			FOR_EACH_SITE( site )
			{
				payload[site] = 0x80;	//this clears wrap_bypass and leaves ee_en_inv set
			}
			serial_write( TM_R10, payload, TEST_WRITE );
		
		}

		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL );	// Wake 

		vbb = 0.0;
		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA, 2 );
		lwait(1 MS );
		vbb = VBB_EEPROM;
		sp100setcapload( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA, 2 );

		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "- ------ 1", DIG_HI, DIG_LO, MS_ALL );	// Wake 
		lwait(3 MS );

		///////////////////////////////////////////
		//	                         H H H
		//	                         A B C  R
		//	                       E |L|L|L S
		//                         N |A|B|C T
		dpinforce("ParallelPins", "- ------ 0", DIG_HI, DIG_LO, MS_ALL );	// Wake 

		//dpinforce("DP15_CSAMP_SDO2", "-", 2.5, 0.0, MS_ALL );	//with 4x buffer, this brings CS1x to 10V for TM

		lwait(1 MS );

		vbb = 0.0;
		sp100set( SPU3_UP4_VBB_S1_GP, SP_FV, vbb, SP_100V, SP_100MA );
		lwait(1 MS );
		sp100set( SPU3_UP4_VBB_S1_GP, SP_OFF, vbb, SP_100V, SP_100MA );

		cbitopen( C51_QMS_MUX );
		lwait(3 MS);
	}
	     
    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC
