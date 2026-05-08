#include	"includes.h"

enum ONOFF
{
	Disable = 0,
	Enable,
};
//function calls

int POR_Loop_Test(int EE_bit_flip_check, int num_POR_loops, int site, int &DSIndex);
int Read_EEPROM( ONOFF enable_or_disable, int &DSIndex );
int	Checkerboard_Write( ONOFF enable_or_disable, int ee_burn_wait_block, int ee_burn_wait, int &DSIndex);
int EEPROM_DEBUG( ONOFF enable_or_disable, int ee_burn_wait_block, int ee_burn_wait, int &DSIndex);
int EEPROM_BREAK_IN( int ee_burn_wait_block, int &DSIndex );
int Find_Specific_DUT();
int Rewrite_Shadow_Trim();
int Configure_EEPROM( int EE_bit_flip_check, int debug_int, int num_POR_loops, int &DSIndex );
int CKBD_Write_Debug( int ee_burn_wait_block, int &DSIndex );
int Normal_Flow( int ee_burn_wait_block, int &DSIndex );
int EEPROM_Burn( bool EEPROM_debug, int ee_burn_wait, unsigned long	ms_write_data[NUM_SITES], int &DSIndex );
int HVPulse_Check(ONOFF enable_or_disable, int &DSIndex);

int Read_Shadow_Trim( int site );

int Wait_to_remove_later = 10000;

void Fix_EE_fault(); //Function to remove EE_PROM faults before writing. Might not be needed


//////////////////////////////////////////////////////////////////////
// EE_Check.cpp
// This code performs the following in the order it is displayed:
//		- Read EEPROM and save results in array to re-program later
//		- EEPROM Check
//			- Break In
//			- Write all zeros
//			- Checker board
//				-Marigning (to be written)
//			- Inverse Checker board
//		- Set all register data bits to 0 while letting SECDED bits self-generate
//			- blockmode does NOT generate SECDED correctly
//		- EEPROM Burn - Burns basic data and trim data
//
// NOTES:
//		- The EEPROM has two sections, EEPROM0 & EEPROM1
//			- EEPROM0 contains 8 registers which are mainly used for device meta data and trim 
//			- EEPROM1 contains 32 registers which are used for device configuration by the customer
//		- Each register has 32 data bits + 7 SECDED bits (6 ECC + 1 parity), 
//			- This requires specific test modes to read/write the SECDED bits. 
//				- ee#_dft_en and ee#_mr_secded_bpas allows access to SECDED bits
//				- Requires two reads of same address
//					- First read: SECDED bits [6:0]
//					- Second read: DATA bits [32:0]


#define NUM_EEPROM_ERASE_CYCLES	6 //according to Appendix 15

// Test Function: EE_Check
ETS_PRGFLOW_FUNC EE_Check( int DSIndex, LPCTSTR TestLabel )
{
	CPP_TT_LOGGING(1, 1, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

	SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] ); 

	test_block = EE_CHECK; 
	

    // return( msSiteStat( MS_ALL ) ); // Return w/status

	int	ee_burn_wait_block = 40000,	//usec		JV: need to evaluate how much this time can be reduced (monitor EE_Status)
		ee_burn_wait = 10000,	//usec			JV: need to evaluate how much this time can be reduced (monitor EE_Status) 
		site = 0, 
		i, reg_idx;	 
	unsigned long	ms_write_data[NUM_SITES];
	unsigned int	result;


	bool write_checkerboard_debug = FALSE; //Set to TRUE to run have program set EEPROM (other than trim regs) as checkerboard pattern
	bool EEPROM_debug = FALSE;	//Set TRUE to program EEPROM with 3 erase pulses and 3 write pulses





	int	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_50KHZ)); 
	dpinperiod( dss_divider );	//RLEV: All bits do not get read back from EEPROM when running > 100kHz. 	
	
	//Is this needed during non-trim pass?
	tmMap.init();		//no powerdown from previous test block, contents of tmMap are still correct

	//EE Bit flip check debug. Repeats POR and reads all EE. Perform this at HOT for bit flip checks. 
	//////////
	bool EE_bit_flip_check = FALSE; 
	int num_POR_loops = 50; //change this to change num of POR loops
	num_POR_loops = EE_bit_flip_check ? num_POR_loops : 1; //set the loop count to 1 if EE_bit_flip_check is false
	
	POR_Loop_Test(EE_bit_flip_check, num_POR_loops, site, DSIndex); //Bit Flip Check and POR check
	Read_Shadow_Trim(site);
	Read_EEPROM( Enable, DSIndex );

	//serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	//serial.run();
	//serial.dequeue(temp_read_result);

	//FOR_EACH_SITE(site)
	//{
	//	if(temp_read_result[site] != 2)
	//	{
	//		serial.write(0x84, 0xFEED);
	//		serial.write(0x84, 0xDACE); 
	//		serial.run();
	//		lwait(10 MSEC);

	//		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	//		serial.run();
	//		serial.dequeue(temp_read_result);
	//	}
	//}

//    ______ ______ _____  _____   ____  __  __     _____ _    _ ______ _____ _  __
//   |  ____|  ____|  __ \|  __ \ / __ \|  \/  |   / ____| |  | |  ____/ ____| |/ /
//   | |__  | |__  | |__) | |__) | |  | | \  / |  | |    | |__| | |__ | |    | ' / 
//   |  __| |  __| |  ___/|  _  /| |  | | |\/| |  | |    |  __  |  __|| |    |  <  
//   | |____| |____| |    | | \ \| |__| | |  | |  | |____| |  | | |___| |____| . \ 
//   |______|______|_|    |_|  \_\\____/|_|  |_|   \_____|_|  |_|______\_____|_|\_\
//                                                                                 
//                                                                                 
                                   
	if((location == PROBETEST && probe_pass == PREBAKE)						// 1st pass Probe
		|| GetUserSwitch(CLEAR_EEPROM) ) 									// or manually requested to clear
	{
		HVPulse_Check( Disable, DSIndex);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		EEPROM_BREAK_IN( ee_burn_wait_block, DSIndex );

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		if(write_checkerboard_debug == true)  //debug flow to write checkerboard during program pass
		{
			CKBD_Write_Debug( ee_burn_wait_block, DSIndex );
		}
		else  //Normal program flow
		{
			Normal_Flow( ee_burn_wait_block, DSIndex );
		}
	}
	else
	{
		DSIndex+=8;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}



//debug flow to check checkerboard pattern during non-program pass (this ignore EE0 Reg3-6)
if((location == PACKAGETEST) && !GetUserSwitch(CLEAR_EEPROM) && !GetUserSwitch(SET_FAKE_XY_IN_FT))	
{
	if(write_checkerboard_debug == true)
	{
		//EEPROM was already read above in the read EEPROM section for this flow
			int result = 0;
			unsigned long int	expected_value_DATA[2];
			unsigned long int	expected_value_ECC[2];

			//expected_value_DATA/ECC[0] is for EVEN address expected value
				//expected_value_DATA[0] = 0xFFFFFFFF; //32 bits of 1s
				//expected_value_ECC[0] = 0xFFFFFFFF & 0x7F; //mask ECC bits
				//expected_value_DATA[0] = 0;	//32 bits of 0s
				//expected_value_ECC[0] = 0;
				expected_value_DATA[0] = 0x55555555;	//010101...
				expected_value_ECC[0] = 0x55555555 & 0x7F;  //mask ECC bits
				//expected_value_DATA[0] = 0xAAAAAAAA; //101010...
				//expected_value_ECC[0] = 0xAAAAAAAA & 0x7F;  //mask ECC bits

			//expected_value_DATA/ECC[1] is for ODD address expected value
				//expected_value_DATA[1] = 0xFFFFFFFF; //32 bits of 1s
				//expected_value_ECC[1] = 0xFFFFFFFF & 0x7F; //mask ECC bits
				//expected_value_DATA[1] = 0;	//32 bits of 0s
				//expected_value_ECC[1] = 0; //mask ECC bits
				//expected_value_DATA[1] = 0x55555555;	//010101...
				//expected_value_ECC[1] = 0x55555555 & 0x7F; //mask ECC bits	
				expected_value_DATA[1] = 0xAAAAAAAA; //101010...
				expected_value_ECC[1] = 0xAAAAAAAA & 0x7F; //mask ECC bits

			for(i=0; i<3; i++ )		//Skip looking at trim registers
			{
				if( i%2 == 0 )
				{
					result +=  expected_value_DATA[0] ^ part_data[0].Register_data[i];	//XOR the expected with the Real
					result +=  expected_value_ECC[0] ^ part_data[0].ECC_data[i];	//XOR the expected with the Real
				}
				else
				{
					result +=  expected_value_DATA[1] ^ part_data[0].Register_data[i];	//XOR the expected with the Real
					result +=  expected_value_ECC[1] ^ part_data[0].ECC_data[i];	//XOR the expected with the Real
				}
			}
			for(i=7; i<40; i++ )	//Skip looking at trim registers
			{
				if( i%2 == 0 )
				{
					result +=  expected_value_DATA[0] ^ part_data[0].Register_data[i];	//XOR the expected with the Real
					result +=  expected_value_ECC[0] ^ part_data[0].ECC_data[i];	//XOR the expected with the Real
				}
				else
				{
					result +=  expected_value_DATA[1] ^ part_data[0].Register_data[i];	//XOR the expected with the Real
					result +=  expected_value_ECC[1] ^ part_data[0].ECC_data[i];	//XOR the expected with the Real
				}
			}
			FOR_EACH_SITE( site )
			{
				msLogResult( site, DSIndex, result );
			}
			DSIndex++;
			SetSubTestNumber(SubTestNmbr[DSIndex]);
			if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );


			//Check for bit errors on EEPROM via ee_status.ee#_secded_err: bit[0] - SEC, bit[1] - DED
			//Only debug for site 1
			serial.read(tmMap.ee0_status);
			serial.run();
			serial.dequeue(temp_read_result);
			tmMap.ee0_status.frame.fields.content = temp_read_result[0];
			serial.read(tmMap.ee1_status);
			serial.run();
			serial.dequeue(temp_read_result);
			tmMap.ee1_status.frame.fields.content = temp_read_result[0];
			msLogResult( 0, DSIndex++, tmMap.ee0_status.b.ee0_secded_err );
			msLogResult( 0, DSIndex++, tmMap.ee1_status.b.ee1_secded_err );
	}
	else
	{
		DSIndex+=3; //Skip Debug logs
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}
}
else
{
	if(write_checkerboard_debug == true)
	{
		DSIndex+=2; //Skip ee#_secded_err debug logs
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}
	else
	{
		DSIndex+=3; //Skip all EE debug logs
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}
}


 //End if(write_checkerboard_debug) for programming checkerboard


///JV: Once flow is set, look through this code section  //CHECK FLOW
	//if( !GetUserSwitch(CLEAR_EEPROM)  )
	//{
	//	FOR_EACH_SITE(site)
	//	{
	//		if( location == PROBETEST && probe_pass != PREBAKE )
	//		{
	//			if( probe_pass == POSTBAKE1 && part_data[site].previously_passed_read_ones == 0 )
	//			{
	//				result = Check_Data( 11, 11, site );	//Check 1s

	//				if( result == 0 )
	//					part_data[site].previously_passed_read_ones = 1;
	//				else
	//					part_data[site].previously_passed_read_ones = 0;
	//			}

	//			if( probe_pass == POSTBAKE2 && part_data[site].previously_passed_read_zeros == 0 )
	//			{
	//				//ignore the test operation bit and the EEtest bits, we already checked that they are valid
	//				part_data[site].Register_data[1] = part_data[site].Register_data[1] & 0xFC3FFFFF;
	//				part_data[site].Register_data[2] = part_data[site].Register_data[2] & 0xFFFFFC7F;

	//				result = Check_Data( 0, 0, site );	//Check 0s

	//				if( result == 0 )
	//					part_data[site].previously_passed_read_zeros = 1;
	//				else
	//					part_data[site].previously_passed_read_zeros = 0;
	//			}
	//		}
	//		if( (location == PROBETEST && probe_pass != PREBAKE) || location == PACKAGETEST )
	//			msLogResult( site, DSIndex, part_data[site].previously_passed_read_ones );
	//		if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );

	//		if( (location == PROBETEST && probe_pass == POSTBAKE2) || location == PACKAGETEST )
	//			msLogResult( site, DSIndex+1, part_data[site].previously_passed_read_zeros );
	//		if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );

	//		if( location == PROBETEST && probe_pass == POSTBAKE1 )
	//		{
	//			if( part_data[site].previously_passed_read_ones == 1)	
	//				part_data[site].EEtest = 0x1;	//pass 1st bake and still at 1st bake
	//			else
	//				part_data[site].EEtest = 0x7;	//fail 1st bake, ok to retest
	//		}
	//		else if( location == PROBETEST && probe_pass == POSTBAKE2 )
	//		{
	//			if( part_data[site].previously_passed_read_zeros == 1 && (part_data[site].EEtest == 0x01 || part_data[site].EEtest== 0x02 )) 
	//				part_data[site].EEtest = 0x2;	//pass 2nd bake and previously passed 1st bake
	//			else
	//				part_data[site].EEtest = part_data[site].EEtest;	// at 2nd pass but didn't pass 1st bake, do nothing (shouldn't get here as dlog is above)
	//		}
	//		else
	//			part_data[site].EEtest = part_data[site].EEtest; //prebake or final test, do nothing
	//	}
	//	DSIndex+=2;
	//	SetSubTestNumber(SubTestNmbr[DSIndex]);
	//}
	//else
	//{
	//	DSIndex+=2;
	//	SetSubTestNumber(SubTestNmbr[DSIndex]);
	//}


//    _   _  __  _ ___    __  _  _  _   _  _     _  ___ ___ __       _  _  _          _       _  ___ ___       
//   |_) |_ (_  |_  |    (_  |_ /  | \ |_ | \   |_)  |   | (_     / |_ /  /    _|_   |_) /\  |_)  |   | \_/ \  
//   | \ |_ __) |_  |    __) |_ \_ |_/ |_ |_/   |_) _|_  | __)   |  |_ \_ \_    |    |  /--\ | \ _|_  |  |   | 
//                                                                \                                         /  
// The SECDED bits cannot be left as all zeros. This section writes 0 to just the data bits of each register, letting the device set the ECC according to the data and address.
// Note: SECDED generation does not work with blockmode enabled. The address must be written sequentially. TTR: Use sequential I2C or RAM program for this. 
//		Or, since the data should be zeros already, set the ECC bits manually to what they should be. No need to set trim register ECC bits since they will be set anyways. 
//		We also don't need to set the ECC of the registers that will have CAS data in them.                  

	if(1 && GetUserSwitch(CLEAR_EEPROM) && !write_checkerboard_debug)
	{
		//tmMap.pin_ctrl.b.nflt_pup = 0;		//disable nFLT pullup 
		//serial.write(tmMap.pin_ctrl);
		//serial.run();

		//tmMap.dft_ee_cfg.b.ee_hvamp_atb = 1;	//send buffer HV CP signal to analog test bus 
		//tmMap.dft_ctrl0.b.amux0_en = 1;			//Enable analog mux 0 - nFLT 
		//serial.write(tmMap.dft_ee_cfg);
		//serial.run();
		//lwait(1 MSEC); 

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);   

		tmMap.dft_ee_cfg.b.ee0_dft_en = 0;				//Disable DFT functions EE0
		tmMap.dft_ee_cfg.b.ee1_dft_en = 0;				//Disable DFT functions EE1
		tmMap.dft_ee_cfg.b.ee0_mr_secded_bpas = 0;		//Disable entire word read/write	access on EE0
		tmMap.dft_ee_cfg.b.ee1_mr_secded_bpas = 0;		//Disable entire word read/write	access on EE1
		tmMap.dft_ee_cfg.b.ee_dft_block_mode = 0;		//return to normal writing mode
		serial.write(tmMap.dft_ee_cfg);
		serial.run(); 
		lwait(2 MSEC);

		//    _  _  _      
		//   |_ |_ / \   
		//   |_ |_ \_/   
		//                                         
		tmMap.ee0_ctrl.b.ee0_stndby_en = 0;				//Enable EEPROM 0 by disabling EE0 standby
		tmMap.ee1_ctrl.b.ee1_stndby_en = 1;				//Disable EEPROM 1 by enabling EE1 standby
		tmMap.clkm_ctrl.b.app_clk_sel = 1;				//choose PLL clock, not RCO, as the EEPROM timing is based off the higher PLL clk.       
		serial.write(tmMap.ee0_ctrl);
		serial.write(tmMap.ee1_ctrl);
		serial.write(tmMap.clkm_ctrl);
		serial.run();
		lwait(2 MSEC);

		if(EEPROM_debug == true)
		{
			for(reg_idx=0; reg_idx<8; reg_idx++)
			{
				tmMap.ee0_ctrl.b.ee0_wr_mode_sel = 1;			//Set EE0 to erase cycle only
				serial.write(tmMap.ee0_ctrl);
				serial.run();
				lwait(3 MSEC);

				for (i=0; i<2; i++)   //Erase 3 times (two here, one after)
				{
					serial.write((int)0x3000 + reg_idx*4, (unsigned long)0x0);	//EE0 - Reg0 starts at ADDR 0x1000
					serial.run();
					lwait(6 MSEC);
				}
				serial.write((int)0x3000 + reg_idx*4, (unsigned long)0x0);	//EE0 - Reg0 starts at ADDR 0x1000
				serial.run();
				lwait(1 MSEC);
				
				tmMap.ee0_ctrl.b.ee0_wr_mode_sel = 2;			//Set EE0 to program cycle only
				serial.write(tmMap.ee0_ctrl);
				serial.run();
				lwait(3 MSEC);

				for (i=0; i<3; i++)   //Write every register 3 times
				{
					serial.write((int)0x3000 + reg_idx*4, (unsigned long)0x0);	//EE0 - Reg0 starts at ADDR 0x1000
					serial.run();
					lwait(6 MSEC);
				}
				lwait(ee_burn_wait);
			}

			tmMap.ee0_ctrl.b.ee0_wr_mode_sel = 0;			//Set EE0 to normal erase and program cycles
			serial.write(tmMap.ee0_ctrl);
			serial.run();
			lwait(1 MSEC);
		
		}
		else	//Run normal all zeros routine
		{
			for(reg_idx=0; reg_idx<8; reg_idx++)
			{
				serial.write((int)0x3000 + reg_idx*4, (unsigned long)0x0);	//EE0 - Reg0 starts at ADDR 0x1000
				serial.run();
				lwait(ee_burn_wait);
			}
		}


	//    _  _       
	//   |_ |_ /|  
	//   |_ |_  |  
	//  
		tmMap.ee0_ctrl.b.ee0_stndby_en = 1;				//Disable EEPROM 0 by enabling EE0 standby
		tmMap.ee1_ctrl.b.ee1_stndby_en = 0;				//Enable EEPROM 1 by disabling EE1 standby
		serial.write(tmMap.ee0_ctrl);
		serial.write(tmMap.ee1_ctrl);
		serial.run();

		if(EEPROM_debug == true)
		{
			for(reg_idx=0; reg_idx<32; reg_idx++)
			{
				tmMap.ee1_ctrl.b.ee1_wr_mode_sel = 1;			//Set EE1 to erase cycle only
				serial.write(tmMap.ee1_ctrl);
				serial.run();
				lwait(3 MSEC);


				serial.write((int)0x1300 + reg_idx*4, (unsigned long)0x0);	//EE1 - Reg0 starts at ADDR 0x1300
				serial.run();
				lwait(6 MSEC);

				serial.write((int)0x1300 + reg_idx*4, (unsigned long)0x0);	//EE1 - Reg0 starts at ADDR 0x1300
				serial.run();
				lwait(1 MSEC);
				
				tmMap.ee1_ctrl.b.ee1_wr_mode_sel = 2;			//Set EE1 to program cycle only
				serial.write(tmMap.ee1_ctrl);
				serial.run();
				lwait(3 MSEC);		


				serial.write((int)0x1300 + reg_idx*4, (unsigned long)0x0);	//EE1 - Reg0 starts at ADDR 0x1300
				serial.run();
				lwait(6 MSEC);

				lwait(ee_burn_wait);
			}

			tmMap.ee1_ctrl.b.ee1_wr_mode_sel = 0;			//Set EE1 to normal erase and program cycles
			serial.write(tmMap.ee1_ctrl);
			serial.run();
			lwait(1 MSEC);
		}				
		else	//Run normal all zeros routine
		{
			for(reg_idx=0; reg_idx<32; reg_idx++)
			{
				serial.write((int)0x1300 + reg_idx*4, (unsigned long)0x0);	//EE1 - Reg0 starts at ADDR 0x1300
				serial.run();
				lwait(ee_burn_wait);
			}

		}
				

		if(0)//Debug - Read entire WORD on all registers
		{
			tmMap.ee0_ctrl.b.ee0_stndby_en = 0;					//Disable EE0 standby
			tmMap.ee1_ctrl.b.ee1_stndby_en = 0;					//Disable EE1 standby
			serial.write(tmMap.ee0_ctrl);
			serial.write(tmMap.ee1_ctrl);
			serial.run();
			tmMap.dft_ee_cfg.b.ee0_dft_en = 1;				//Enable DFT functions EE0
			tmMap.dft_ee_cfg.b.ee1_dft_en = 1;				//Enable DFT functions EE1
			tmMap.dft_ee_cfg.b.ee0_mr_secded_bpas = 1;		//Enable entire word read/write	access on EE0
			tmMap.dft_ee_cfg.b.ee1_mr_secded_bpas = 1;		//Enable entire word read/write	access on EE1
			serial.write(tmMap.dft_ee_cfg);
			serial.run();
			Read_All_EEPROM_WORD( );
			tmMap.dft_ee_cfg.b.ee0_dft_en = 0;				//Disable DFT functions EE0
			tmMap.dft_ee_cfg.b.ee1_dft_en = 0;				//Disable DFT functions EE1
			tmMap.dft_ee_cfg.b.ee0_mr_secded_bpas = 0;		//Disable entire word read/write	access on EE0
			tmMap.dft_ee_cfg.b.ee1_mr_secded_bpas = 0;		//Disable entire word read/write	access on EE1
			serial.write(tmMap.dft_ee_cfg);
			serial.run();
		}

		//Enable both EEPROMS for readback
		tmMap.ee0_ctrl.b.ee0_stndby_en = 0;				//Disable EE0 standby
		tmMap.ee1_ctrl.b.ee1_stndby_en = 0;				//Disable EE1 standby
		serial.write(tmMap.ee0_ctrl);
		serial.write(tmMap.ee1_ctrl);
		serial.run();
		lwait(1 MSEC);
	
		Read_All_EEPROM_DATA( );	

		if(0)
		{
			tmMap.dft_ee_cfg.b.ee0_dft_en = 1;					//Enable DFT functions EE0
			tmMap.dft_ee_cfg.b.ee1_dft_en = 1;					//Enable DFT functions EE1
			tmMap.dft_ee_cfg.b.ee0_mr_secded_bpas = 1;			//Enable entire word read/write	access on EE0  
			tmMap.dft_ee_cfg.b.ee1_mr_secded_bpas = 1;			//Enable entire word read/write	access on EE1 

			serial.write(tmMap.dft_ee_cfg); 
			serial.run();
			lwait(1 MSEC);

			Read_All_EEPROM_WORD();

			tmMap.dft_ee_cfg.b.ee0_dft_en = 0;				//Disable DFT functions EE0
			tmMap.dft_ee_cfg.b.ee1_dft_en = 0;				//Disable DFT functions EE1
			tmMap.dft_ee_cfg.b.ee0_mr_secded_bpas = 0;			//Enable entire word read/write	access on EE0  
			tmMap.dft_ee_cfg.b.ee1_mr_secded_bpas = 0;			//Enable entire word read/write	access on EE1 

			serial.write(tmMap.dft_ee_cfg); 
			serial.run();
			lwait(1 MSEC);


		}


		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);   
	
		FOR_EACH_SITE( site )
		{
			result = EE_Check_Data( 00, 00, site );		//Check just the 32 data bits for all zeros
			msLogResult( site, DSIndex, result );		//Log EEPROM data bits all-zeros check
		}
		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );
	
		tmMap.dft_ee_cfg.b.ee_dft_block_mode = 0;		//return to normal writing mode
		serial.write( tmMap.dft_ee_cfg );
		serial.run();
	}
	else
	{
		DSIndex = DSIndex + 1;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}


//    ______ ______ _____  _____   ____  __  __    ____  _    _ _____  _   _ 
//   |  ____|  ____|  __ \|  __ \ / __ \|  \/  |  |  _ \| |  | |  __ \| \ | |
//   | |__  | |__  | |__) | |__) | |  | | \  / |  | |_) | |  | | |__) |  \| |
//   |  __| |  __| |  ___/|  _  /| |  | | |\/| |  |  _ <| |  | |  _  /| . ` |
//   | |____| |____| |    | | \ \| |__| | |  | |  | |_) | |__| | | \ \| |\  |
//   |______|______|_|    |_|  \_\\____/|_|  |_|  |____/ \____/|_|  \_\_| \_|
//                                                                           
//                                                                           
	if( (location == PROBETEST  )     //CHECK FLOW
//	|| (location == PACKAGETEST && temperature == HOT && limits==FT_LIMITS)	// or hot FT
	|| GetUserSwitch(FORCE_TRIM) 											// or trimming	
	|| GetUserSwitch(CLEAR_EEPROM) ) 										// or manually requested to clear
	{
		EEPROM_Burn(EEPROM_debug, ee_burn_wait, ms_write_data, DSIndex);
	}
	else
	{
		DSIndex+=4;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}


//EEPROM Margin Check After Trim (DEBUG, NOT PRODUCTION....or perhaps keep in SafeLaunch?)
if( (location == PROBETEST  )    
	|| GetUserSwitch(FORCE_TRIM) 											// or trimming	
	|| GetUserSwitch(CLEAR_EEPROM) ) 										// or manually requested to clear
{
	bool posttrim_EE_margin_check_fail[NUM_SITES];
	posttrim_EE_margin_check_fail[0] = FALSE;
	posttrim_EE_margin_check_fail[1] = FALSE;
	posttrim_EE_margin_check_fail[2] = FALSE;
	posttrim_EE_margin_check_fail[3] = FALSE;

	//Enable both EEPROMS for readback
	tmMap.dft_ee_cfg.b.ee0_dft_en = 1;				//Enable DFT functions EE0
	tmMap.dft_ee_cfg.b.ee1_dft_en = 1;				//Enable DFT functions EE1
	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;				//Disable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;				//Disable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.write(tmMap.dft_ee_cfg);
	serial.run();
	lwait(1 MSEC);

	for (i=1; i<4; i++)
	{
		if (i == 1)
		{
			//Nom margin, do nothing
		}
		if (i == 2)
		{
			//Setup LOW Margning DFT
			tmMap.dft_ee_cfg.b.ee0_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
			tmMap.dft_ee_cfg.b.ee1_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
			tmMap.dft_ee_cfg.b.ee0_mr_vread = 1;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
			tmMap.dft_ee_cfg.b.ee1_mr_vread = 1;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
			serial.write( tmMap.dft_ee_cfg );
			serial.run();
			lwait(1 MSEC);
		}
		if (i == 3)
		{
			//Setup HIGH Margning DFT
			tmMap.dft_ee_cfg.b.ee0_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
			tmMap.dft_ee_cfg.b.ee1_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
			tmMap.dft_ee_cfg.b.ee0_mr_vread = 2;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
			tmMap.dft_ee_cfg.b.ee1_mr_vread = 2;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
			serial.write( tmMap.dft_ee_cfg );
			serial.run();
			lwait(1 MSEC);
		}

		
		serial.read((int)0x300C);  //Reg 3
		serial.run();
		serial.dequeue(temp_read_result);
			FOR_EACH_SITE(site)
			{
				if(temp_read_result[site] != dut_id[site])
					posttrim_EE_margin_check_fail[site] = TRUE; 
			}
		serial.read((int)0x3010); //Reg 4
		serial.run();
		serial.dequeue(temp_read_result);
			FOR_EACH_SITE(site)
			{
				if(temp_read_result[site] != ms_trim_cfg0[site].frame.fields.content)
					posttrim_EE_margin_check_fail[site] = TRUE; 
			}
		serial.read((int)0x3014); //Reg 5
		serial.run();
		serial.dequeue(temp_read_result);
			FOR_EACH_SITE(site)
			{
				if(temp_read_result[site] != ms_trim_cfg1[site].frame.fields.content)
					posttrim_EE_margin_check_fail[site] = TRUE; 
			}
		serial.read((int)0x3018); //Reg 6
		serial.run();
		serial.dequeue(temp_read_result);
			FOR_EACH_SITE(site)
			{
				if(temp_read_result[site] != ms_dig_cfg[site].frame.fields.content)
					posttrim_EE_margin_check_fail[site] = TRUE; 
			}
		//serial.read((int)0x301C); //Reg 7
		//serial.run();
		//serial.dequeue(temp_read_result);
		//	FOR_EACH_SITE(site)
		//	{
		//		if(temp_read_result[site] != 0)
		//			posttrim_EE_margin_check_fail[site] = TRUE; 
		//	}
	
		//Log results for each margin setting
		//FOR_EACH_SITE( site )
		//{

		//	if(posttrim_EE_margin_check_fail[site] == true)
		//	{
		//		lwait(1 MSEC);
		//		msLogResult( site, DSIndex, 1 );	//Log as a fail
		//	}
		//	else
		//	{
		//		msLogResult( site, DSIndex, 0 );	//Log as a pass 
		//	}	
		//}
		//DSIndex++;
		//SetSubTestNumber(SubTestNmbr[DSIndex]);


	}
	DSIndex += 3;
	SetSubTestNumber(SubTestNmbr[DSIndex]); 
	//Disable Margning DFT
	tmMap.dft_ee_cfg.b.ee0_mr_en = 0;			//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee1_mr_en = 0;			//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee_dft_block_mode = 0;	//return to normal writing mode
	serial.write( tmMap.dft_ee_cfg );
	serial.run();	
	}
	else
	{
		DSIndex += 3;
		SetSubTestNumber(SubTestNmbr[DSIndex]); 
	}
	if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );



//     ___ _    ___   _   _  _   _   _ ___ 
//    / __| |  | __| /_\ | \| | | | | | _ \
//   | (__| |__| _| / _ \| .` | | |_| |  _/
//    \___|____|___/_/ \_\_|\_|  \___/|_|  
//                                         
	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	sp100set(VBB1_SPU_GP, SP_FV, 0.0, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 	

	lwait(1 MSEC);
	sp100set(VBB1_SPU_GP, SP_OFF, 0.0, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 	
	
	lwait (3 MSEC);
	cbitopen(	CBIT_17_Connect_25K_Resistor_to_1ROSC,
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN,
				CBIT_49_Connect_VREF_and_VREG_to_GND);
	gpropenk(	GPK7_Connect_SPU_to_VBB1);
	lwait(2 MSEC); 

	CPP_TT_LOGGING(1, 0, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

	return( msSiteStat( MS_ALL ) ); // Return w/status

} // END_ETS_PRGFLOW_FUNC









//This function checks the EEPROM status. It waits for the EEPROM to be ready then clears any faults.
//Use only when NOT in blockmode. this function is meant to be ran before each EEPROM write in BURN section.
void Fix_EE_fault()
{
	int loops = 0, 
		site, 
		site_count = 0, 
		end_loop = 0;

	FOR_EACH_SITE(site) 
	{
		site_count = site_count + 1; //count how many sites are active
	}
	
	//This loop waits for both EE0 and EE1 statuses to be zero or "ready"
	for(loops = 0; loops <= 10; loops++)
	{
		end_loop = 0; //reset end_loop counter

		//serial.read(tmMap.ee0_status);
		//serial.run();
		//serial.dequeue(temp_read_result);

		//FOR_EACH_SITE(site)
		//{
		//	check_EE_status[site].frame.fields.content = temp_read_result[site];
		//}
		//serial.read(tmMap.ee1_status);
		//serial.run();
		//serial.dequeue(temp_read_result);
		//FOR_EACH_SITE(site)
		//{
		//	check_EE_status[site].frame.fields.content = temp_read_result[site];
		//}
		//FOR_EACH_SITE(site)
		//{
		//	if( (check_EE_status[site].b.ee0_status != 0) /*|| (check_EE_status[site].b.ee1_status != 0)*/ )
		//		lwait(2 MSEC);
		//	else
		//		end_loop = end_loop + 1;
		//}
		

		if(loops == 10)//for debug
			lwait(1 MSEC); //for debug

		if(end_loop >= site_count)
			loops = 99;
	}

//	if( (check_EE_status[0].b.ee0_cp_err != 0) /*|| (check_EE_status[site].b.ee1_cp_err != 0) */)
//		lwait(1 MSEC);

	////Write 1's to clear 
	//tmMap.ee_status.b.ee1_cp_err = 1;
	//tmMap.ee_status.b.ee1_secded_err = 1;
	//tmMap.ee_status.b.ee1_err_mem_nrdy = 1;
	//tmMap.ee_status.b.ee0_cp_err = 1;
	//tmMap.ee_status.b.ee0_secded_err = 1;
	//tmMap.ee_status.b.ee0_err_mem_nrdy = 1;
	//serial.write(tmMap.ee_status);
	//serial.run();

	//serial.read(tmMap.ee_status);
	//serial.run();
	//serial.dequeue(temp_read_result);

	//check_EE_status[0].frame.fields.content = temp_read_result[0];//for debug
	
	return;
}

int Read_EEPROM( ONOFF enable_or_disable, int &DSIndex )
{
	int	site, i;

//    _____  ______          _____     ______ ______ _____  _____   ____  __  __     _      _____    __      ________ 
//   |  __ \|  ____|   /\   |  __ \   |  ____|  ____|  __ \|  __ \ / __ \|  \/  |   | |    / ____|  /\ \    / /  ____|
//   | |__) | |__     /  \  | |  | |  | |__  | |__  | |__) | |__) | |  | | \  / |  / __)  | (___   /  \ \  / /| |__   
//   |  _  /|  __|   / /\ \ | |  | |  |  __| |  __| |  ___/|  _  /| |  | | |\/| |  \__ \   \___ \ / /\ \ \/ / |  __|  
//   | | \ \| |____ / ____ \| |__| |  | |____| |____| |    | | \ \| |__| | |  | |  (   /   ____) / ____ \  /  | |____ 
//   |_|  \_\______/_/    \_\_____/   |______|______|_|    |_|  \_\\____/|_|  |_|   |_|   |_____/_/    \_\/   |______|
//                                                                                                                    
//                                                                                                                                                                                                                                  
//Read back All EEPROM contents, sort out data depending on selected test flow. Store results in part_data[].register_data and part_data[].ECC_data;

	
Read_All_EEPROM_WORD(); //read entire word (DATA+SECDED) with two reads per address

	if(((location == PROBETEST && probe_pass != PREBAKE ) || location == PACKAGETEST) && !GetUserSwitch(CLEAR_EEPROM) && !GetUserSwitch(SET_FAKE_XY_IN_FT)) //CHECK FLOW
	{
		for( i = 0; i < 40; i++ ) //Log register data
		{
			FOR_EACH_SITE(site)  
			{
					msLogResult(site, DSIndex+(i*2), (part_data[site].Register_data[i] >> 16) & 0xFFFF );	// log DATA MSB bits [31:16]
					msLogResult(site, DSIndex+((i*2)+1), (part_data[site].Register_data[i]) & 0xFFFF );		// log DATA LSB bits [15:0]
			}		 
		}
		DSIndex+=80; 	
		SetSubTestNumber(SubTestNmbr[DSIndex]); 

		for( i = 0; i < 40; i++ ) //Log register SECDED bits (ECC + Parity)
		{
			FOR_EACH_SITE(site)
			{
					msLogResult(site, DSIndex+i, (part_data[site].ECC_data[i]) & 0x7F );	// log the ECC and parity bits [6:0]
			}		 
		}
		DSIndex+=40;	
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		FOR_EACH_SITE(site)
		{
			if( location == PACKAGETEST ) //CHECK FLOW
			{
				//store in temp multisite unions of the register union types. Parses the data for you into the union structure
				ms_ee0_reg0[site].frame.fields.content = part_data[site].Register_data[0];
				ms_ee0_reg1[site].frame.fields.content = part_data[site].Register_data[1];
				ms_ee0_reg2[site].frame.fields.content = part_data[site].Register_data[2];
				ms_ee0_reg3[site].frame.fields.content = part_data[site].Register_data[3];

				ms_trim_cfg0[site].frame.fields.content = part_data[site].Register_data[4];
				ms_trim_cfg1[site].frame.fields.content = part_data[site].Register_data[5]; 
				ms_dig_cfg[site].frame.fields.content = part_data[site].Register_data[6];	//default EEPROM CP Trim setting, RLEV: needed?
				
				//Add parsed register data to individual trim components within the part_data EE_Data structure
				part_data[site].RCO_trim				=	ms_trim_cfg0[site].b.rco_iosc;
				part_data[site].RINT_trim				=	ms_trim_cfg0[site].b.rco_rint;
				part_data[site].PLL_N_trim				=	ms_trim_cfg0[site].b.pll_n;
				part_data[site].IREF_trim				=	ms_trim_cfg0[site].b.iref;
				part_data[site].VBG_trim				=	ms_trim_cfg0[site].b.vbg;
				part_data[site].TSD_trim				=	ms_trim_cfg0[site].b.tsd;
				part_data[site].VREF_trim				=	ms_trim_cfg0[site].b.vref_1p8d;

				part_data[site].csa_trim				=	ms_trim_cfg1[site].b.csa;
			
				part_data[site].EEPROM_revision			=	ms_ee0_reg0[site].bcom.ee_rev;
				part_data[site].probe_x_loc				=	ms_ee0_reg0[site].bcom.x_loc;
				part_data[site].probe_y_loc				=	ms_ee0_reg0[site].bcom.y_loc;
				part_data[site].test_insertion_count	=	ms_ee0_reg0[site].bcom.itest;

				part_data[site].probe_wafer_number		=	ms_ee0_reg1[site].bcom.wafer_num;
				part_data[site].probe_lot_number		=	ms_ee0_reg1[site].bcom.probe_lot;
				
				part_data[site].CAS_num					=	ms_ee0_reg2[site].bcom.cas;

				part_data[site].DUT_ID					=	ms_ee0_reg3[site].bcom.DUT_ID;

			}

			part_data[site].test_operation_code		= 	ms_ee0_reg1[site].bcom.ptest;
			part_data[site].EEtest					=	ms_ee0_reg2[site].bcom.ee_test;


			//CHECK FLOW AND PROPER SETTING OF EE_TEST AND PTEST
			if( part_data[site].EEtest == 7 && part_data[site].test_operation_code<=2 )	//first pass probe or retest of die that failed Bake retention
			{
				part_data[site].previously_passed_read_ones = 0;
				part_data[site].previously_passed_read_zeros = 0;
			}
			else if ( part_data[site].EEtest == 1 && part_data[site].test_operation_code<=2 )	//die passed 1st pass retention testing already but not second
			{
				part_data[site].previously_passed_read_ones = 1;
				part_data[site].previously_passed_read_zeros = 0;
			}
			else if ( part_data[site].EEtest == 2 && part_data[site].test_operation_code==2)	//second pass retest of die that passed both Bake retentions
			{
				part_data[site].previously_passed_read_ones = 1;
				part_data[site].previously_passed_read_zeros = 1;
			}
			else
			{
				part_data[site].previously_passed_read_ones = 0;
				part_data[site].previously_passed_read_zeros = 0;
			}




			//JV: Need to program this to keep track of flow on devices  //CHECK FLOW
			// AMTC
			part_data[site].previously_passed_read_ones = 1;
			part_data[site].previously_passed_read_zeros = 1;



			msLogResult(site, DSIndex,		ms_trim_cfg0[site].b.vbg );							//VBG trim code
			msLogResult(site, DSIndex+1,	ms_trim_cfg0[site].b.iref );						//IREF trim code
			msLogResult(site, DSIndex+2,	ms_trim_cfg0[site].b.pll_n );						//PLL_N trim code
			msLogResult(site, DSIndex+3,	ms_trim_cfg0[site].b.rco_iosc );					//PLL current trim code
			msLogResult(site, DSIndex+4,	ms_trim_cfg0[site].b.rco_rint );					//RINT current trim code
			msLogResult(site, DSIndex+5,	ms_trim_cfg0[site].b.tsd );							//TSD trim code
			msLogResult(site, DSIndex+6,	ms_trim_cfg1[site].b.csa );							//CSA trim code
			msLogResult(site, DSIndex+7,	ms_ee0_reg0[site].bcom.x_loc );						//Die X Coordiante
			msLogResult(site, DSIndex+8,	ms_ee0_reg0[site].bcom.y_loc);						//Die Y Coordiante
			msLogResult(site, DSIndex+9,	ms_ee0_reg1[site].bcom.wafer_num );					//Probe Wafer Number
			msLogResult(site, DSIndex+10,	ms_ee0_reg1[site].bcom.probe_lot );					//Probe Lot Number
			msLogResult(site, DSIndex+11,	ms_ee0_reg2[site].bcom.cas );						//CAS number
			msLogResult(site, DSIndex+12,	ms_ee0_reg3[site].bcom.DUT_ID );					//DUT ID
			msLogResult(site, DSIndex+13,	(ms_ee0_reg3[site].bcom.DUT_ID)&0xFFFF );			//1st half DUT ID
			msLogResult(site, DSIndex+14,	(ms_ee0_reg3[site].bcom.DUT_ID >> 16)&0xFFFF );		//2nd half DUT ID
			msLogResult(site, DSIndex+15,	ms_ee0_reg0[site].bcom.itest );						//Test Insertion Counter
			msLogResult(site, DSIndex+16,	ms_ee0_reg1[site].bcom.ptest );						//Test Operation Number			
			msLogResult(site, DSIndex+17,	ms_ee0_reg2[site].bcom.ee_test );					//EE Test paramter, allows for multipass in probe
			//some other datalogs after this are not used yet
		}
		DSIndex += 20;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}
	else 
	{
		DSIndex += 140;
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		if(fastBin()) return( msSiteStat( MS_ALL ) );
	}

	return SUCCESS;
}

int Find_Specific_DUT()
{
	//ENGINEERING CODE TO FIND SPECIFIC DUT THROUGH EEPROM ID
		//int first_half_DUT_ID = 10476;
		//int second_half_DUT_ID = 22605;
		//if( ((ms_ee0_reg3[0].bcom.DUT_ID & 0xFFFF) == first_half_DUT_ID) && (((ms_ee0_reg3[0].bcom.DUT_ID >> 16)&0xFFFF) == second_half_DUT_ID))
		//{
		//	lwait(1 MSEC); //Pause if correct EEPROM value has been found
		//}
		//
		//int first_half_DUT_ID_1  = 10476;
		//int first_half_DUT_ID_2  = 9907;
		//int first_half_DUT_ID_3  = 9664;
		//int first_half_DUT_ID_4  = 9460;
		//int first_half_DUT_ID_5  = 9174;
		//int first_half_DUT_ID_6  = 99999;
		//int first_half_DUT_ID_7  = 99999;
		//int first_half_DUT_ID_8  = 99999;
		//int first_half_DUT_ID_9  = 99999;
		//int first_half_DUT_ID_10 = 99999;

		//if(  ((ms_ee0_reg3[0].bcom.DUT_ID & 0xFFFF) == (first_half_DUT_ID_1)) 
		//	|| ((ms_ee0_reg3[0].bcom.DUT_ID & 0xFFFF) == (first_half_DUT_ID_2))
		//	|| ((ms_ee0_reg3[0].bcom.DUT_ID & 0xFFFF) == (first_half_DUT_ID_3))
		//	|| ((ms_ee0_reg3[0].bcom.DUT_ID & 0xFFFF) == (first_half_DUT_ID_4))
		//	|| ((ms_ee0_reg3[0].bcom.DUT_ID & 0xFFFF) == (first_half_DUT_ID_5))
		//	|| ((ms_ee0_reg3[0].bcom.DUT_ID & 0xFFFF) == (first_half_DUT_ID_6))
		//	|| ((ms_ee0_reg3[0].bcom.DUT_ID & 0xFFFF) == (first_half_DUT_ID_7))
		//	|| ((ms_ee0_reg3[0].bcom.DUT_ID & 0xFFFF) == (first_half_DUT_ID_8))
		//	|| ((ms_ee0_reg3[0].bcom.DUT_ID & 0xFFFF) == (first_half_DUT_ID_9))
		//	|| ((ms_ee0_reg3[0].bcom.DUT_ID & 0xFFFF) == (first_half_DUT_ID_10)))
		//{												
		//	lwait(1 MSEC); //Pause if correct EEPROM value has been found
		//}
	//END ENGINEERING CODE
	return SUCCESS;
}
int EEPROM_BREAK_IN( int ee_burn_wait_block, int &DSIndex )
{
	//    _  _  _     _                ___     
	//   |_ |_ / \   |_) ._ _   _. | __ |  ._  
	//   |_ |_ \_/   |_) | (/_ (_| |<  _|_ | | 
	//                                         
	unsigned int	result;

	int			site,
				loop_count = 0,
				i = 0;

	//serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	//serial.run();
	//serial.dequeue(temp_read_result);

	//FOR_EACH_SITE(site)
	//{
	//	if(temp_read_result[site] != 2)
	//	{
	//		serial.write(0x84, 0xFEED);
	//		serial.write(0x84, 0xDACE); 
	//		serial.run();
	//		lwait(10 MSEC);

	//		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	//		serial.run();
	//		serial.dequeue(temp_read_result);
	//	}
	//}

	tmMap.dft_ee_cfg.b.ee_dft_block_mode = 3;	//Block mode ALL, I think this is setting it to erase
	serial.write(tmMap.dft_ee_cfg);
	serial.run();
	
	serial.read(tmMap.dft_ee_cfg);
	serial.run();
	serial.dequeue(temp_read_result);
	
	serial.read(tmMap.dft_ee_cfg);
	serial.run();
	serial.dequeue(temp_read_result);

	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;					//Disable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 1;					//Enable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);
	for( i=0; i<NUM_EEPROM_ERASE_CYCLES; i++ )	
	{
			//Write all ones
			serial.write((int)0x3000, (unsigned long)0xFFFFFFFF); //First write writes to SECDED
			serial.write((int)0x3000, (unsigned long)0xFFFFFFFF); //Second write writes to DATA
			serial.run();
			lwait(ee_burn_wait_block);

			Read_All_EEPROM_WORD();
		//serial.read(tmMap.ee_status);
		//serial.run();
		//serial.dequeue(temp_read_result); 
			//Write all zeros
			serial.write((int)0x3000, (unsigned long)0x0); //First write writes to SECDED
			serial.write((int)0x3000, (unsigned long)0x0); //Second write writes to DATA
			serial.run();
			lwait(ee_burn_wait_block);
			Read_All_EEPROM_WORD();
	}

	//    _  _       _                ___     
	//   |_ |_ /|   |_) ._ _   _. | __ |  ._  
	//   |_ |_  |   |_) | (/_ (_| |<  _|_ | | 
	//                                                                               
	tmMap.ee0_ctrl.b.ee0_stndby_en = 1;					//Enable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;					//Disable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);
	for( i=0; i<NUM_EEPROM_ERASE_CYCLES; i++ )	
	{
			//Write all ones
			serial.write((int)0x1300, (unsigned long)0xFFFFFFFF); //First write writes to SECDED
			serial.write((int)0x1300, (unsigned long)0xFFFFFFFF); //Second write writes to DATA
			serial.run();
			lwait(ee_burn_wait_block);
			Read_All_EEPROM_WORD();
		
			//Write all zeros
			serial.write((int)0x1300, (unsigned long)0x0); //First write writes to SECDED
			serial.write((int)0x1300, (unsigned long)0x0); //Second write writes to DATA
			serial.run();
			lwait(ee_burn_wait_block);
			Read_All_EEPROM_WORD();
	
	}	     

     
	//Check for all zeros after break-in
	//Enable both EEPROMS for readback
	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;					//Disable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;					//Disable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);
	Read_All_EEPROM_WORD( );

	FOR_EACH_SITE( site )
	{
		result = EE_Check_Word( 00, 00, site );	//Check 0s
		msLogResult( site, DSIndex, result );	//log EEPROM_Break_In_Pass
	}
	DSIndex++;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	return SUCCESS;
}
int Rewrite_Shadow_Trim()
{
	int site = 0;

	if( (location == PROBETEST && probe_pass == PREBAKE)						// 1st pass Probe
		|| GetUserSwitch(CLEAR_EEPROM) ) 										// or manually requested to clear
	{	
		serial.write(ms_trim_cfg0);
		serial.write(ms_trim_cfg1);
		serial.run();
		if(0) //read back trim values
		{
			serial.read(tmMap.trim_cfg0);
			serial.run();
			serial.dequeue(temp_read_result);

			serial.read(tmMap.trim_cfg1);
			serial.run();
			serial.dequeue(temp_read_result);
		}	
	}

	return SUCCESS;
}
int Read_Shadow_Trim( int site )
{
	serial.read(tmMap.trim_cfg0);
	serial.run();
	serial.dequeue(temp_read_result);


	FOR_EACH_SITE(site)
	{
		int tsd =			(temp_read_result[site] & 0x00000007) >> 0;
		int iref =			(temp_read_result[site] & 0x00000078) >> 3;
		int vbg =			(temp_read_result[site] & 0x00000F80) >> 7;
		int vref_1p8d =		(temp_read_result[site] & 0x00003000) >> 12;
		int rco_iosc =		(temp_read_result[site] & 0x001FC000) >> 14;
		int rco_rint =		(temp_read_result[site] & 0x03E00000) >> 21;
		int pll_n =			(temp_read_result[site] & 0x7C000000) >> 26;
		int i2c_spi_sel =	(temp_read_result[site] & 0x80000000) >> 31;

		etsprintf("\n\nTRIM_CFG0_Read_Check Site %d\n",site);
		etsprintf("\ntsd = %d", tsd);						//SIM not written, expect 0
		etsprintf("\niref = %d", iref);					//SIM not working, expect 0
		etsprintf("\nvbg = %d", vbg);						//SIM Working
		etsprintf("\nvref_1p8d = %d", vref_1p8d);			//SIM Working
		etsprintf("\nrco_iosc = %d", rco_iosc);			//SIM Working
		etsprintf("\nrco_rint = %d", rco_rint);			//SIM not working, expect 0
		etsprintf("\npll_n = %d", pll_n);					//Set to a value of 7
		etsprintf("\ni2c_spi_sel = %d", i2c_spi_sel);		//Set to a value of 0
	}

	serial.read(tmMap.trim_cfg1);
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int pll_vco =			(temp_read_result[site] & 0x00000003) >> 0;
		int rco_noconn =		(temp_read_result[site] & 0x0000003C) >> 2;
		int csa =				(temp_read_result[site] & 0x00001FC0) >> 6;		//SIM not working, expect 0
		int rmod_control =		(temp_read_result[site] & 0x00100000) >> 20;
		int rmod =				(temp_read_result[site] & 0x00200000) >> 21;
		int chop_off_sel =		(temp_read_result[site] & 0x00C00000) >> 22;
		int noc_sel =			(temp_read_result[site] & 0x03000000) >> 24;
		int sel_io_sup_1v8 =	(temp_read_result[site] & 0x04000000) >> 26;	//Need to write a vlue of 0 to this to select 3.3V

		etsprintf("\n\nTRIM_CFG1_Read_Check Site %d\n",site);
		etsprintf("\npll_vco = %d", pll_vco);
		etsprintf("\nrco_noconn = %d", rco_noconn);
		etsprintf("\ncsa = %d", csa);
		etsprintf("\nrmod_control = %d", rmod_control);
		etsprintf("\nrmod = %d", rmod);
		etsprintf("\nchop_off_sel = %d", chop_off_sel);
		etsprintf("\nnoc_sel = %d", noc_sel);
		etsprintf("\nsel_io_sup_1v8 = %d", sel_io_sup_1v8);
	}

	serial.read(tmMap.dig_cfg);
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int ee_cp_hv_fall_step_dur =		(temp_read_result[site] & 0x000001F8) >> 3; //Will need to write a value of 52 to this
		int ee_cp_hv_rise_step_dur =		(temp_read_result[site] & 0x0003FE00) >> 9; //Will need to write a value of 257 to this

		etsprintf("\n\nDIG_CFG_Read_Check Site %d\n",site);
		etsprintf("\nee_cp_hv_fall_step_dur = %d", ee_cp_hv_fall_step_dur);
		etsprintf("\nee_cp_hv_rise_step_dur = %d", ee_cp_hv_rise_step_dur);
	}
	return SUCCESS;
}

int Configure_EEPROM( int EE_bit_flip_check, int debug_int, int num_POR_loops, int &DSIndex )
{
	int	site, i;	 
//	
//	         _              __ __ __  __  __      
//	 _ _  _ (_. _     _ _  |_ |_ |__)|__)/  \|\/| 
//	(_(_)| )| |(_)|_|| (-  |__|__|   | \ \__/|  | 
//	           _/                                 
//	    
	tmMap.system_ctrl.b.cpu_en = 0;      // disable CPU
	serial.write(tmMap.system_ctrl);
	serial.run(); 
	lwait(500);

	//Set up EE config register with correct programming settings
	//Both EEPROMS can be enabled for reading, but due to single charge pump only one can be enabled while writing. 
	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;					//enable EEPROM 0 by disabling EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;					//enable EEPROM 1 by disabling EE1 standby
	tmMap.dig_cfg.b.ee_cp_dac_max_cnt_subtrhnd = 0;		//Set Max EE charge pump voltage (is derived from VBB)
	tmMap.dig_cfg.b.ee_cp_hv_fall_step_dur = 52;		//Set fall time to 52 clock cycles
	tmMap.dig_cfg.b.ee_cp_hv_rise_step_dur = 257;		//Set rise time to 257 clock cycles
	tmMap.dig_cfg.b.ee_bit_distrb_bpas = 1;				//disable bit disturbance check
	tmMap.dig_cfg.b.ee_skip_sfsm_rom_bist = 0;			//ROM FIX 1
	tmMap.dig_cfg.b.ee_tie_rom_ce_high = 0;				//ROM FIX 2
	
	tmMap.clkm_ctrl.b.app_clk_sel = 1;					//choose PLL clock, not RCO, as the EEPROM timing is based off the higher PLL clk.
	
	//Set according to the EEPROM spec
	tmMap.ee_timing.b.ee_activation_dur = 3;			//Was 1, changed to 3 (255 clk cycles) for EEPROM debug
	tmMap.ee_timing.b.ee_cp_hv_high_dur = 0;			//This needs to stay at 0, otherwise HV pulse will be too long for the EEPROM cells
	tmMap.ee_timing.b.ee_deactivation_dur = 1;		
	tmMap.ee_timing.b.ee_disch_dur =  3;				//Changed to 3 to add more time between erase and program CP pulses
	tmMap.ee_timing.b.ee_read_op_dur_code = 3;			//Was 1, changed to 3 (1us) for EEPROM debug



	//Enable entire EEPROM word access for both non-trim (readback)and trim (write) passes 
	tmMap.dft_ee_cfg.b.ee0_dft_en = 1;					//Enable DFT functions EE0
	tmMap.dft_ee_cfg.b.ee1_dft_en = 1;					//Enable DFT functions EE1
	tmMap.dft_ee_cfg.b.ee0_mr_secded_bpas = 1;			//Enable entire word read/write	access on EE0  
	tmMap.dft_ee_cfg.b.ee1_mr_secded_bpas = 1;			//Enable entire word read/write	access on EE1 

	serial.write(tmMap.ee_timing);
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.write(tmMap.clkm_ctrl);    
	serial.write(tmMap.dig_cfg);	//These settings are entered to the ms_dig_cfg trim structure in the EEPROM BURN section below
	serial.write(tmMap.dft_ee_cfg); 
	serial.run();
	lwait(1 MSEC);    



////REST OF EE BIT FLIP DEBUG
////////////////////////////////////
	if(EE_bit_flip_check && (debug_int != num_POR_loops)) //this makes it so the last POR loop does not shut down the device and continues the ATE program like normal so the EE results can be seen. 
	{
		Read_All_EEPROM_WORD(); //read entire word (DATA+SECDED) with two reads per address

		for( i = 0; i < 40; i++ ) //Log register data
		{
			FOR_EACH_SITE(site)  
			{
					msLogResult(site, DSIndex+(i*2), (part_data[site].Register_data[i] >> 16) & 0xFFFF );	// log DATA MSB bits [31:16]
					msLogResult(site, DSIndex+((i*2)+1), (part_data[site].Register_data[i]) & 0xFFFF );		// log DATA LSB bits [15:0]
			}		 
		}
		DSIndex+=80; 	
		SetSubTestNumber(SubTestNmbr[DSIndex]); 

		for( i = 0; i < 40; i++ ) //Log register SECDED bits (ECC + Parity)
		{
			FOR_EACH_SITE(site)
			{
					msLogResult(site, DSIndex+i, (part_data[site].ECC_data[i]) & 0x7F );	// log the ECC and parity bits [6:0]
			}		 
		}


		DSIndex+=40;	
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		if(fastBin()) return( msSiteStat( MS_ALL ) );
		
		
		dpinviset( "PWM", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
		dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDI) 
		dpinforce( "PWM", "-", DIG_HI_3, DIG_LO );
		dpinforce( "PWM", "-", DIG_HI_3, DIG_LO );

		sp100set(VBB1_SPU_GP, SP_OFF, 0.0, SP_100V, SP_100MA );

		lwait (3 MSEC);

		cbitopen(	CBIT_17_Connect_25K_Resistor_to_1ROSC,
					CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN);
		gpropenk(	GPK7_Connect_SPU_to_VBB1);
		lwait(20 MSEC); 

		if(EE_bit_flip_check) //EE Bit flip Check
			lwait (1 SEC);
	} //end shut-down loop

	return SUCCESS;
}
int CKBD_Write_Debug( int ee_burn_wait_block, int &DSIndex )
{

	int	site;	 
	unsigned int	result;

	//   __                                 
	//  /  |_  _  _  |  _  __|_  _  _  __ _|
	//  \__| |(/_(_  |<(/_ | |_)(_)(_| | (_|
	//    

	unsigned long Even_Add_value = 0xAAAAAAAA; 
	unsigned long Odd_Add_value = 0x55555555;

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	//tmMap.dft_ee_cfg.b.ee_hvamp_atb = 1;	//send buffer HV CP signal to analog test bus 
	tmMap.ana_test0.b.amux_en = 1;			//Enable analog mux 0 - NC0
	serial.write(tmMap.ana_test0);
	serial.run();
	lwait(1 MSEC);    
	
	tmMap.dft_ee_cfg.b.ee_dft_block_mode = 1;	//Write Even Regs

	//EEPROM 0 CHECKERBOARD
	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;			//Enable EEPROM 0 by disabling EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 1;			//Disable EEPROM 1 by enabling EE1 standby
	tmMap.clkm_ctrl.b.app_clk_sel = 1;			//choose PLL clock, not RCO, as the EEPROM timing is based off the higher PLL clk.   
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.write(tmMap.clkm_ctrl);
	serial.write( tmMap.dft_ee_cfg );
	serial.run();
	lwait(2 MSEC);
	tmMap.ee0_ctrl.b.ee0_wr_mode_sel = 1;		//Set EE0 to erase cycle only
	serial.write(tmMap.ee0_ctrl);
	serial.run();
	lwait(3 MSEC);

	serial.write((int)0x3000, (unsigned long)0x0); //First write writes to SECDED
	serial.write((int)0x3000, (unsigned long)0x0); //Second write writes to DATA
	serial.run();
	lwait(6 MSEC);

	serial.write((int)0x3000, (unsigned long)0x0); //First write writes to SECDED
	serial.write((int)0x3000, (unsigned long)0x0); //Second write writes to DATA
	serial.run();
	lwait(1 MSEC);
	tmMap.ee0_ctrl.b.ee0_wr_mode_sel = 2;			//Set EE0 to program cycle only
	serial.write(tmMap.ee0_ctrl);
	serial.run();
	lwait(3 MSEC);

	serial.write((int)0x3000, Even_Add_value); //First write writes to SECDED
	serial.write((int)0x3000, Even_Add_value); //Second write writes to DATA
	serial.run();
	lwait(6 MSEC);

	Read_All_EEPROM_WORD( );

	lwait(ee_burn_wait_block);
	tmMap.ee0_ctrl.b.ee0_wr_mode_sel = 0;			//Set EE0 to normal erase and program cycles
	serial.write(tmMap.ee0_ctrl);
	serial.run();
	lwait(1 MSEC);
	

	//EEPROM 1 CHECKERBOARD
	tmMap.ee0_ctrl.b.ee0_stndby_en = 1;			//Enable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;			//Disable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(2 MSEC);
	tmMap.ee1_ctrl.b.ee1_wr_mode_sel = 1;			//Set EE1 to erase cycle only
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(3 MSEC);

	serial.write((int)0x1300, (unsigned long)0x0); //First write writes to SECDED
	serial.write((int)0x1300, (unsigned long)0x0); //Second write writes to DATA
	serial.run();
	lwait(6 MSEC);

	serial.write((int)0x1300, (unsigned long)0x0); //First write writes to SECDED
	serial.write((int)0x1300, (unsigned long)0x0); //Second write writes to DATA
	serial.run();
	lwait(1 MSEC);
	tmMap.ee1_ctrl.b.ee1_wr_mode_sel = 2;			//Set EE1 to program cycle only
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(3 MSEC);

	serial.write((int)0x1300, Even_Add_value); //First write writes to SECDED
	serial.write((int)0x1300, Even_Add_value); //Second write writes to DATA
	serial.run();
	lwait(6 MSEC);

	Read_All_EEPROM_WORD( );

	lwait(ee_burn_wait_block);
	tmMap.ee1_ctrl.b.ee1_wr_mode_sel = 0;			//Set EE1 to normal erase and program cycles
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);

		
	tmMap.dft_ee_cfg.b.ee_dft_block_mode = 2;	//Write Odd Regs

	//EEPROM 0 CHECKERBOARD
	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;			//Enable EEPROM 0 by disabling EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 1;			//Disable EEPROM 1 by enabling EE1 standby
	tmMap.clkm_ctrl.b.app_clk_sel = 1;			//choose PLL clock, not RCO, as the EEPROM timing is based off the higher PLL clk.   
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.write(tmMap.clkm_ctrl);
	serial.write( tmMap.dft_ee_cfg );
	serial.run();
	lwait(2 MSEC);
	tmMap.ee0_ctrl.b.ee0_wr_mode_sel = 1;		//Set EE0 to erase cycle only
	serial.write(tmMap.ee0_ctrl);
	serial.run();
	lwait(3 MSEC);

	serial.write((int)0x3000, (unsigned long)0x0); //First write writes to SECDED
	serial.write((int)0x3000, (unsigned long)0x0); //Second write writes to DATA
	serial.run();
	lwait(6 MSEC);

	serial.write((int)0x3000, (unsigned long)0x0); //First write writes to SECDED
	serial.write((int)0x3000, (unsigned long)0x0); //Second write writes to DATA
	serial.run();
	lwait(1 MSEC);
	tmMap.ee0_ctrl.b.ee0_wr_mode_sel = 2;			//Set EE0 to program cycle only
	serial.write(tmMap.ee0_ctrl);
	serial.run();
	lwait(3 MSEC);

	serial.write((int)0x3000, Odd_Add_value); //First write writes to SECDED
	serial.write((int)0x3000, Odd_Add_value); //Second write writes to DATA
	serial.run();
	lwait(6 MSEC);

	lwait(ee_burn_wait_block);
	tmMap.ee0_ctrl.b.ee0_wr_mode_sel = 0;			//Set EE0 to normal erase and program cycles
	serial.write(tmMap.ee0_ctrl);
	serial.run();
	lwait(1 MSEC);
	

	//EEPROM 1 CHECKERBOARD
	tmMap.ee0_ctrl.b.ee0_stndby_en = 1;			//Enable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;			//Disable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(2 MSEC);
	tmMap.ee1_ctrl.b.ee1_wr_mode_sel = 1;			//Set EE1 to erase cycle only
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(3 MSEC);

	serial.write((int)0x1300, (unsigned long)0x0); //First write writes to SECDED
	serial.write((int)0x1300, (unsigned long)0x0); //Second write writes to DATA
	serial.run();
	lwait(6 MSEC);

	serial.write((int)0x1300, (unsigned long)0x0); //First write writes to SECDED
	serial.write((int)0x1300, (unsigned long)0x0); //Second write writes to DATA
	serial.run();
	lwait(1 MSEC);
	tmMap.ee1_ctrl.b.ee1_wr_mode_sel = 2;			//Set EE1 to program cycle only
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(3 MSEC);

	serial.write((int)0x1300, Odd_Add_value); //First write writes to SECDED
	serial.write((int)0x1300, Odd_Add_value); //Second write writes to DATA
	serial.run();
	lwait(6 MSEC);

	lwait(ee_burn_wait_block);
	tmMap.ee1_ctrl.b.ee1_wr_mode_sel = 0;			//Set EE1 to normal erase and program cycles
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);

	
	//Enable both EEPROMS for readback
	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;			//Disable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;			//Disable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);
	
	DSIndex+=6;  //Skip normal checkerboard margining logs and bake bits
	SetSubTestNumber(SubTestNmbr[DSIndex]);

	//READ ALL EEPROM AND COMPARE TO EXPECTED RESULTS WITH MARGINING
	Read_All_EEPROM_WORD( );

//serial.write(0x300C, 0xAAAAAAAA);
//serial.run();
//
//serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//serial.run();
//serial.dequeue(temp_read_result);	

	FOR_EACH_SITE( site )
	{
		result = EE_Check_Word( 1, 2, site );	//check array for correct checkboard values
		msLogResult( site, DSIndex, result );	//Log to Debug_ChkBrd_Check
	}
	DSIndex++;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );

	return SUCCESS;
}
int Normal_Flow( int ee_burn_wait_block, int &DSIndex )
{
	int	site;	 
	unsigned int	result;

	tmMap.dft_ee_cfg.b.ee_dft_block_mode = 1;	//Write Even Regs
	tmMap.ee0_ctrl.b.ee0_stndby_en = 1;			//Enable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;			//Disable EE1 standby
	serial.write( tmMap.dft_ee_cfg );
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);

	serial.write((int)0x1300, (unsigned long)0xAAAAAAAA); //First write writes to SECDED
	serial.write((int)0x1300, (unsigned long)0xAAAAAAAA); //Second write writes to DATA
	serial.run();
	lwait(ee_burn_wait_block);	
	
	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;			//Disable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 1;			//Enable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);
	serial.write((int)0x3000, (unsigned long)0xAAAAAAAA); //First write writes to SECDED
	serial.write((int)0x3000, (unsigned long)0xAAAAAAAA); //Second write writes to DATA
	serial.run();
	lwait(ee_burn_wait_block);

	tmMap.dft_ee_cfg.b.ee_dft_block_mode = 2;	//Write Odd Regs
	serial.write( tmMap.dft_ee_cfg );
	serial.run();

	serial.write((int)0x3000, (unsigned long)0x55555555); //First write writes to SECDED
	serial.write((int)0x3000, (unsigned long)0x55555555); //Second write writes to DATA
	serial.run();
	lwait(ee_burn_wait_block);

	tmMap.ee0_ctrl.b.ee0_stndby_en = 1;			//Enable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;			//Disable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);
	serial.write((int)0x1300, (unsigned long)0x55555555); //First write writes to SECDED 
	serial.write((int)0x1300, (unsigned long)0x55555555); //Second write writes to DATA
	serial.run();
	lwait(ee_burn_wait_block);

	
	//Enable both EEPROMS for readback
	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;			//Disable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;			//Disable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);

	//Setup HIGH Margning DFT
	tmMap.dft_ee_cfg.b.ee0_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee1_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee0_mr_vread = 2;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
	tmMap.dft_ee_cfg.b.ee1_mr_vread = 2;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
	serial.write( tmMap.dft_ee_cfg );
	serial.run();

	//READ ALL EEPROM AND COMPARE TO EXPECTED RESULTS WITH MARGINING
	Read_All_EEPROM_WORD( );
	FOR_EACH_SITE( site )
	{
		result = EE_Check_Word( 1, 2, site );	
		msLogResult( site, DSIndex, result );  //Log CheckerBoard Margin High
	}
	DSIndex++;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );


	//Setup LOW Margning DFT
	tmMap.dft_ee_cfg.b.ee0_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee1_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee0_mr_vread = 1;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
	tmMap.dft_ee_cfg.b.ee1_mr_vread = 1;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
	serial.write( tmMap.dft_ee_cfg );
	serial.run();

	//READ ALL EEPROM AND COMPARE TO EXPECTED RESULTS WITH MARGINING
	Read_All_EEPROM_WORD();
	FOR_EACH_SITE( site )
	{
		result = EE_Check_Word( 1, 2, site );
		msLogResult( site, DSIndex, result );	//Log CheckerBoard Margin Low
	}
	DSIndex++;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );

	//Disable Margning DFT
	tmMap.dft_ee_cfg.b.ee0_mr_en = 0;		//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee1_mr_en = 0;		//Enable Margin read mode Application mode features + features to enable marginning
	serial.write( tmMap.dft_ee_cfg );
	serial.run();

	
	//  ___                      __                                 
	//   | __     _  __ _  _    /  |_  _  _  |  _  __|_  _  _  __ _|
	//  _|_| |\_/(/_ | _> (/_   \__| |(/_(_  |<(/_ | |_)(_)(_| | (_|
	//                                                              
	//                                                                                                                                                                      
	tmMap.dft_ee_cfg.b.ee_dft_block_mode = 1;	//Write Even Regs
	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;			//Disable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 1;			//Enable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.write( tmMap.dft_ee_cfg );
	serial.run();
	lwait(1 MSEC);
	

	serial.write((int)0x3000, (unsigned long)0x55555555); //First write writes to SECDED
	serial.write((int)0x3000, (unsigned long)0x55555555); //Second write writes to DATA
	serial.run();
	lwait(ee_burn_wait_block);
	
	tmMap.ee0_ctrl.b.ee0_stndby_en = 1;					//Enable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;					//Disable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);
	serial.write((int)0x1300, (unsigned long)0x55555555); //First write writes to SECDED
	serial.write((int)0x1300, (unsigned long)0x55555555); //Second write writes to DATA
	serial.run();
	lwait(ee_burn_wait_block);	

	tmMap.dft_ee_cfg.b.ee_dft_block_mode = 2;	//Write Odd Regs
	serial.write( tmMap.dft_ee_cfg );
	serial.run();

	serial.write((int)0x1300, (unsigned long)0xAAAAAAAA); //First write writes to SECDED
	serial.write((int)0x1300, (unsigned long)0xAAAAAAAA); //Second write writes to DATA
	serial.run();
	lwait(ee_burn_wait_block);	

	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;					//Disable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 1;					//Enable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);
	serial.write((int)0x3000, (unsigned long)0xAAAAAAAA); //First write writes to SECDED
	serial.write((int)0x3000, (unsigned long)0xAAAAAAAA); //Second write writes to DATA
	serial.run();
	lwait(ee_burn_wait_block);


	//Enable both EEPROMS for readback
	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;					//Disable EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 0;					//Disable EE1 standby
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.run();
	lwait(1 MSEC);

	//Setup HIGH Margning DFT
	tmMap.dft_ee_cfg.b.ee0_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee1_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee0_mr_vread = 2;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
	tmMap.dft_ee_cfg.b.ee1_mr_vread = 2;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
	serial.write( tmMap.dft_ee_cfg );
	serial.run();

	//READ ALL EEPROM AND COMPARE TO EXPECTED RESULTS WITH MARGINING
	Read_All_EEPROM_WORD( );
	FOR_EACH_SITE( site )
	{
		result = EE_Check_Word( 2, 1, site );	
		msLogResult( site, DSIndex, result );	//Log CheckerBoard Margin High
	}
	DSIndex++;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );


	//Setup LOW Margning DFT
	tmMap.dft_ee_cfg.b.ee0_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee1_mr_en = 1;		//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee0_mr_vread = 1;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
	tmMap.dft_ee_cfg.b.ee1_mr_vread = 1;	//Reference voltage measures and margining modes 0: Normal VREAD, 1: Low VREAD, 2: High VREAD, 3: External VREAD
	serial.write( tmMap.dft_ee_cfg );
	serial.run();

	//READ ALL EEPROM AND COMPARE TO EXPECTED RESULTS WITH MARGINING
	Read_All_EEPROM_WORD();\
	FOR_EACH_SITE( site )
	{
		result = EE_Check_Word( 2, 1, site );
		msLogResult( site, DSIndex, result );	//Log CheckerBoard Margin Low
	}
	DSIndex++;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( shutdown(MS_ALL) ) );

	//Disable Margning DFT
	tmMap.dft_ee_cfg.b.ee0_mr_en = 0;			//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee1_mr_en = 0;			//Enable Margin read mode Application mode features + features to enable marginning
	tmMap.dft_ee_cfg.b.ee_dft_block_mode = 0;	//return to normal writing mode
	serial.write( tmMap.dft_ee_cfg );
	serial.run();
	

	DSIndex+=2;  //Skips Bake log for now
	SetSubTestNumber(SubTestNmbr[DSIndex]);

	return SUCCESS;
}
int EEPROM_Burn( bool EEPROM_debug, int ee_burn_wait, unsigned long	ms_write_data[NUM_SITES], int &DSIndex )
{
	int	site;	 
	//enter dig_cfg settings to the ms_dig_cfg structure
	FOR_EACH_SITE(site)
	{
		ms_dig_cfg[site].b.ee_cp_dac_max_cnt_subtrhnd = tmMap.dig_cfg.b.ee_cp_dac_max_cnt_subtrhnd;				
		ms_dig_cfg[site].b.ee_cp_hv_fall_step_dur = tmMap.dig_cfg.b.ee_cp_hv_fall_step_dur;
		ms_dig_cfg[site].b.ee_cp_hv_rise_step_dur = tmMap.dig_cfg.b.ee_cp_hv_rise_step_dur;
		ms_dig_cfg[site].b.ee_skip_sfsm_rom_bist = tmMap.dig_cfg.b.ee_skip_sfsm_rom_bist;
		ms_dig_cfg[site].b.ee_tie_rom_ce_high = tmMap.dig_cfg.b.ee_tie_rom_ce_high;
	}

	//Make sure EEPROM is NOT in DFT, block, and secded_bpas modes
	tmMap.dft_ee_cfg.b.ee0_dft_en = 0;				//Disable DFT functions EE0
	tmMap.dft_ee_cfg.b.ee1_dft_en = 0;				//Disable DFT functions EE1
	tmMap.dft_ee_cfg.b.ee0_mr_secded_bpas = 0;		//Disable entire word read/write	access on EE0
	tmMap.dft_ee_cfg.b.ee1_mr_secded_bpas = 0;		//Disable entire word read/write	access on EE1
	tmMap.dft_ee_cfg.b.ee_dft_block_mode = 0;		//return to normal writing mode
	serial.write(tmMap.dft_ee_cfg);
	serial.run();

	
	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;				//enable EEPROM 0 by disabling EE0 standby
	tmMap.ee1_ctrl.b.ee1_stndby_en = 1;				//Disable EEPROM 1 by enabling EE1 standby
	tmMap.clkm_ctrl.b.app_clk_sel = 1;				//choose PLL clock, not RCO, as the EEPROM timing is based off the higher PLL clk.
	serial.write(tmMap.ee0_ctrl);
	serial.write(tmMap.ee1_ctrl);
	serial.write(tmMap.clkm_ctrl);
	serial.run();
		

//serial.read(tmMap.ee0_status);
//serial.run();
//serial.dequeue(temp_read_result);


	//	 __        __           __        __     __     ___  __          
	//	|__) |  | |__) |\ |    |__)  /\  /__` | /  `     |  |__) |  |\/| 
	//	|__) \__/ |  \ | \|    |__) /~~\ .__/ | \__,     |  |  \ |  |  | 
	//	                                                                 
	if(EEPROM_debug == true)
	{
		////////EE0_REG4
		tmMap.ee0_ctrl.b.ee0_wr_mode_sel = 1;			//Set EE0 to erase cycle only
		serial.write(tmMap.ee0_ctrl);
		serial.run();
		lwait(1 MSEC);
		
		serial.write((int)0x3010, (unsigned long)0x0);	//EE0_REG4 erase
		serial.run();
		lwait(6 MSEC);
		
		tmMap.ee0_ctrl.b.ee0_wr_mode_sel = 2;			//Set EE0 to program cycle only
		serial.write(tmMap.ee0_ctrl);
		serial.run();
		lwait(2 MSEC);

		FOR_EACH_SITE(site)
			ms_write_data[site] = ms_trim_cfg0[site].frame.fields.content;

		serial.write((int)0x3010, ms_write_data);	//EE0_REG4
		serial.run();
		lwait(6 MSEC);

		lwait(ee_burn_wait);
		
		////////EE0_REG5
		tmMap.ee0_ctrl.b.ee0_wr_mode_sel = 1;			//Set EE0 to erase cycle only
		serial.write(tmMap.ee0_ctrl);
		serial.run();
		lwait(1 MSEC);

		serial.write((int)0x3014, (unsigned long)0x0);	//EE0_REG5 erase
		serial.run();
		lwait(6 MSEC);
	
		tmMap.ee0_ctrl.b.ee0_wr_mode_sel = 2;			//Set EE0 to program cycle only
		serial.write(tmMap.ee0_ctrl);
		serial.run();
		lwait(2 MSEC);

		FOR_EACH_SITE(site) 
			ms_write_data[site] = ms_trim_cfg1[site].frame.fields.content;

		serial.write((int)0x3014, ms_write_data);	//EE0_REG5
		serial.run();
		lwait(6 MSEC);

		lwait(ee_burn_wait);
	
		////////EE0_REG6
		tmMap.ee0_ctrl.b.ee0_wr_mode_sel = 1;			//Set EE0 to erase cycle only
		serial.write(tmMap.ee0_ctrl);
		serial.run();
		lwait(1 MSEC);

		serial.write((int)0x3018, (unsigned long)0x0);	//EE0_REG6 erase
		serial.run();
		lwait(2 MSEC);
	
		tmMap.ee0_ctrl.b.ee0_wr_mode_sel = 2;			//Set EE0 to program cycle only
		serial.write(tmMap.ee0_ctrl);
		serial.run();
		lwait(2 MSEC);

		FOR_EACH_SITE(site)
			ms_write_data[site] = ms_dig_cfg[site].frame.fields.content;

		serial.write((int)0x3018, ms_write_data);	//EE0_REG6
		serial.run();
		lwait(6 MSEC);

		lwait(ee_burn_wait);

		////////EE0_REG3 DUT ID
		tmMap.ee0_ctrl.b.ee0_wr_mode_sel = 1;			//Set EE0 to erase cycle only
		serial.write(tmMap.ee0_ctrl);
		serial.run();
		lwait(1 MSEC);

		serial.write((int)0x300C, (unsigned long)0x0);	//EE0_REG3 erase
		serial.run();
		lwait(6 MSEC);
		
		tmMap.ee0_ctrl.b.ee0_wr_mode_sel = 2;			//Set EE0 to program cycle only
		serial.write(tmMap.ee0_ctrl);
		serial.run();
		lwait(2 MSEC);
		Create_UniqueID(); //puts a unique ID into ms_ee0_reg3
		FOR_EACH_SITE(site)
			ms_write_data[site] = ms_dut_id_cfg[site].frame.fields.content;
		
		serial.write((int)0x300C, ms_write_data);	//EE0_REG3
		serial.run();
		lwait(6 MSEC);
		
		lwait(70 MSEC);
		tmMap.ee0_ctrl.b.ee0_wr_mode_sel = 0;			//Set EE0 to normal erase and program cycles
		serial.write(tmMap.ee0_ctrl);
		serial.run();
		lwait(500);
	}
	else
	{
		FOR_EACH_SITE(site)
			ms_write_data[site] = ms_trim_cfg0[site].frame.fields.content;
		serial.write((int)0x3010, ms_write_data);	//EE0_REG4
		serial.run();
		lwait(ee_burn_wait);

		serial.read(tmMap.trim_cfg0);
		serial.run();
		serial.dequeue(temp_read_result);

		//serial.read(0x4004);	//should read 0x03330119
		//serial.run();
		//serial.dequeue(temp_read_result);
		
		FOR_EACH_SITE(site)
			ms_write_data[site] = ms_trim_cfg1[site].frame.fields.content;
		serial.write((int)0x3014, ms_write_data);	//EE0_REG5
		serial.run();
		lwait(ee_burn_wait);

		serial.read(tmMap.trim_cfg1);
		serial.run();
		serial.dequeue(temp_read_result);

		FOR_EACH_SITE(site)
			ms_write_data[site] = ms_dig_cfg[site].frame.fields.content;
		serial.write((int)0x3018, ms_write_data);	//EE0_REG6
		serial.run();
		lwait(ee_burn_wait);

		serial.read(0x3018);
		serial.run();
		serial.dequeue(temp_read_result);

		//FOR_EACH_SITE(site)
		//	ms_write_data[site] = 0;
		//serial.write((int)0x101C, ms_write_data);	//EE0_REG7
		//serial.run();
		//lwait(ee_burn_wait);


		//    ___  _   _ _____   ___ ___  
		//   |   \| | | |_   _| |_ _|   \ 
		//   | |) | |_| | | |    | || |) |
		//   |___/ \___/  |_|   |___|___/ 
		//                                
		//Add a Unique ID to DUT based off current year, month, day, hour, minute, and second

		Create_UniqueID(); //puts a unique ID into ms_ee0_reg3
		
		FOR_EACH_SITE(site)
			ms_write_data[site] = ms_dut_id_cfg[site].frame.fields.content; //NEED TO FIX DUTID 
		serial.write((int)0x300C, ms_write_data);	//EE0_REG3
		serial.run();
		lwait(70 MSEC);
	}

	serial.read(0x300C);
	serial.run();
	serial.dequeue(temp_read_result);	

	//Check to make sure EEPROM ID wrote correctly
	FOR_EACH_SITE(site)
	{
		if(temp_read_result[site] != dut_id[site])//NEED TO FIX DUTID
			msLogResult(site, DSIndex, 1 );	//Log as fail to indicate the EEPROM does not read same as the DUT ID
		else
			msLogResult(site, DSIndex, 0 );	//Log no fail
	}
	DSIndex += 1;
	SetSubTestNumber(SubTestNmbr[DSIndex]);
	if(fastBin()) return( msSiteStat( MS_ALL ) );
	
	//Log EEPROM DUT ID as the full ID (for datalog sorting) and split-up (for easy reading on the ATE shell)
	FOR_EACH_SITE(site)
	{
		msLogResult( site, DSIndex, ms_write_data[site] );
		msLogResult( site, DSIndex+1, ms_write_data[site]&0xFFFF );
		msLogResult( site, DSIndex+2, (ms_write_data[site]>>16)&0xFFFF );
	}
	DSIndex = DSIndex + 3;
	SetSubTestNumber(SubTestNmbr[DSIndex]);

	return SUCCESS;
}

int POR_Loop_Test(int EE_bit_flip_check, int num_POR_loops, int site, int &DSIndex)
{
	for(int debug_int = 1; debug_int<=num_POR_loops; debug_int++) 
	{
		DSIndex = 771; //resets the DSIndex back to beginning of EE_Check
		SetTestNumber( TestNmbr[DSIndex] );
		SetSubTestNumber( SubTestNmbr[DSIndex] ); 

		FOR_EACH_SITE(site)
		{
			msLogResult(site, DSIndex, debug_int);	// log the number of POR loops gone through
		}
		
		DSIndex+=1; 
		SetTestNumber( TestNmbr[DSIndex] );
		SetSubTestNumber( SubTestNmbr[DSIndex] ); 


		// end ***START OF*** EE Bit flip check POR loop debug. Rest of code is bewlow EE configs
		//////////

		cbitclose(	CBIT_17_Connect_25K_Resistor_to_1ROSC,
					CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN,
					CBIT_49_Connect_VREF_and_VREG_to_GND);
		gprclosek(	GPK7_Connect_SPU_to_VBB1);
		lwait(2 MSEC); 

		dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
		dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

		sp100set(VBB1_SPU_GP, SP_FV, 12, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 
		lwait(20 MSEC);

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(10 MSEC);

		serial.write(0x84, 0xFEED);
		serial.write(0x84, 0xDACE); 
		serial.run();
		lwait(1 MSEC);

		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		serial.run();
		serial.dequeue(temp_read_result);

		//serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		//serial.run();
		//serial.dequeue(temp_read_result);

		//FOR_EACH_SITE(site)
		//{
		//	if(temp_read_result[site] != 2)
		//	{
		//		serial.write(0x84, 0xFEED);
		//		serial.write(0x84, 0xDACE); 
		//		serial.run();
		//		lwait(10 MSEC);

		//		serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
		//		serial.run();
		//		serial.dequeue(temp_read_result);
		//	}
		//} 

		Rewrite_Shadow_Trim();
		
		Configure_EEPROM( EE_bit_flip_check, debug_int, num_POR_loops, DSIndex );

	}//end POR loop

	return SUCCESS;
}
int HVPulse_Check(ONOFF enable_or_disable, int &DSIndex)
{
	int site;
	RESULTS_STR HVPULSE_DAC_OUT[NUM_SITES];

	if( enable_or_disable == Enable )
	{
		//Measure HVPulse voltage through "cp_dac" - V(HVPULSE)*10K/125K=VDAC
		qmsset( QMSB_GP, QMS_5V, QMS_10KHZ );

		//Measure HVPulse voltage through "cp_dac" - V(HVPULSE)*10K/125K=VDAC
		tmMap.ana_test0.b.amux_en = 1;			//Enable analog mux 0 - NC0
		tmMap.ee0_ctrl.b.ee0_stndby_en = 0;		//Enable EEPROM 0 by disabling EE0 standby
		tmMap.dft_ee_cfg.b.ee0_dft_en = 1;		//Enable DFT functions EE0
		tmMap.dft_ee_cfg.b.ee_dft_cp_en = 1;	//Enable charge pump control overwrite and enable input
		tmMap.dft_ee_cfg.b.ee_dft_cp_dac = 63;	//Charge pump DAC input
		tmMap.dft_ee_cfg.b.asel_eeprom = 7;		//Mux out the equivalent of the hvamp to NC0
		tmMap.dft_ctrl0.b.nc0_dft_en = 0;		//Make sure that nc0_dft_en is set to 0 otherwise NC0 is forced to GND

		serial.write(tmMap.ana_test0);
		serial.write(tmMap.ee0_ctrl);
		serial.write(tmMap.dft_ee_cfg);
		serial.write(tmMap.dft_ctrl0);
		serial.run();

		if(0)
		{
			serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
			serial.run();
			serial.dequeue(temp_read_result);
		}

		cbitclose( CBIT_20_Connect_QMS_to_NC0 );

		lwait(10 MSEC); //JV: Wait needed for HVPULSE DAC OUT to settle
		qmsmv( QMSB_GP, QMS_PREC, 40, 20.0 );
		groupgetresults(HVPULSE_DAC_OUT, NUM_SITES); 
		
		FOR_EACH_SITE(site)
		{
			msLogResult(site, DSIndex, HVPULSE_DAC_OUT[site].value * 12.5);  //Convert measured EE_VDAC value to EE_HVPULSE value  V(HVPULSE)= VDAC/(10K/125K)
		}
		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
		if(fastBin()) return( msSiteStat( MS_ALL ) );

		//Clean up
		cbitopen( CBIT_20_Connect_QMS_to_NC0 );
		qmsset( QMSB_GP, QMS_OFF, QMS_10KHZ );
		tmMap.dft_ee_cfg.b.ee_dft_cp_en = 0;	//Disnable charge pump control overwrite and enable input
		tmMap.dft_ee_cfg.b.ee_dft_cp_dac = 0;	//Charge pump DAC input
		tmMap.dft_ee_cfg.b.asel_eeprom = 0;		//turn off the mux equivalent of the hvamp to NC0
		//tmMap.dft_ee_cfg.b.ee_hvamp_atb = 0;	//send buffer HV CP signal to analog test bus 
		tmMap.ana_test0.b.amux_en = 0;			//Disable all analog mux 
		serial.write(tmMap.ana_test0);
		serial.write(tmMap.dft_ee_cfg);
		serial.run();
		//End Measure HVPulse voltage

		if(0)
		{
			serial.read(tmMap.dft_ee_cfg);
			serial.run();
			serial.dequeue(temp_read_result);

			FOR_EACH_SITE(site)
			{
				int asel_eeprom =		(temp_read_result[site] & 0x38000000) >> 27;

				etsprintf("\n\nHVPulse_Check %d\n",site);
				etsprintf("\nasel_eeprom = %d", asel_eeprom);
			}
		}

		bool hvpulse_out_debug = FALSE;
		if(hvpulse_out_debug) //Debug - Send HVPULSE signal to nFLT 
		{		
			//tmMap.dft_ee_cfg.b.ee_hvamp_atb = 1;	//send buffer HV CP signal to analog test bus 
			tmMap.ana_test0.b.amux_en = 1;			//Enable analog mux 0 - NC0 
			//serial.write(tmMap.dft_ee_cfg);
			serial.write(tmMap.ana_test0);
			serial.run();
		}
	}
	else
	{
		DSIndex++;
		SetSubTestNumber(SubTestNmbr[DSIndex]);
	}
	return SUCCESS;
}


	//DEBUG: test to see if I can write
	//if(0)
	//{
	//	site = 0;

	//	int EE0_addr = 0;
	//	int EE0_trim_0 = 0x0;
	//	int EE0_trim_1 = 0x0;
	//	int EE0_trim_2 = 0x0;
	//	int EE0_trim_3 = 0x0;
	//	int EE0_trim_4 = 0x0;//(		(ms_trim_cfg0[site].b.i2c_spi_sel & 0xFFFF)<<31			| (ms_trim_cfg0[site].b.pll_n & 0xFFFF)<<26 | \
	//							(ms_trim_cfg0[site].b.rco_rint & 0xFFFF)<<21			| (ms_trim_cfg0[site].b.rco_iosc & 0xFFFF)<<14 | \
	//							(ms_trim_cfg0[site].b.vref_1p8d & 0xFFFF)<<12			| (ms_trim_cfg0[site].b.vbg & 0xFFFF)<<7 | \
	//							(ms_trim_cfg0[site].b.iref & 0xFFFF)<<3					| (ms_trim_cfg0[site].b.tsd & 0xFFFF));
	//	int EE0_trim_5 = 0x0;
	//	int EE0_trim_6 = 0x0;//(		(ms_dig_cfg[site].b.ee_cp_hv_rise_step_dur & 0xFFFF)<<9	| (ms_dig_cfg[site].b.ee_cp_hv_fall_step_dur & 0xFFFF));
	//	int EE0_trim_7 = 0x0;
	//	lwait(1 MSEC);


	//	int EE0_default_values[8];

	//	EE0_default_values[0] = EE0_trim_0;
	//	EE0_default_values[1] = EE0_trim_1;
	//	EE0_default_values[2] = EE0_trim_2;
	//	EE0_default_values[3] = EE0_trim_3;
	//	EE0_default_values[4] = EE0_trim_4;
	//	EE0_default_values[5] = EE0_trim_5;
	//	EE0_default_values[6] = EE0_trim_6;
	//	EE0_default_values[7] = EE0_trim_7;
	//	
	//	//Make sure EEPROM is NOT in DFT, block, and secded_bpas modes
	//	tmMap.dft_ee_cfg.b.ee0_dft_en = 0;				//Disable DFT functions EE0
	//	tmMap.dft_ee_cfg.b.ee1_dft_en = 0;				//Disable DFT functions EE1
	//	tmMap.dft_ee_cfg.b.ee0_mr_secded_bpas = 0;		//Disable entire word read/write	access on EE0
	//	tmMap.dft_ee_cfg.b.ee1_mr_secded_bpas = 0;		//Disable entire word read/write	access on EE1
	//	tmMap.dft_ee_cfg.b.ee_dft_block_mode = 0;		//return to normal writing mode
	//	serial.write(tmMap.dft_ee_cfg);
	//	serial.run();

	//	tmMap.ee0_ctrl.b.ee0_stndby_en = 0;				//Enable EEPROM 0 by disabling EE0 standby
	//	tmMap.ee1_ctrl.b.ee1_stndby_en = 1;				//Disable EEPROM 1 by enabling EE1 standby
	//	tmMap.clkm_ctrl.b.app_clk_sel = 1;				//choose PLL clock, not RCO, as the EEPROM timing is based off the higher PLL clk.
	//	serial.write(tmMap.ee0_ctrl);
	//	serial.write(tmMap.ee1_ctrl);
	//	serial.write(tmMap.clkm_ctrl);
	//	serial.run();
	//                                               
	//	
	//	for(EE0_addr = 0; EE0_addr<8; EE0_addr++)
	//	{
	//		FOR_EACH_SITE(site)
	//			ms_write_data[site] = EE0_default_values[EE0_addr];
	//		
	//		serial.write((int)(0x3000 + (EE0_addr*4)), ms_write_data);
	//		serial.run();
	//		lwait(ee_burn_wait);
	//	}
	//}