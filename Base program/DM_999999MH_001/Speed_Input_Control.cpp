#include	"includes.h"

//int Motor_Speed_Accuracy(int &DSIndex); //Must be done by bench
int Analog_Range_and_Resolution(int &DSIndex);

//int Motor_Speed_Accuracy(int &DSIndex)
//{
//	//RESULTS_STR I_VBB_SLEEP[3][NUM_SITES];
//	int bad_read_count = 0,
//		site;
//									  //0,8,16,24	1,9,17,25	2,10,18,26	3,11,19,27	4,12,20,28	5,13,21,29	6,14,22,30	7,15,23,31
//	unsigned long NVM_REG_Writes[32] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
//										0x00000000, 0x00000000, 0x00000000, 0x00001B00, 0x00C00000, 0x00000000, 0x00000000, 0x00000000, //Register 11 has extCmdSrc set to 3
//										0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
//										0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};
//
//	Write_NVM_Registers(NVM_REG_Writes);			//Change device to analog mode
//
//	sp100set(VBB1_SPU_GP, SP_FV, 0, SP_30V, SP_1A );	//typically power up VBB on the part to 0V
//	lwait(3 MSEC);
//	sp100set(VBB1_SPU_GP, SP_FV, 12, SP_30V, SP_1A );	//typically power up VBB on the part to 12V
//	lwait(15 MSEC);
//
//	cbitclose(	CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,		//Disconnect OUTX from DPINs
//				CBIT_41_Connect_APU_to_PWM );									//Connect APU to PWM
//	gprclosek(	GPK4_Connect_APU_to_OUTA );										//Connect APU to OUTA
//
//	lwait(1 MSEC); //stop here and try playing with the PWM to see the frequency on OUTA
//
//	if(0)
//	{
//		apu12set(PWM_APU2_GP, APU12_FVAWG, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI ); //Start the awg at 0.5V on NC0
//		apu12awgselect( PWM_APU2_GP, "Analog_Speed_Ramp_AWG", 1, (sizeof(Analog_Speed_Ramp_AWG_Data)/sizeof(double)), 0 );
//		mcurun( Analog_Speed_Ramp_SEQ, MCU_NODIGITAL );	//run pattern
//	}
//
//	//Test Frequency
//	////////////////////////
//	//Cleanup
//
//	apu12set(PWM_APU2_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI ); //Start the awg at 0.5V on NC0
//	
//	cbitopen(	CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,		//Disconnect OUTX from DPINs
//				CBIT_41_Connect_APU_to_PWM );									//Connect APU to PWM
//	gpropenk(	GPK4_Connect_APU_to_OUTA );										//Connect APU to OUTA
//
//	serial.write(0x84, 0xFEED);
//	serial.write(0x84, 0xDACE); 
//	serial.run();
//
//	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
//	serial.run();
//	serial.dequeue(temp_read_result);
//
//	Clear_Customer_Registers();
//
//	return SUCCESS;
//}
int Analog_Range_and_Resolution(int &DSIndex)
{
	//RESULTS_STR I_VBB_SLEEP[3][NUM_SITES];
	int bad_read_count = 0;
		//site;
									  //0,8,16,24	1,9,17,25	2,10,18,26	3,11,19,27	4,12,20,28	5,13,21,29	6,14,22,30	7,15,23,31
	unsigned long NVM_REG_Writes[32] = {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
										0x00000000, 0x00000000, 0x00000000, 0x00001900, 0x00C00000, 0x00000000, 0x00000000, 0x00000000, //Register 11 has extCmdSrc set to 1
										0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
										0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000};

	Write_NVM_Registers(NVM_REG_Writes);			//Change device to analog mode

	sp100set(VBB1_SPU_GP, SP_FV, 0, SP_30V, SP_1A );	//typically power up VBB on the part to 0V
	lwait(3 MSEC);
	sp100set(VBB1_SPU_GP, SP_FV, 12, SP_30V, SP_1A );	//typically power up VBB on the part to 12V
	lwait(15 MSEC);

	cbitclose(	CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,		//Disconnect OUTX from DPINs
				CBIT_41_Connect_APU_to_PWM );									//Connect APU to PWM
	gprclosek(	GPK4_Connect_APU_to_OUTA );										//Connect APU to OUTA

	lwait(1 MSEC); //stop here and try playing with the PWM to see the frequency on OUTA

	if(0)
	{
		apu12set(PWM_APU2_GP, APU12_FVAWG, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI ); //Start the awg at 0.5V on NC0
		apu12awgselect( PWM_APU2_GP, "Analog_Speed_Ramp_AWG", 1, (sizeof(Analog_Speed_Ramp_AWG_Data)/sizeof(double)), 0 );
		mcurun( Analog_Speed_Ramp_SEQ, MCU_NODIGITAL );	//run pattern
	}

	//Test Frequency
	////////////////////////
	//Cleanup

	apu12set(PWM_APU2_GP, APU12_OFF, 0.0, APU12_10V, APU12_100MA, APU12_PIN_TO_VI ); //Start the awg at 0.5V on NC0
	
	cbitopen(	CBIT_8_Disconnect_OUTX_from_buffers_to_use_other_resources,		//Disconnect OUTX from DPINs
				CBIT_41_Connect_APU_to_PWM );									//Connect APU to PWM
	gpropenk(	GPK4_Connect_APU_to_OUTA );										//Connect APU to OUTA

	serial.write(0x84, 0xFEED);
	serial.write(0x84, 0xDACE); 
	serial.run();

	serial.read(tmMap.hw_password_status); //2-in Test Mode, 1-in User Mode, 0-in Application Mode
	serial.run();
	serial.dequeue(temp_read_result);

	Clear_NVM_Registers();

	return SUCCESS;
}