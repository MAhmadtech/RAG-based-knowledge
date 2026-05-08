#include	"includes.h"


// Test Function: RAM_ROM_Verf
ETS_PRGFLOW_FUNC RAM_ROM_Verf( int DSIndex, LPCTSTR TestLabel )
{
	int site;

	CPP_TT_LOGGING(1, 1, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	test_block = RAM_Verification; 

	//Setup and power on device
	gprclosek(	GPK7_Connect_SPU_to_VBB1 ); //connect SPU to VBB1
	cbitclose(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_17_Connect_25K_Resistor_to_1ROSC,							//connect 25K resistor to ROSC
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN, 		//short SENN to SENP
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	//Connect 22uF cap to VBB
				CBIT_49_Connect_VREF_and_VREG_to_GND );

	//APU6gp is connected by default to NC0

	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO ); 
	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	sp100set(VBB1_SPU_GP, SP_FV, 12, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 
	
	lwait(20 MSEC);

//	Test_Mode_Unlock();	Need to fix this later, below is the temporary method
	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();
	lwait(1 MSEC);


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

if(0)
{
	serial.read(tmMap.dig_cfg);
	serial.run();
	serial.dequeue(temp_read_result);

	tmMap.dig_cfg.b.ee_tie_rom_ce_high = 1;
	tmMap.dig_cfg.b.ee_skip_sfsm_rom_bist = 0;
	serial.write(tmMap.dig_cfg); 
	serial.run();

	serial.read(tmMap.dig_cfg);
	serial.run();
	serial.dequeue(temp_read_result);

	sp100set(VBB1_SPU_GP, SP_FV, 0, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 
	
	lwait(20 MSEC);

	sp100set(VBB1_SPU_GP, SP_FV, 12, SP_30V, SP_100MA ); //typically power up VBB on the part to 12V 
	
	lwait(20 MSEC);

//	Test_Mode_Unlock();	Need to fix this later, below is the temporary method
	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();
	lwait(1 MSEC);

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	serial.read(tmMap.dig_cfg);
	serial.run();
	serial.dequeue(temp_read_result);

	lwait(1 MSEC);
}

	serial.read(tmMap.sys_status);		//
	serial.run();
	serial.dequeue(temp_read_result);

	FOR_EACH_SITE(site)
	{
		int vana_ok						=	(temp_read_result[site] & 0x00000001) >> 0;		// [0]			- VREG3.3V OK
		int vio_ok						=	(temp_read_result[site] & 0x00000002) >> 1;		// [1]			- VREG5V OK
		int rco_rosc_open				=	(temp_read_result[site] & 0x00000004) >> 2;		// [2]			- Fault signal. External R is not present or high impedance at ROSC pin
		int rco_rosc_short_vpos_gnd		=	(temp_read_result[site] & 0x00000008) >> 3;		// [3]			- Goes high if ROSC is shorted to ground or VPOS.
		int serial_en					=	(temp_read_result[site] & 0x00000010) >> 4;		// [4]			- To digital test mux
		int rco_rint_sel				=	(temp_read_result[site] & 0x00000020) >> 5;		// [5]			- To dig test mux. Indicates if internal R is selected based on clk_control & iosc_sel.		
		int sfsm_error					=	(temp_read_result[site] & 0x000001C0) >> 6;		// [8:6]		- 0 - startup fsm either running, or finished successfully;
																					   		//				- 1 - Indicates that startup dma was not able to copy trim data, reset should be requested;
																					   		//				- 2 - CPU RAM BIST failed, see sfsm_trans_cnt and sfsm_march_num for more details;
																					   		//				- 3 - PDSP RAM BIST failed, see sfsm_trans_cnt and sfsm_march_num for more details;
																					   		//				- 4 - CPU ROM BIST failed;
																					   		//				- 5 - PDSP ROM BIST failed
		int sfsm_march_num				=	(temp_read_result[site] & 0x00000E00) >> 9;		// [11:9]		- Number of the March when error occurs, valid only if sfsm_error == 2 or 3
		int sfsm_error_type				=	(temp_read_result[site] & 0x00001000) >> 12;	// [12]			- 0 - peripheral error, 
																							//				- 1 - March error, 
																							//				- valid if sfsm_error != 0
		int sfsm_trans_cnt				=	(temp_read_result[site] & 0xFFFF0000) >> 16;	// [31:16]		- address of the corresponding data to the error, valid if sfsm_error!=0


		if(sfsm_error == 0)
			lwait(1 MSEC);

		if(0)
		{
			serial.read(userMap.sw_status);		//
			serial.run();
			serial.dequeue(temp_read_result);

			serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
			serial.run();
			serial.dequeue(temp_read_result);
		}

		//etsprintf("\n\nSYS_STATUS_READ Site %d\n",site);
		//etsprintf("\nvana_ok					= %d", vana_ok);
		//etsprintf("\nvio_ok						= %d", vio_ok);
		//etsprintf("\nrco_rosc_open				= %d", rco_rosc_open);
		//etsprintf("\nrco_rosc_short_vpos_gnd	= %d", rco_rosc_short_vpos_gnd);
		//etsprintf("\nserial_en					= %d", serial_en);
		//etsprintf("\nrco_rint_sel				= %d", rco_rint_sel);
		//etsprintf("\nsfsm_error					= %d", sfsm_error);
		//etsprintf("\nsfsm_march_num				= %d", sfsm_march_num);
		//etsprintf("\nsfsm_error_type			= %d", sfsm_error_type);
		//etsprintf("\nsfsm_trans_cnt				= %d", sfsm_trans_cnt);

		serial.read(tmMap.system_ctrl); 
		serial.run();
		serial.dequeue(temp_read_result);

		int pdsp_restart				=	(temp_read_result[site] & 0x00000001) >> 0;
		int sleep						=	(temp_read_result[site] & 0x00000002) >> 1;
		int cpu_en						=	(temp_read_result[site] & 0x00000004) >> 2;
		int cpu_rst						=	(temp_read_result[site] & 0x00000008) >> 3;

		//etsprintf("\n\nSYSTEM_CTRL_Site %d\n",site);
		//etsprintf("\npdsp_restart				= %d", pdsp_restart);
		//etsprintf("\nsleep						= %d", sleep);
		//etsprintf("\ncpu_en						= %d", cpu_en);
		//etsprintf("\ncpu_rst					= %d", cpu_rst);

		serial.read(tmMap.ftm_ft_en);
		serial.run();
		serial.dequeue(temp_read_result);

		int sfsm_rst_en				=	(temp_read_result[site] & 0x00000020) >> 5;

		msLogResult( site, DSIndex, sfsm_error);
		msLogResult( site, DSIndex+1, cpu_en);
		msLogResult( site, DSIndex+2, sfsm_rst_en);

	}

	DSIndex+=3;
	SetSubTestNumber( SubTestNmbr[DSIndex] );

	lwait(1);

	if(0)
	{
		serial.read(userMap.sw_status);
		serial.run();
		serial.dequeue(temp_read_result);

		serial.read(tmMap.ftm_ft_status);
		serial.run();
		serial.dequeue(temp_read_result);

		serial.read(tmMap.sys_status);		//
		serial.run();
		serial.dequeue(temp_read_result);
	}

	if(0)
	{
		//    _____                _    _____ _____  _    _   ______                     
		//   |  __ \              | |  / ____|  __ \| |  | | |  ____|                    
		//   | |__) |___  __ _  __| | | |    | |__) | |  | | | |__   _ __ _ __ ___  _ __ 
		//   |  _  // _ \/ _` |/ _` | | |    |  ___/| |  | | |  __| | '__| '__/ _ \| '__|
		//   | | \ \  __/ (_| | (_| | | |____| |    | |__| | | |____| |  | | | (_) | |   
		//   |_|  \_\___|\__,_|\__,_|  \_____|_|     \____/  |______|_|  |_|  \___/|_|   
		//                                                                               
		//                                                                               

			int		MPEC_MCAUSE_VALUE[NUM_SITES],
					MEPC_CSR_VALUE[NUM_SITES],
					MEPC_CSR_2_VALUE[NUM_SITES];

			int		REGS_DFT_CTRL0_ADDRESS = 0x2110,
					MCP_RAM_START = 0x0E00;

			serial.read(tmMap.nvm_cfg_0);
			serial.run();
			serial.dequeue(temp_read_result);

			serial.read(tmMap.nvm_cfg_3);
			serial.run();
			serial.dequeue(temp_read_result);

			serial.write((MCP_RAM_START + 0), 	0x13);
			serial.write((MCP_RAM_START + 4), 	0x13);
			serial.write((MCP_RAM_START + 8), 	0x13);
			serial.write((MCP_RAM_START + 12), 	0x13);
			serial.write((MCP_RAM_START + 0), 	0x6F);	
			serial.run();
			lwait(100);
			
			serial.write((REGS_DFT_CTRL0_ADDRESS + 0), 	0x1);
			serial.run();
			lwait(100);
			
			serial.write((MCP_RAM_START + 4), 	0x6F);
			serial.write((MCP_RAM_START + 0), 	0x7B25); //First half
			serial.write((MCP_RAM_START + 0), 	0x1073); //Second half?
			serial.write((MCP_RAM_START + 0), 	0x6F);
			serial.write((MCP_RAM_START + 4), 	0xFFDF); //First half
			serial.write((MCP_RAM_START + 4), 	0xF06F); //Second half?
			serial.run();
			lwait(100);

			serial.write((MCP_RAM_START + 4), 	0x6F);
			serial.write((MCP_RAM_START + 0), 	0x0B35); //First half
			serial.write((MCP_RAM_START + 0), 	0x9073); //Second half?
			serial.write((MCP_RAM_START + 0), 	0x6F);
			serial.write((MCP_RAM_START + 4), 	0xFFDF); //First half
			serial.write((MCP_RAM_START + 4), 	0xF06F); //Second half?
			serial.run();
			lwait(100);

			serial.write((MCP_RAM_START + 4),	0x6F);
			serial.write((MCP_RAM_START + 0),	0x3420); //First half
			serial.write((MCP_RAM_START + 0),	0x25F3); //Second half?
			serial.write((MCP_RAM_START + 0),	0x6F);
			serial.write((MCP_RAM_START + 4), 	0xFFDF); //First half
			serial.write((MCP_RAM_START + 4), 	0xF06F); //Second half?
			serial.run();
			lwait(100);

			serial.write((MCP_RAM_START + 4),	0x6F);
			serial.write((MCP_RAM_START + 0),	0x517);
			serial.write((MCP_RAM_START + 0),	0x6F);
			serial.write((MCP_RAM_START + 4), 	0xFFDF); //First half
			serial.write((MCP_RAM_START + 4), 	0xF06F); //Second half?
			serial.run();
			lwait(100);

			serial.write((MCP_RAM_START + 4),	0x6F);
			serial.write((MCP_RAM_START + 0),	0x00B5);
			serial.write((MCP_RAM_START + 0),	0x2423);
			serial.write((MCP_RAM_START + 0),	0x6F);
			serial.write((MCP_RAM_START + 4), 	0xFFDF); //First half
			serial.write((MCP_RAM_START + 4), 	0xF06F); //Second half?
			serial.run();
			lwait(100);
			
			serial.write((MCP_RAM_START + 4),	0x6F);
			serial.write((MCP_RAM_START + 0),	0x7B20);
			serial.write((MCP_RAM_START + 0),	0x2573);
			serial.write((MCP_RAM_START + 0),	0x6F);
			serial.write((MCP_RAM_START + 4), 	0xFFDF); //First half
			serial.write((MCP_RAM_START + 4), 	0xF06F); //Second half?
			serial.run();
			lwait(100);

			serial.write((MCP_RAM_START + 4),	0x6F);
			serial.write((MCP_RAM_START + 0),	0x7B30);
			serial.write((MCP_RAM_START + 0),	0x25F3);
			serial.write((MCP_RAM_START + 0),	0x6F);
			serial.write((MCP_RAM_START + 4), 	0xFFDF); //First half
			serial.write((MCP_RAM_START + 4), 	0xF06F); //Second half?
			serial.run();
			lwait(100);

			serial.read(MCP_RAM_START + 8);
			serial.run();
			serial.dequeue(temp_read_result);

			FOR_EACH_SITE(site)
			{
				MPEC_MCAUSE_VALUE[site] = temp_read_result[site];
			}
			
			serial.write((MCP_RAM_START + 4),	0x6F);
			serial.write((MCP_RAM_START + 0),	0x7B25);
			serial.write((MCP_RAM_START + 0),	0x1073);
			serial.write((MCP_RAM_START + 0),	0x6F);
			serial.write((MCP_RAM_START + 4), 	0xFFDF); //First half
			serial.write((MCP_RAM_START + 4), 	0xF06F); //Second half?
			serial.run();
			lwait(100);
			
			serial.write((MCP_RAM_START + 4),	0x6F);
			serial.write((MCP_RAM_START + 0),	0x7B35);
			serial.write((MCP_RAM_START + 0),	0x9073);
			serial.write((MCP_RAM_START + 0),	0x6F);
			serial.write((MCP_RAM_START + 4), 	0xFFDF); //First half
			serial.write((MCP_RAM_START + 4), 	0xF06F); //Second half?
			serial.run();
			lwait(100);
				
			serial.write((MCP_RAM_START + 4),	0x6F);
			serial.write((MCP_RAM_START + 0),	0x3410);
			serial.write((MCP_RAM_START + 0),	0x25F3);
			serial.write((MCP_RAM_START + 0),	0x6F);
			serial.write((MCP_RAM_START + 4), 	0xFFDF); //First half
			serial.write((MCP_RAM_START + 4), 	0xF06F); //Second half?
			serial.run();
			lwait(100);
				
				
			serial.write((MCP_RAM_START + 4),	0x6F);
			serial.write((MCP_RAM_START + 0),	0x517);
			serial.write((MCP_RAM_START + 0),	0x6F);
			serial.write((MCP_RAM_START + 4), 	0xFFDF); //First half
			serial.write((MCP_RAM_START + 4), 	0xF06F); //Second half?
			serial.run();
			lwait(100);
				
				
			serial.write((MCP_RAM_START + 4),	0x6F);
			serial.write((MCP_RAM_START + 0),	0x00B5);
			serial.write((MCP_RAM_START + 0),	0x2423);
			serial.write((MCP_RAM_START + 0),	0x6F);
			serial.write((MCP_RAM_START + 4), 	0xFFDF); //First half
			serial.write((MCP_RAM_START + 4), 	0xF06F); //Second half?
			serial.run();
			lwait(100);
				
				
			serial.write((MCP_RAM_START + 4),	0x6F);
			serial.write((MCP_RAM_START + 0),	0x7B20);
			serial.write((MCP_RAM_START + 0),	0x2573);
			serial.write((MCP_RAM_START + 0),	0x6F);
			serial.write((MCP_RAM_START + 4), 	0xFFDF); //First half
			serial.write((MCP_RAM_START + 4), 	0xF06F); //Second half?
			serial.run();
			lwait(100);
				
			serial.write((MCP_RAM_START + 4),	0x6F);
			serial.write((MCP_RAM_START + 0),	0x7B30);
			serial.write((MCP_RAM_START + 0),	0x25F3);
			serial.write((MCP_RAM_START + 0),	0x6F);
			serial.write((MCP_RAM_START + 4), 	0xFFDF); //First half
			serial.write((MCP_RAM_START + 4), 	0xF06F); //Second half?
			serial.run();
			lwait(100);
				
			serial.read(MCP_RAM_START + 8);
			serial.run();
			serial.dequeue(temp_read_result);

			FOR_EACH_SITE(site)
			{
				MEPC_CSR_VALUE[site] = temp_read_result[site];
			}
				
			serial.write((MCP_RAM_START + 4),	0x6F);
			serial.write((MCP_RAM_START + 0),	0x7B25);
			serial.write((MCP_RAM_START + 0),	0x1073);
			serial.write((MCP_RAM_START + 0),	0x6F);
			serial.write((MCP_RAM_START + 4), 	0xFFDF); //First half
			serial.write((MCP_RAM_START + 4), 	0xF06F); //Second half?
			serial.run();
			lwait(100);
			
			serial.write((MCP_RAM_START + 4),	0x6F);
			serial.write((MCP_RAM_START + 0),	0x7B35);
			serial.write((MCP_RAM_START + 0),	0x9073);
			serial.write((MCP_RAM_START + 0),	0x6F);
			serial.write((MCP_RAM_START + 4), 	0xFFDF); //First half
			serial.write((MCP_RAM_START + 4), 	0xF06F); //Second half?
			serial.run();
			lwait(100);
				
			serial.write((MCP_RAM_START + 4),	0x6F);
			serial.write((MCP_RAM_START + 0),	0x3430);
			serial.write((MCP_RAM_START + 0),	0x25F3);
			serial.write((MCP_RAM_START + 0),	0x6F);
			serial.write((MCP_RAM_START + 4), 	0xFFDF); //First half
			serial.write((MCP_RAM_START + 4), 	0xF06F); //Second half?
			serial.run();
			lwait(100);
				
			serial.write((MCP_RAM_START + 4),	0x6F);
			serial.write((MCP_RAM_START + 0),	0x517);
			serial.write((MCP_RAM_START + 0),	0x6F);
			serial.write((MCP_RAM_START + 4), 	0xFFDF); //First half
			serial.write((MCP_RAM_START + 4), 	0xF06F); //Second half?
			serial.run();
			lwait(100);
				
			serial.write((MCP_RAM_START + 4),	0x6F);
			serial.write((MCP_RAM_START + 0),	0x00B5);
			serial.write((MCP_RAM_START + 0),	0x2423);
			serial.write((MCP_RAM_START + 0),	0x6F);
			serial.write((MCP_RAM_START + 4), 	0xFFDF); //First half
			serial.write((MCP_RAM_START + 4), 	0xF06F); //Second half?
			serial.run();
			lwait(100);
				
			serial.write((MCP_RAM_START + 4),	0x6F);
			serial.write((MCP_RAM_START + 0),	0x7B20);
			serial.write((MCP_RAM_START + 0),	0x2573);
			serial.write((MCP_RAM_START + 0),	0x6F);
			serial.write((MCP_RAM_START + 4), 	0xFFDF); //First half
			serial.write((MCP_RAM_START + 4), 	0xF06F); //Second half?
			serial.run();
			lwait(100);
			
			serial.write((MCP_RAM_START + 4),	0x6F);
			serial.write((MCP_RAM_START + 0),	0x7B30);
			serial.write((MCP_RAM_START + 0),	0x25F3);
			serial.write((MCP_RAM_START + 0),	0x6F);
			serial.write((MCP_RAM_START + 4), 	0xFFDF); //First half
			serial.write((MCP_RAM_START + 4), 	0xF06F); //Second half?
			serial.run();
			lwait(100);
			
			serial.read(MCP_RAM_START + 8);
			serial.run();
			serial.dequeue(temp_read_result);

			FOR_EACH_SITE(site)
			{
				MEPC_CSR_2_VALUE[site] = temp_read_result[site];
			}

	}

	if(0)
	{
		sp100set(VBB1_SPU_GP, SP_OFF, 12, SP_30V, SP_100MA );
		lwait(1 MSEC);

			FOR_EACH_SITE(site)
			{
				dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO, site );
				dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
				dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO, site );
				dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on GPBUF (SDS)

				gpropenk(	GPK7_Connect_SPU_to_VBB1 ); //connect SPU to VBB1
				cbitopen(	CBIT_17_Connect_25K_Resistor_to_1ROSC,						//connect 25K resistor to ROSC
							CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN );	//short SENN to SENP
			}
	}
	lwait(1 MSEC);

//if(1)
//{
//	int site, i;
//	bool BIST_Successful = FALSE;
//
//    SetTestNumber( TestNmbr[DSIndex] );
//    SetSubTestNumber( SubTestNmbr[DSIndex] );
//     
//   
//	int	dss_divider = (int)(MASTER_CLOCK_FREQ_50MHZ/(FREQ_50KHZ)); 
//	dpinperiod( dss_divider );	//RLEV: All bits do not get read back from EEPROM when running > 100kHz. 
//
//	cbitclose(	ROSC_to_NC_or_24p9k_K59,
//				VREF_to_NC_or_CAP_K8,
//				nFLT_PIN22_to_NC_or_QMSB_K54);
//	gprclosem(	VBB_PIN11_SPUD_GPM12,
//				VIN_PIN21_APU21_GPM26);
//	gprclosek(	VREF_PIN7_APU7_GPK8,
//				VBIAS_PIN16_APU16_GPK17);
//	lwait(2 MSEC);
//
//	dpinforce( "PWM", "0", DIG_HI_3, DIG_LO );
//	dpinviset( "PWM", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	if(TM_FGRD_pullup == true) //Change Boolean in Continuity
//	{	
//		dpinforce( "GPBUF", "0", DIG_HI_3, DIG_LO );
//		dpinviset( "GPBUF", DPIN_LOAD, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)
//	}
// 
//	sp100set(VBB_SPUD_GP, SP_FV, 20.0, SP_100V, SP_500MA );
//	apu12set(VBIAS_APU16_GP, APU12_FV, 13, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_FV, 5.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VREF_APU7_GP, APU12_FV, 2, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );	// Need this to avoid device dropping out of test mode in PLL test
//	lwait(1 MSEC);
//
//	dpinforce( "PWM", "1", DIG_HI_3, DIG_LO );
//	dpinforce( "GPBUF", "1", DIG_HI_3, DIG_LO );
//	lwait(500);
//	Test_Mode_Unlock();	//RLEV TTR: modify serial.write() to allow for 2 byte writes, can combine TM unlock with following 4 byte writes...
//	lwait(500);
//	tmMap.gpio_out_en.b.io_out_en = 0;				//disable open drain driver on FGRD and nFLT
//	serial.write(tmMap.gpio_out_en);
//	serial.run();
//
//	serial.read(tmMap.hw_password_ctrl); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
//	if (temp_read_result[0] != 1) 
//		lwait(1);
//
//
//	
//	tmMap.per_enable.b.pdsp_en = 0; // disable PDSP (Programmable DSP)
//	tmMap.per_enable.b.i2c_en = 1;	// Keep I2C enabled
//	serial.write(tmMap.per_enable);
//	serial.run(); 
//
//	//set mem_ws_cfg register to 0
//	tmMap.mem_ws_cfg.b.ws_cpu_rom = 0;		
//	tmMap.mem_ws_cfg.b.ws_cpu_ram = 0;		
//	tmMap.mem_ws_cfg.b.ws_pdsp_rom = 0;	
//	tmMap.mem_ws_cfg.b.ws_pdsp_ram = 0;	
//	serial.write(tmMap.mem_ws_cfg);
//	serial.run(); 
//	
//	//enable auto-increment 
//	tmMap.i2c_cfg.b.i2c_activation_sda_dr = 0x3;	//Default to 0x3
//	tmMap.i2c_cfg.b.i2c_activation_en = 0x1;		//Default to 0x1
//	tmMap.i2c_cfg.b.auto_inc_en = 0x1;				//Enable continuous auto mode
//	tmMap.i2c_cfg.b.i2c_slv_addr = 0x55;			//Default to 0x55
//	serial.write(tmMap.i2c_cfg);
//	serial.run();  
//
//
//	//for(i=0; i<=3; i++)  //Loop through the 4 RAM/ROM BISTs
//	//{
//		//CPU_RAM_CHECK	= 0,
//		//PDSP_RAM_CHECK = 1,
//		//CPU_ROM_CHECK	= 2,
//		//PDSP_ROM_CHECK = 3
//	
//		i = 1;  //For running specific BIST
//
//		//Reset the CPU		
//		tmMap.dft_ctrl0.b.cpu_rst = 1;		
//		tmMap.dft_ctrl0.b.cpu_en = 0;
//		serial.write(tmMap.dft_ctrl0);
//		serial.run(); 
//		
//		//load the BIST program
//		switch( i )
//		{
//			case CPU_RAM_CHECK: 
//				mcurun( MCU_NOANALOG, "CPU_RAM_BIST" );
//				//debug for reading back RAM contents
//					//serial.read((int)0x1200);
//					//serial.run();
//					//serial.dequeue(temp_read_result);
//
//					//serial.read((int)0x1204);
//					//serial.run();
//					//serial.dequeue(temp_read_result);
//					//serial.read((int)0x1208);
//					//serial.run();
//					//serial.dequeue(temp_read_result);
//					//serial.read((int)0x120C);
//					//serial.run();
//					//serial.dequeue(temp_read_result);
//					//serial.read((int)0x1210);
//					//serial.run();
//					//serial.dequeue(temp_read_result);
//					//serial.read((int)0x1214);
//					//serial.run();
//					//serial.dequeue(temp_read_result);
//					//serial.read((int)0x1218);
//					//serial.run();
//					//serial.dequeue(temp_read_result);
//
//					//serial.read((int)0x129E);
//					//serial.run();
//					//serial.dequeue(temp_read_result);
//					//serial.read((int)0x12A2);
//					//serial.run();
//					//serial.dequeue(temp_read_result);
//
//					//serial.read((int)0x12D4);
//					//serial.run();
//					//serial.dequeue(temp_read_result);
//					//serial.read((int)0x12D8);
//					//serial.run();
//					//serial.dequeue(temp_read_result);
//					//serial.read((int)0x12DC);
//					//serial.run();
//					//serial.dequeue(temp_read_result);
//					//serial.read((int)0x12E0);
//					//serial.run();
//					//serial.dequeue(temp_read_result);
//					//serial.read((int)0x12E4);
//					//serial.run();
//					//serial.dequeue(temp_read_result);
//
//				//end debug
//
//				lwait(1 MSEC);
//				break;	
//			
//			case PDSP_RAM_CHECK:
//					mcurun( MCU_NOANALOG, "PDSP_RAM_BIST" );
//					lwait(1 MSEC);
//				break;
//			
//			case CPU_ROM_CHECK:
//				mcurun( MCU_NOANALOG, "CPU_ROM_BIST" );
//				lwait(1 MSEC);
//				break;
//
//			case PDSP_ROM_CHECK:
//				mcurun( MCU_NOANALOG, "PDSP_ROM_BIST" );
//				lwait(1 MSEC);
//				break;
//			default: 
//				lwait(1 MSEC);
//		}
//		
//		//Configure code patcher in order to allow CPU execute BIST program loaded in RAM:
//		tmMap.code_patch_addr0.b.addr = 0x4080;	//Initial PC value for execution	
//		serial.write(tmMap.code_patch_addr0);
//		serial.run(); 
//		tmMap.code_patch_ch_en.b.patch_en = 1;	//Enable channel of the patcher
//		serial.write(tmMap.code_patch_ch_en);
//		serial.run(); 
//		tmMap.per_enable.b.code_patch_en = 1;	//Enable patcher by itself
//		serial.write(tmMap.per_enable);
//		serial.run(); 
//
//		tmMap.swStatus.b.sw_status = 0xFFFFFFFF; //By this code we can check if our BIST is hunged up
//		serial.write(tmMap.swStatus);
//		serial.run(); 
//
//		//Enable the CPU		
//		tmMap.dft_ctrl0.b.cpu_rst = 0;		
//		tmMap.dft_ctrl0.b.cpu_en = 1;
//		serial.write(tmMap.dft_ctrl0);
//		serial.run(); 
//
//		lwait(2 MSEC); //Wait for BIST to finish. Longest it should take is 53.2us for the CPU ROM
//		
//		//Check sw_status to verify BIST finishes and compare to successful values
//		serial.read(tmMap.swStatus);  
//		serial.run();
//		serial.dequeue(temp_read_result);
//		
//		FOR_EACH_SITE(site)
//		{
//			switch( i )
//			{
//				case CPU_RAM_CHECK:
//					if (temp_read_result[site] == 0xC)
//						BIST_Successful = TRUE;
//					msLogResult(site, DSIndex,  BIST_Successful);	// log if CPU RAM BIST_Successful
//					break;	
//				
//				case PDSP_RAM_CHECK:
//					if (temp_read_result[site] == 0xC)
//						BIST_Successful = TRUE;
//					msLogResult(site, DSIndex+1,  BIST_Successful);	// log if PDSP RAM BIST_Successful
//					break;
//				
//				case CPU_ROM_CHECK:
//					if (temp_read_result[site] == 0xA6976A8C)
//						BIST_Successful = TRUE;
//					msLogResult(site, DSIndex+2,  BIST_Successful);	// log if CPU ROM BIST_Successful
//					break;
//
//				case PDSP_ROM_CHECK:
//					if (temp_read_result[site] == 0x0365870C)
//						BIST_Successful = TRUE;
//					msLogResult(site, DSIndex+3,  BIST_Successful);	// log if PDSP ROM BIST_Successful
//					break;
//				default: 
//					lwait(1 MSEC);
//			}
//		}
//
//		if(fastBin()) return( msSiteStat( MS_ALL ) );
//	//}  //End Loop through the 4 RAM/ROM BISTs
//
//     ___ _    ___   _   _  _   _   _ ___ 
//    / __| |  | __| /_\ | \| | | | | | _ \
//   | (__| |__| _| / _ \| .` | | |_| |  _/
//    \___|____|___/_/ \_\_|\_|  \___/|_|  
//                                         

	sp100set(VBB1_SPU_GP, SP_FV, 0, SP_30V, SP_100MA ); //Set the voltage to 0
	lwait(500);
	sp100set(VBB1_SPU_GP, SP_OFF, 0, SP_30V, SP_100MA ); //Turn off SPU

	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO, site );
	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//Pullup on PWM (SCK) 
	dpinforce( "GPBUF", "-", DIG_HI_3, DIG_LO );
	dpinviset( "GPBUF", DPIN_OFF, DIG_HI_3, DPIN_8V, DPIN_512UA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDS)

	gpropenk(	GPK7_Connect_SPU_to_VBB1 );									//disconnect SPU from VBB1
	cbitopen(	CBIT_7_GND_to_SENN_Need_to_close_CBIT_12_as_Well,
				CBIT_12_Disconnect_SENP_and_SENN_from_DPINs_and_connect_to_other_resources,
				CBIT_17_Connect_25K_Resistor_to_1ROSC,							//connect 25K resistor to ROSC
				CBIT_33_Connect_a_100Ohm_resistor_between_SENP_and_SENN, 		//short SENN to SENP
				//CBIT_36_Connect_VBB1_to_22uF_Cap_Disconnect_VBB1_From_VBB2,	//Connect 22uF cap to VBB
				CBIT_49_Connect_VREF_and_VREG_to_GND);
				//	dpinviset( "PWM", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on PWM (SCK) 
//	dpinviset( "GPBUF", DPIN_OFF, DIG_HI_1p8, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, MS_ALL );	//Pullup on GPBUF (SDI) 
//	dpinforce( "PWM", "-", DIG_HI_1p8, DIG_LO );
//	dpinforce( "GPBUF", "-", DIG_HI_1p8, DIG_LO );
//	apu12set(VREF_APU7_GP, APU12_FV, 0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VBIAS_APU16_GP, APU12_FV, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_FV, 0.0, SP_100V, SP_100MA );
//	lwait(1 MSEC);
//	apu12set(VREF_APU7_GP, APU12_OFF, 0.0, APU12_3p6V, APU12_200MA, APU12_PIN_TO_VI );
//	apu12set(VIN_APU21_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	apu12set(VBIAS_APU16_GP, APU12_OFF, 0.0, APU12_30V, APU12_100MA, APU12_PIN_TO_VI );
//	sp100set(VBB_SPUD_GP, SP_OFF, 0.0, SP_100V, SP_100MA );
//
//	lwait (3 MSEC);
//
//	cbitopen(	ROSC_to_NC_or_24p9k_K59,
//				VREF_to_NC_or_CAP_K8,
//				nFLT_PIN22_to_NC_or_QMSB_K54);
//	gpropenm(	VBB_PIN11_SPUD_GPM12,
//				VIN_PIN21_APU21_GPM26);
//	gpropenk(	VBIAS_PIN16_APU16_GPK17,
//				VREF_PIN7_APU7_GPK8);
//	lwait(2 MSEC); 
//     
//
//}
//
    CPP_TT_LOGGING(1, 0, DSIndex); // CPP_TT_LOGGING(subtest_code, overall_code, ds_index) See funtion for notes on operation. 

	return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC
