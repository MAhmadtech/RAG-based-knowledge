#pragma once

#define	TEST_WRITE		TRUE
#define	USER_WRITE		FALSE

#define I2C_SLAVE_ADDRESS	0x55
#define	I2C_ADDRESS(a)		((a) << 21)
#define	I2C_WRITE_BIT		0x0					// 0 = Write; 1 = read
#define I2C_READ_BIT		(0x1 << 28)

#define MAX_QUEUED_I2C		40					// maximum number of queued I2C transactions

#define SPI_NODE_ADDRESS	0x2
#define	SPI_ADDRESS(a)		((a) << 21)
#define	SPI_WRITE_BIT		0x0					// 0 = Write; 1 = read
#define SPI_READ_BIT		(0x1 << 28)

#define MAX_QUEUED_SPI		20					// maximum number of queued SPI transactions

#define	HIZ_ALLSITES		0xFF	//bit-value/index = 0xFF: All site's bits = Z
#define	ONE_ALLSITES		0x55	//bit-value/index = 0x55: All site's bits = 1
#define	ZERO_ALLSITES		0x00	//bit-value/index = 0x00: All site's bits = 0

typedef	struct registerDefaults_s
{
	CAS		cas;
	int		registerSet;
	unsigned long	address;
	unsigned long	content;
	unsigned long	address_SPI;
	unsigned long	content_SPI;

} registerDefaults;

typedef	struct registerDefaultsspi_s
{
	CAS		cas;
	int		registerSet;
	unsigned long	address;
	unsigned long	content;
} registerDefaultsspi;

unsigned long	get_register_default( int regNo, int regType = USER_WRITE );

typedef union serialFrame_s			// layout of the generic serial frame...
{
	struct frame_s
	{
		//for 999999 I2C: R/W, AE, DE, N/ACK bits handled by I/O functions
		unsigned long	content:32;
		unsigned long	_address:14;		// the container unions manage this field
		unsigned long	_ecc:6;				// the container unions manage this field
		unsigned long	_parity:1;			// the container unions manage this field
		
	} fields;
	unsigned long		w;
} serialFrame;

typedef union SPIFrame_s					// layout of the generic SPI frame...
{
	struct spi_frame_s
	{
		//for 999999 SPI
		unsigned long	_CRCChecksum:5;		// serial SPI I/O functions manage this field
		unsigned long	content:16;
		unsigned long	_address:14;		// the container unions manage this field
		unsigned long	_CMD:2;				// serial I/O functions manage this field
		unsigned long	_nodeAddress:2;		// the container unions manage this field

	} fields;
	unsigned long		w;
} SPIFrame;

// These includes need to be after any definitions and/or declarations used by them.  For
// example, since they use the <serialFrame> structure/datatype, they must come after the
// definition of <serialFrame>.

#include "EEPorts.h"

#include "UserPorts.h"
#include "SPIUserPorts.h"

#include "TestModePorts.h"
#include "SPITestModePorts.h"

class CSerialIO
{
public:	// Functions...
	CSerialIO(); // constructor
   ~CSerialIO(); // destructor


	int write( sw_status						regData ) { return write( regData.frame, false ); }
	int write( ref_cmd							regData ) { return write( regData.frame, false ); }
	int write( brake_ctrl						regData ) { return write( regData.frame, false ); }
	int write( spi_cfg0							regData ) { return write( regData.frame, false ); }
	int write( spi_cfg1							regData ) { return write( regData.frame, false ); }
	int write( hw_password_ctrl					regData ) { return write( regData.frame, false ); }	

	//-----------------------------------------------------------------------------------------------------------------

	//	Queue a write of a Trim register (to all sites)...
	//
	//

	int write( prod_track_0						regData ) { return write( regData.frame, false ); }
	int write( prod_track_1						regData ) { return write( regData.frame, false ); }
	int write( prod_track_2						regData ) { return write( regData.frame, false ); }
	int write( dut_id_cfg						regData ) { return write( regData.frame, false ); }
	int write( trim_cfg0_usr					regData ) { return write( regData.frame, false ); }
	int write( trim_cfg1_usr					regData ) { return write( regData.frame, false ); }	
	int write( dig_cfg_trim						regData ) { return write( regData.frame, false ); }
	int write( factory_cfg						regData ) { return write( regData.frame, false ); }		

	//-----------------------------------------------------------------------------------------------------------------

	//	Queue a write of a EEprom register (to all sites)...
	//
	//

	int write( ee0_reg0							regData ) { return write( regData.frame, false ); }
	int write( ee0_reg1							regData ) { return write( regData.frame, false ); }
	int write( ee0_reg2							regData ) { return write( regData.frame, false ); }
	int write( ee0_reg3							regData ) { return write( regData.frame, false ); }
	int write( ee0_reg4							regData ) { return write( regData.frame, false ); }
	int write( ee1_reg0							regData ) { return write( regData.frame, false ); }					
	int write( ee1_reg1							regData ) { return write( regData.frame, false ); }
	int write( ee1_reg2							regData ) { return write( regData.frame, false ); }
	int write( ee1_reg3							regData ) { return write( regData.frame, false ); }
	int write( ee1_reg4							regData ) { return write( regData.frame, false ); }
	int write( ee1_reg5							regData ) { return write( regData.frame, false ); }
	int write( ee1_reg6							regData ) { return write( regData.frame, false ); }
	int write( ee1_reg7							regData ) { return write( regData.frame, false ); }
	int write( ee1_reg8							regData ) { return write( regData.frame, false ); }
	int write( ee1_reg9							regData ) { return write( regData.frame, false ); }
	int write( ee1_reg10						regData ) { return write( regData.frame, false ); }
	int write( ee1_reg11						regData ) { return write( regData.frame, false ); }
	int write( ee1_reg12						regData ) { return write( regData.frame, false ); }
	int write( ee1_reg13						regData ) { return write( regData.frame, false ); }
	int write( ee1_reg14						regData ) { return write( regData.frame, false ); }
	int write( ee1_reg15						regData ) { return write( regData.frame, false ); }
	int write( ee1_reg16						regData ) { return write( regData.frame, false ); }
	int write( ee1_reg17						regData ) { return write( regData.frame, false ); }
	int write( ee1_reg18						regData ) { return write( regData.frame, false ); }
	int write( ee1_reg19						regData ) { return write( regData.frame, false ); }
	int write( ee1_reg20						regData ) { return write( regData.frame, false ); }
	int write( ee1_reg21						regData ) { return write( regData.frame, false ); }
	int write( ee1_reg22						regData ) { return write( regData.frame, false ); }
	int write( ee1_reg23						regData ) { return write( regData.frame, false ); }
	int write( ee1_reg24						regData ) { return write( regData.frame, false ); }
	int write( ee1_reg25						regData ) { return write( regData.frame, false ); }
	int write( ee1_reg26						regData ) { return write( regData.frame, false ); }
	int write( ee1_reg27						regData ) { return write( regData.frame, false ); }
	int write( ee1_reg28						regData ) { return write( regData.frame, false ); }
	int write( ee1_reg29						regData ) { return write( regData.frame, false ); }
	int write( ee1_reg30						regData ) { return write( regData.frame, false ); }
	int write( ee1_reg31						regData ) { return write( regData.frame, false ); }

	// Queue a write of a TESTMODE register (to all sites)...
	//
	//	Eaxmple:
	//
	//		tmMap.mask.b.tm_por_dis_msk = false;
	//		tmMap.mask.b.tm_oc_fault_msk =
	//			tmMap.mask.b.tm_ee_fault_msk =
	//			tmMap.mask.b.tm_ot_fault_msk =
	//			tmMap.mask.b.tm_se_fault_msk =
	//			tmMap.mask.b.tm_vpos_ov_msk =
	//			tmMap.mask.b.tm_slow_wdclk_dis_msk = true;
	//		serial.write( tmMap.mask );
	//		serial.run();
	//

		int write( ee1_status				regData ) {return write ( regData.frame, true ); }
		int write( ee1_ctrl					regData ) {return write ( regData.frame, true ); }
		int write( hw_password_status		regData ) {return write ( regData.frame, true ); }
		int write( hw_revision				regData ) {return write ( regData.frame, true ); }
		int write( trim_cfg0				regData ) {return write ( regData.frame, true ); }
		int write( trim_cfg1				regData ) {return write ( regData.frame, true ); }
		int write( dig_cfg					regData ) {return write ( regData.frame, true ); }
		int write( device_cfg				regData ) {return write ( regData.frame, true ); }
		int write( sine_ctrl				regData ) {return write ( regData.frame, true ); }
		int write( pwm_dt_cfg				regData ) {return write ( regData.frame, true ); }
		int write( pwm_period_cfg			regData ) {return write ( regData.frame, true ); }
		int write( pwm_cfg					regData ) {return write ( regData.frame, true ); }
		int write( pwm_ph_ctrl				regData ) {return write ( regData.frame, true ); }
		int write( pwm_del_c_ctrl			regData ) {return write ( regData.frame, true ); }
		int write( pwm_del_b_ctrl			regData ) {return write ( regData.frame, true ); }
		int write( pwm_del_a_ctrl			regData ) {return write ( regData.frame, true ); }
		int write( pwm_comp1a				regData ) {return write ( regData.frame, true ); }
		int write( pwm_comp2a				regData ) {return write ( regData.frame, true ); }
		int write( pwm_comp1b				regData ) {return write ( regData.frame, true ); }
		int write( pwm_comp2b				regData ) {return write ( regData.frame, true ); }
		int write( pwm_comp1c				regData ) {return write ( regData.frame, true ); }
		int write( pwm_comp2c				regData ) {return write ( regData.frame, true ); }
		int write( msg_cfg					regData ) {return write ( regData.frame, true ); }
		int write( msq_amcs_ctrl			regData ) {return write ( regData.frame, true ); }
		int write( msq_cmdr0				regData ) {return write ( regData.frame, true ); }
		int write( msq_cmdr1				regData ) {return write ( regData.frame, true ); }
		int write( msq_vbb					regData ) {return write ( regData.frame, true ); }
		int write( msq_vcmd					regData ) {return write ( regData.frame, true ); }
		int write( msq_vtemp				regData ) {return write ( regData.frame, true ); }
		int write( msq_vntc					regData ) {return write ( regData.frame, true ); }
		int write( msq_vos					regData ) {return write ( regData.frame, true ); }
		int write( irqm_cpu_it_pend			regData ) {return write ( regData.frame, true ); }
		int write( irqm_pdsp_it_pend		regData ) {return write ( regData.frame, true ); }
		int write( irqm_cpu_it_en			regData ) {return write ( regData.frame, true ); }
		int write( irqm_cpu_it_en_set		regData ) {return write ( regData.frame, true ); }
		int write( irqm_cpu_it_en_clr		regData ) {return write ( regData.frame, true ); }
		int write( irqm_pdsp_it_en			regData ) {return write ( regData.frame, true ); }
		int write( irqm_it_req				regData ) {return write ( regData.frame, true ); }
		int write( ftm_ft_status			regData ) {return write ( regData.frame, true ); }
		int write( ftm_ft_en				regData ) {return write ( regData.frame, true ); }
		int write( fg_nflt_ctrl				regData ) {return write ( regData.frame, true ); }
		int write( code_patch_addr			regData ) {return write ( regData.frame, true ); }
		int write( code_patch_data			regData ) {return write ( regData.frame, true ); }
		int write( adc_cfg					regData ) {return write ( regData.frame, true ); }
		int write( adc_ctrl					regData ) {return write ( regData.frame, true ); }
		int write( adc_result				regData ) {return write ( regData.frame, true ); }
		int write( per_enable				regData ) {return write ( regData.frame, true ); }
		int write( per_enable_set			regData ) {return write ( regData.frame, true ); }
		int write( per_enable_clr			regData ) {return write ( regData.frame, true ); }
		int write( pin_ctrl					regData ) {return write ( regData.frame, true ); }
		int write( system_ctrl				regData ) {return write ( regData.frame, true ); }
		int write( watchdog_ctrl			regData ) {return write ( regData.frame, true ); }
		int write( sys_status				regData ) {return write ( regData.frame, true ); }
		int write( ana_cfg					regData ) {return write ( regData.frame, true ); }
		int write( sys_timer_cfg			regData ) {return write ( regData.frame, true ); }
		int write( sys_timer				regData ) {return write ( regData.frame, true ); }
		int write( ipd_ctrl0				regData ) {return write ( regData.frame, true ); }
		int write( ipd_status0				regData ) {return write ( regData.frame, true ); }
		int write( bemf_ctrl				regData ) {return write ( regData.frame, true ); }
		int write( bemf_mux					regData ) {return write ( regData.frame, true ); }
		int write( bemf_status0				regData ) {return write ( regData.frame, true ); }
		int write( vds_cfg					regData ) {return write ( regData.frame, true ); }
		int write( sag_cfg					regData ) {return write ( regData.frame, true ); }
		int write( ee_timing				regData ) {return write ( regData.frame, true ); }
		int write( ee0_status				regData ) {return write ( regData.frame, true ); }
		int write( ee0_ctrl					regData ) {return write ( regData.frame, true ); }
		int write( ana_test0				regData ) {return write ( regData.frame, true ); }
		int write( ana_test1				regData ) {return write ( regData.frame, true ); }
		int write( ana_test2				regData ) {return write ( regData.frame, true ); }
		int write( ana_test3				regData ) {return write ( regData.frame, true ); }
		int write( dft_dmux_in				regData ) {return write ( regData.frame, true ); }
		int write( dft_ctrl0				regData ) {return write ( regData.frame, true ); }
		int write( dft_dmux					regData ) {return write ( regData.frame, true ); }
		int write( dft_ee_cfg				regData ) {return write ( regData.frame, true ); }
		int write( dft_ee0_bist				regData ) {return write ( regData.frame, true ); }
		int write( dft_ee0_bist_data		regData ) {return write ( regData.frame, true ); }
		int write( dft_ee1_bist				regData ) {return write ( regData.frame, true ); }
		int write( dft_ee1_bist_data		regData ) {return write ( regData.frame, true ); }
		int write( clkm_ctrl				regData ) {return write ( regData.frame, true ); }
		int write( timer_cfg				regData ) {return write ( regData.frame, true ); }
		int write( timer_txx_mux_src		regData ) {return write ( regData.frame, true ); }
		int write( timer_txx_pwm_mux_src	regData ) {return write ( regData.frame, true ); }
		int write( timer_txx_match			regData ) {return write ( regData.frame, true ); }
		int write( timer_status				regData ) {return write ( regData.frame, true ); }
		int write( timer_cnt				regData ) {return write ( regData.frame, true ); }
		int write( timer_cnt_buf			regData ) {return write ( regData.frame, true ); }
		int write( stimer0_cfg				regData ) {return write ( regData.frame, true ); }
		int write( i2c_cfg					regData ) {return write ( regData.frame, true ); }
		int write( i2c_ctrl					regData ) {return write ( regData.frame, true ); }
		int write( i2c_status				regData ) {return write ( regData.frame, true ); }
		int write( extpwm_cfg				regData ) {return write ( regData.frame, true ); }
		int write( extpwm_min_period		regData ) {return write ( regData.frame, true ); }
		int write( extpwm_max_period		regData ) {return write ( regData.frame, true ); }
		int write( extpwm_demod_width		regData ) {return write ( regData.frame, true ); }
		int write( extpwm_demod_period		regData ) {return write ( regData.frame, true ); }
		int write( extpwm_demod_extra		regData ) {return write ( regData.frame, true ); }
		int write( extpwm_status			regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_0				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_1				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_2				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_3				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_4				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_5				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_6				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_7				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_8				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_9				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_10				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_11				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_12				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_13				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_14				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_15				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_16				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_17				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_18				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_19				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_20				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_21				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_22				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_23				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_24				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_25				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_26				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_27				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_28				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_29				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_30				regData ) {return write ( regData.frame, true ); }
		int write( nvm_cfg_31				regData ) {return write ( regData.frame, true ); }


	// Queue a write of a set of NUM_SITES User registers (different <contents> in each is possible/supported)...
	//
	//	Eaxmple:
	//
	//		user indivWrites[NUM_SITES];
	//		
	//		FOR_EACH_SITE( site )
	//			indivWrites[site].bcom.VTL = site + 4;
	//		serial.write( indivWrites );
	//		serial.run();
	//

	int write( sw_status							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ref_cmd								*regData ) { return write( (serialFrame *)regData, false ); }
	int write( brake_ctrl							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( spi_cfg0								*regData ) { return write( (serialFrame *)regData, false ); }
	int write( spi_cfg1								*regData ) { return write( (serialFrame *)regData, false ); }
	int write( hw_password_ctrl						*regData ) { return write( (serialFrame *)regData, false ); }

	// Queue a write of a set of NUM_SITES Trim registers (different <contents> in each is possible/supported)...
	//
	//

	int write( prod_track_0							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( prod_track_1							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( prod_track_2							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( dut_id_cfg							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( trim_cfg0_usr						*regData ) { return write( (serialFrame *)regData, false ); }
	int write( trim_cfg1_usr						*regData ) { return write( (serialFrame *)regData, false ); }
	int write( dig_cfg_trim							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( factory_cfg							*regData ) { return write( (serialFrame *)regData, false ); }

	// Queue a write of a set of NUM_SITES EEPROM registers (different <contents> in each is possible/supported)...
	//
	//

	int write( ee0_reg0								*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee0_reg1								*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee0_reg2								*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee0_reg3								*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee0_reg4								*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg0								*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg1								*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg2								*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg3								*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg4								*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg5								*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg6								*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg7								*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg8								*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg9								*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg10							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg11							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg12							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg13							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg14							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg15							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg16							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg17							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg18							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg19							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg20							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg21							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg22							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg23							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg24							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg25							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg26							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg27							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg28							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg29							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg30							*regData ) { return write( (serialFrame *)regData, false ); }
	int write( ee1_reg31							*regData ) { return write( (serialFrame *)regData, false ); }

	// Queue a write of a set of NUM_SITES TESTMODE registers (different <contents> in each is possible/supported)...
	//
	//	Eaxmple:
	//
	//		fscal calForce[NUM_SITES];
	//		
	//		FOR_EACH_SITE( site )
	//			calForce[site].b.tm_cst_force_val = site;	// sense-amp force cal/value
	//		serial.write( calForce );
	//		serial.run();
	//

		int write( ee1_status				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( ee1_ctrl					*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( hw_password_status		*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( hw_revision				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( trim_cfg0				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( trim_cfg1				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( dig_cfg					*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( device_cfg				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( sine_ctrl				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( pwm_dt_cfg				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( pwm_period_cfg			*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( pwm_cfg					*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( pwm_ph_ctrl				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( pwm_del_c_ctrl			*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( pwm_del_b_ctrl			*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( pwm_del_a_ctrl			*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( pwm_comp1a				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( pwm_comp2a				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( pwm_comp1b				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( pwm_comp2b				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( pwm_comp1c				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( pwm_comp2c				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( msg_cfg					*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( msq_amcs_ctrl			*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( msq_cmdr0				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( msq_cmdr1				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( msq_vbb					*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( msq_vcmd					*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( msq_vtemp				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( msq_vntc					*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( msq_vos					*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( irqm_cpu_it_pend			*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( irqm_pdsp_it_pend		*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( irqm_cpu_it_en			*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( irqm_cpu_it_en_set		*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( irqm_cpu_it_en_clr		*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( irqm_pdsp_it_en			*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( irqm_it_req				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( ftm_ft_status			*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( ftm_ft_en				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( fg_nflt_ctrl				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( code_patch_addr			*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( code_patch_data			*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( adc_cfg					*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( adc_ctrl					*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( adc_result				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( per_enable				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( per_enable_set			*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( per_enable_clr			*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( pin_ctrl					*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( system_ctrl				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( watchdog_ctrl			*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( sys_status				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( ana_cfg					*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( sys_timer_cfg			*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( sys_timer				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( ipd_ctrl0				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( ipd_status0				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( bemf_ctrl				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( bemf_mux					*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( bemf_status0				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( vds_cfg					*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( sag_cfg					*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( ee_timing				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( ee0_status				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( ee0_ctrl					*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( ana_test0				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( ana_test1				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( ana_test2				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( ana_test3				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( dft_dmux_in				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( dft_ctrl0				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( dft_dmux					*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( dft_ee_cfg				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( dft_ee0_bist				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( dft_ee0_bist_data		*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( dft_ee1_bist				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( dft_ee1_bist_data		*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( clkm_ctrl				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( timer_cfg				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( timer_txx_mux_src		*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( timer_txx_pwm_mux_src	*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( timer_txx_match			*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( timer_status				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( timer_cnt				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( timer_cnt_buf			*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( stimer0_cfg				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( i2c_cfg					*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( i2c_ctrl					*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( i2c_status				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( extpwm_cfg				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( extpwm_min_period		*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( extpwm_max_period		*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( extpwm_demod_width		*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( extpwm_demod_period		*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( extpwm_demod_extra		*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( extpwm_status			*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_0				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_1				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_2				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_3				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_4				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_5				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_6				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_7				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_8				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_9				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_10				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_11				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_12				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_13				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_14				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_15				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_16				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_17				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_18				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_19				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_20				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_21				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_22				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_23				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_24				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_25				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_26				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_27				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_28				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_29				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_30				*regData ) { return write ( ( serialFrame *) regData, false ); }
		int write( nvm_cfg_31				*regData ) { return write ( ( serialFrame *) regData, false ); }


	//-----------------------------------------------------------------------------------------------------------------
	// Low-level "generic" functions -- operate on "generic" frame-based calls
	//-----------------------------------------------------------------------------------------------------------------

	int write( serialFrame *frame, bool testMode );													// Queue a write of an array (NUM_SITES wide) of individual frames
	int write( serialFrame frame, bool testMode );													// Queue a write of a common frame to all sites
	int read( serialFrame frame, bool testMode = false );											// Queue a read of frames -- or -- return current TM/shadow value

	int write( unsigned int reg_address, unsigned long *pPayload );							// Queue a write of per-site data
	int write( unsigned int reg_address, unsigned long wData );								// Queue a write of common data


	// Queue a read of a user register...
	//
	int read( sw_status&					regData ) { return read( regData.frame, false ); }
	int read( ref_cmd&						regData ) { return read( regData.frame, false ); }
	int read( brake_ctrl&					regData ) { return read( regData.frame, false ); }
	int read( spi_cfg0&						regData ) { return read( regData.frame, false ); }
	int read( spi_cfg1&						regData ) { return read( regData.frame, false ); }
	int read( hw_password_ctrl&				regData ) { return read( regData.frame, false ); }	

	// Queue a read of a test register...
	//
	int read( prod_track_0&					regData ) { return read( regData.frame, false ); }
	int read( prod_track_1&					regData ) { return read( regData.frame, false ); }
	int read( prod_track_2&					regData ) { return read( regData.frame, false ); }
	int read( dut_id_cfg&					regData ) { return read( regData.frame, false ); }
	int read( trim_cfg0_usr&				regData ) { return read( regData.frame, false ); }
	int read( trim_cfg1_usr&				regData ) { return read( regData.frame, false ); }
	int read( dig_cfg_trim&					regData ) { return read( regData.frame, false ); }
	int read( factory_cfg&					regData ) { return read( regData.frame, false ); }	

	// Queue a read of EEPROM register...
	//
	//int read( status_0&				regData ) { return read( regData.frame, false ); }
	int read( ee0_reg0&						regData ) { return read( regData.frame, false ); }
	int read( ee0_reg1&						regData ) { return read( regData.frame, false ); }
	int read( ee0_reg2&						regData ) { return read( regData.frame, false ); }
	int read( ee0_reg3&						regData ) { return read( regData.frame, false ); }
	int read( ee0_reg4&						regData ) { return read( regData.frame, false ); }
	int read( ee1_reg0&						regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg1&						regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg2&						regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg3&						regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg4&						regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg5&						regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg6&						regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg7&						regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg8&						regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg9&						regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg10&					regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg11&					regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg12&					regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg13&					regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg14&					regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg15&					regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg16&					regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg17&					regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg18&					regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg19&					regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg20&					regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg21&					regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg22&					regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg23&					regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg24&					regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg25&					regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg26&					regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg27&					regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg28&					regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg29&					regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg30&					regData ) { return read( regData.frame, false ); }	
	int read( ee1_reg31&					regData ) { return read( regData.frame, false ); }	

	// Queue a read of a testmode register...
	//

		int read( ee1_status&					regData ) { return read ( regData.frame, false ); }
		int read( ee1_ctrl&						regData ) { return read ( regData.frame, false ); }
		int read( hw_password_status&			regData ) { return read ( regData.frame, false ); }
		int read( hw_revision&					regData ) { return read ( regData.frame, false ); }
		int read( trim_cfg0&					regData ) { return read ( regData.frame, false ); }
		int read( trim_cfg1&					regData ) { return read ( regData.frame, false ); }
		int read( dig_cfg&						regData ) { return read ( regData.frame, false ); }
		int read( device_cfg&					regData ) { return read ( regData.frame, false ); }
		int read( sine_ctrl&					regData ) { return read ( regData.frame, false ); }
		int read( pwm_dt_cfg&					regData ) { return read ( regData.frame, false ); }
		int read( pwm_period_cfg&				regData ) { return read ( regData.frame, false ); }
		int read( pwm_cfg&						regData ) { return read ( regData.frame, false ); }
		int read( pwm_ph_ctrl&					regData ) { return read ( regData.frame, false ); }
		int read( pwm_del_c_ctrl&				regData ) { return read ( regData.frame, false ); }
		int read( pwm_del_b_ctrl&				regData ) { return read ( regData.frame, false ); }
		int read( pwm_del_a_ctrl&				regData ) { return read ( regData.frame, false ); }
		int read( pwm_comp1a&					regData ) { return read ( regData.frame, false ); }
		int read( pwm_comp2a&					regData ) { return read ( regData.frame, false ); }
		int read( pwm_comp1b&					regData ) { return read ( regData.frame, false ); }
		int read( pwm_comp2b&					regData ) { return read ( regData.frame, false ); }
		int read( pwm_comp1c&					regData ) { return read ( regData.frame, false ); }
		int read( pwm_comp2c&					regData ) { return read ( regData.frame, false ); }
		int read( msg_cfg&						regData ) { return read ( regData.frame, false ); }
		int read( msq_amcs_ctrl&				regData ) { return read ( regData.frame, false ); }
		int read( msq_cmdr0&					regData ) { return read ( regData.frame, false ); }
		int read( msq_cmdr1&					regData ) { return read ( regData.frame, false ); }
		int read( msq_vbb&						regData ) { return read ( regData.frame, false ); }
		int read( msq_vcmd&						regData ) { return read ( regData.frame, false ); }
		int read( msq_vtemp&					regData ) { return read ( regData.frame, false ); }
		int read( msq_vntc&						regData ) { return read ( regData.frame, false ); }
		int read( msq_vos&						regData ) { return read ( regData.frame, false ); }
		int read( irqm_cpu_it_pend&				regData ) { return read ( regData.frame, false ); }
		int read( irqm_pdsp_it_pend&			regData ) { return read ( regData.frame, false ); }
		int read( irqm_cpu_it_en&				regData ) { return read ( regData.frame, false ); }
		int read( irqm_cpu_it_en_set&			regData ) { return read ( regData.frame, false ); }
		int read( irqm_cpu_it_en_clr&			regData ) { return read ( regData.frame, false ); }
		int read( irqm_pdsp_it_en&				regData ) { return read ( regData.frame, false ); }
		int read( irqm_it_req&					regData ) { return read ( regData.frame, false ); }
		int read( ftm_ft_status&				regData ) { return read ( regData.frame, false ); }
		int read( ftm_ft_en&					regData ) { return read ( regData.frame, false ); }
		int read( fg_nflt_ctrl&					regData ) { return read ( regData.frame, false ); }
		int read( code_patch_addr&				regData ) { return read ( regData.frame, false ); }
		int read( code_patch_data&				regData ) { return read ( regData.frame, false ); }
		int read( adc_cfg&						regData ) { return read ( regData.frame, false ); }
		int read( adc_ctrl&						regData ) { return read ( regData.frame, false ); }
		int read( adc_result&					regData ) { return read ( regData.frame, false ); }
		int read( per_enable&					regData ) { return read ( regData.frame, false ); }
		int read( per_enable_set&				regData ) { return read ( regData.frame, false ); }
		int read( per_enable_clr&				regData ) { return read ( regData.frame, false ); }
		int read( pin_ctrl&						regData ) { return read ( regData.frame, false ); }
		int read( system_ctrl&					regData ) { return read ( regData.frame, false ); }
		int read( watchdog_ctrl&				regData ) { return read ( regData.frame, false ); }
		int read( sys_status&					regData ) { return read ( regData.frame, false ); }
		int read( ana_cfg&						regData ) { return read ( regData.frame, false ); }
		int read( sys_timer_cfg&				regData ) { return read ( regData.frame, false ); }
		int read( sys_timer&					regData ) { return read ( regData.frame, false ); }
		int read( ipd_ctrl0&					regData ) { return read ( regData.frame, false ); }
		int read( ipd_status0&					regData ) { return read ( regData.frame, false ); }
		int read( bemf_ctrl&					regData ) { return read ( regData.frame, false ); }
		int read( bemf_mux&						regData ) { return read ( regData.frame, false ); }
		int read( bemf_status0&					regData ) { return read ( regData.frame, false ); }
		int read( vds_cfg&						regData ) { return read ( regData.frame, false ); }
		int read( sag_cfg&						regData ) { return read ( regData.frame, false ); }
		int read( ee_timing&					regData ) { return read ( regData.frame, false ); }
		int read( ee0_status&					regData ) { return read ( regData.frame, false ); }
		int read( ee0_ctrl&						regData ) { return read ( regData.frame, false ); }
		int read( ana_test0&					regData ) { return read ( regData.frame, false ); }
		int read( ana_test1&					regData ) { return read ( regData.frame, false ); }
		int read( ana_test2&					regData ) { return read ( regData.frame, false ); }
		int read( ana_test3&					regData ) { return read ( regData.frame, false ); }
		int read( dft_dmux_in&					regData ) { return read ( regData.frame, false ); }
		int read( dft_ctrl0&					regData ) { return read ( regData.frame, false ); }
		int read( dft_dmux&						regData ) { return read ( regData.frame, false ); }
		int read( dft_ee_cfg&					regData ) { return read ( regData.frame, false ); }
		int read( dft_ee0_bist&					regData ) { return read ( regData.frame, false ); }
		int read( dft_ee0_bist_data&			regData ) { return read ( regData.frame, false ); }
		int read( dft_ee1_bist&					regData ) { return read ( regData.frame, false ); }
		int read( dft_ee1_bist_data&			regData ) { return read ( regData.frame, false ); }
		int read( clkm_ctrl&					regData ) { return read ( regData.frame, false ); }
		int read( timer_cfg&					regData ) { return read ( regData.frame, false ); }
		int read( timer_txx_mux_src&			regData ) { return read ( regData.frame, false ); }
		int read( timer_txx_pwm_mux_src&		regData ) { return read ( regData.frame, false ); }
		int read( timer_txx_match&				regData ) { return read ( regData.frame, false ); }
		int read( timer_status&					regData ) { return read ( regData.frame, false ); }
		int read( timer_cnt&					regData ) { return read ( regData.frame, false ); }
		int read( timer_cnt_buf&				regData ) { return read ( regData.frame, false ); }
		int read( stimer0_cfg&					regData ) { return read ( regData.frame, false ); }
		int read( i2c_cfg&						regData ) { return read ( regData.frame, false ); }
		int read( i2c_ctrl&						regData ) { return read ( regData.frame, false ); }
		int read( i2c_status&					regData ) { return read ( regData.frame, false ); }
		int read( extpwm_cfg&					regData ) { return read ( regData.frame, false ); }
		int read( extpwm_min_period&			regData ) { return read ( regData.frame, false ); }
		int read( extpwm_max_period&			regData ) { return read ( regData.frame, false ); }
		int read( extpwm_demod_width&			regData ) { return read ( regData.frame, false ); }
		int read( extpwm_demod_period&			regData ) { return read ( regData.frame, false ); }
		int read( extpwm_demod_extra&			regData ) { return read ( regData.frame, false ); }
		int read( extpwm_status&				regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_0&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_1&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_2&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_3&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_4&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_5&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_6&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_7&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_8&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_9&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_10&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_11&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_12&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_13&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_14&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_15&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_16&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_17&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_18&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_19&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_20&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_21&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_22&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_23&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_24&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_25&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_26&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_27&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_28&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_29&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_30&					regData ) { return read ( regData.frame, false ); }
		int read( nvm_cfg_31&					regData ) { return read ( regData.frame, false ); }

	int read( unsigned int reg_address  );															// Queue a read of register/status

	int run( unsigned long int reg_address, unsigned long *wData, char* analog_seq = NULL );		// Queue a write of per-site data & run
	int run( unsigned long int reg_address, unsigned long wData, char* analog_seq = NULL );			// Queue a write of common data & run
	int run( unsigned long int reg_address, char* analog_seq = NULL );								// Queue a read of register/status & run
	int run( char* analog_seq = NULL, char* vectorSet = NULL );										// run whatever has been enqueued up to now

	UWORD dequeue( unsigned int *pwData );																	// get (next) read-data all sites
	UWORD dequeue( unsigned int *pwData, bool *pwCRCPassed );											// get (next) read_data all sites with parity status
	unsigned int dequeue( int site );																		// get (next) read-data per-site
	unsigned int dequeue( int site, bool *CRCPassed );													// get (next) read-data per-site with parity status

	// Serial-IO error-monitor controllers

	bool CRCMonitor( bool mode );																// set the parity-checking mode, returning what it was before
	bool serialErrMonitor( bool mode );																// set the SE-bit checking mode, returning what it was before

private:	// Functions...
	int queueReset( void );
	void reportCRCError( int site, unsigned int data, int act, int exp );								// report detected parity errors (on read-data -- User register assumed)
	void reportSEError( int site, int frameNo );													// report detected SERIAL ERRORS (from SE flag) -- NOTE: This will increase test-time, as every "run()" needs to be scanned for SE bits

private:	// Data/variables
	static const int	preambleBits		=		2,		//  cycles for SDI & SCK to start transfer of data
						slaveAddressBits	=		7,		//	#of slave address bits
						registerAddressBits	=		14,		//	#of register address bits
						readWriteCtrl		=		3,		//  #of RD/WR* control bits (includes AE & DE bits) (IE address ext & Data ext bits)
						ackLen				=		7,		//  #of ack bits
						writeDataLen		=		32,		//  #of write-data bits
						postambleBits		=		2,		//  cycles for STRn & SCK o end transfer of data [350nS between STRn transitions in vector-set]
														// Total vector-count per block/frame...
						vecsPerFrame	= (preambleBits + slaveAddressBits + registerAddressBits + readWriteCtrl + ackLen + writeDataLen + postambleBits),

						readDataLen			=		32,		//  #of read-data bits
						readAckLen			=		5,		//	#of Ack bits
																				// Total (worst-case) capture vector-count per block/frame...
						capturesPerFrame = (readDataLen + readAckLen ),
						
						RcvData_7_0_loc		=		1,		//start of least significant BYTE in capture data
						RcvData_15_8_loc	=		10,		//start of least significant BYTE in capture data
						RcvData_23_16_loc	=		19,		//start of least significant BYTE in capture data
						RcvData_31_24_loc	=		28,		//start of least significant BYTE in capture data

					 maxIOs = 40,						// #of register read/write blocks in the queuedIO vector-sheet
														//
					 maxDepth = maxIOs*vecsPerFrame;	// Total/maximum vector-count (for all vecblockwrite() frames)
	static const int FFbit =			0,				// Offsets from start of capture to error-bits in every I/O transfer
					 SEbit =			1;
/*					 SEbit =			2,
					 EEbit =			3,
					 OTbit =			4;
*/

	__int64 FIFOin[maxDepth];	// top-down queue image [filled by successive calls to write()/read(), vecblockwrite()'d into "queuedIO" by run()]
	__int64 *pFIFOin;			// pointer to next spot in FIFOin as commands are enqueued [reset to head of FIFOin after run()-ing]
	int queuedCnt;				// count of block that have been enqueued [cleared upon any run()]

	//				_______Writes_________  _______Reads________
	enum access_e { USER_e, TESTMODE_e, REGISTER_e /*, STATUS_e */ };	// status information is accessed through a normal register write.
	access_e accessType[maxDepth];						// per-block IO-type

	__int64 captureStack[maxIOs*capturesPerFrame];		// "raw" capture scratchpad, since all captured bits must be read, then strided to get data
	__int64 *pCaptStack;								// pointer to next dequeue-point in captureStack
	int readDataCnt;									// counter for read commands to be extracted after run()-ing [cleared by run]

	bool CRCMon;										// flag to check read-parity at runtime (assume-to-be User MODE; may need more smarts here later!)
	bool serErrMon;										// flag to check SE bits at runtime -- NOTE: This will increase test-time, as every "run()" needs to be scanned for SE bits

	unsigned int FIFOout[NUM_SITES][maxIOs];			// "cooked" capture-data: per-site and parallelized as words
	BYTE  FIFO_CRC[NUM_SITES][maxIOs];
	bool  FIFO_CRC_Pass[NUM_SITES][maxIOs];				// Parity failures noted here.
	bool  *pFIFO_CRC_Pass[NUM_SITES];					// per-site pointer to next read-word parity status
	unsigned int *pFIFOout[NUM_SITES];					// per-site pointer to next read-word
};

class CSerialIO_SPI
{
public:	// Functions...
	CSerialIO_SPI(); // constructor
   ~CSerialIO_SPI(); // destructor

	//-----------------------------------------------------------------------------------------------------------------
	// High-level "translator" functions -- translate calls of specific registers into "generic" frame-based calls...
	//-----------------------------------------------------------------------------------------------------------------

	//	Queue a write of a SPI User register (to all sites)...
	//
	//

	int write( spi_sw_status				regData ) { return write( regData.frame, true ); }
	int write( spi_ref_cmd					regData ) { return write( regData.frame, true ); }
	int write( spi_brake_ctrl				regData ) { return write( regData.frame, true ); }
	int write( spi_spi_cfg0					regData ) { return write( regData.frame, true ); }
	int write( spi_spi_cfg1					regData ) { return write( regData.frame, true ); }
	int write( spi_password_ctrl			regData ) { return write( regData.frame, true ); }

	// Queue a write of a SPI TESTMODE register (to all sites)...
	//
	//

	int write( spi_ee1_status				regData ) {return write ( regData.frame, true ); }
	int write( spi_ee1_ctrl					regData ) {return write ( regData.frame, true ); }
	int write( spi_hw_password_status		regData ) {return write ( regData.frame, true ); }
	int write( spi_hw_revision				regData ) {return write ( regData.frame, true ); }
	int write( spi_trim_cfg0				regData ) {return write ( regData.frame, true ); }
	int write( spi_trim_cfg1				regData ) {return write ( regData.frame, true ); }
	int write( spi_dig_cfg					regData ) {return write ( regData.frame, true ); }
	int write( spi_device_cfg				regData ) {return write ( regData.frame, true ); }
	int write( spi_sine_ctrl				regData ) {return write ( regData.frame, true ); }
	int write( spi_pwm_dt_cfg				regData ) {return write ( regData.frame, true ); }
	int write( spi_pwm_period_cfg			regData ) {return write ( regData.frame, true ); }
	int write( spi_pwm_cfg					regData ) {return write ( regData.frame, true ); }
	int write( spi_pwm_ph_ctrl				regData ) {return write ( regData.frame, true ); }
	int write( spi_pwm_del_c_ctrl			regData ) {return write ( regData.frame, true ); }
	int write( spi_pwm_del_b_ctrl			regData ) {return write ( regData.frame, true ); }
	int write( spi_pwm_del_a_ctrl			regData ) {return write ( regData.frame, true ); }
	int write( spi_pwm_comp1a				regData ) {return write ( regData.frame, true ); }
	int write( spi_pwm_comp2a				regData ) {return write ( regData.frame, true ); }
	int write( spi_pwm_comp1b				regData ) {return write ( regData.frame, true ); }
	int write( spi_pwm_comp2b				regData ) {return write ( regData.frame, true ); }
	int write( spi_pwm_comp1c				regData ) {return write ( regData.frame, true ); }
	int write( spi_pwm_comp2c				regData ) {return write ( regData.frame, true ); }
	int write( spi_msg_cfg					regData ) {return write ( regData.frame, true ); }
	int write( spi_msq_amcs_ctrl			regData ) {return write ( regData.frame, true ); }
	int write( spi_msq_cmdr0				regData ) {return write ( regData.frame, true ); }
	int write( spi_msq_cmdr1				regData ) {return write ( regData.frame, true ); }
	int write( spi_msq_vbb					regData ) {return write ( regData.frame, true ); }
	int write( spi_msq_vcmd					regData ) {return write ( regData.frame, true ); }
	int write( spi_msq_vtemp				regData ) {return write ( regData.frame, true ); }
	int write( spi_msq_vntc					regData ) {return write ( regData.frame, true ); }
	int write( spi_msq_vos					regData ) {return write ( regData.frame, true ); }
	int write( spi_irqm_cpu_it_pend			regData ) {return write ( regData.frame, true ); }
	int write( spi_irqm_pdsp_it_pend		regData ) {return write ( regData.frame, true ); }
	int write( spi_irqm_cpu_it_en			regData ) {return write ( regData.frame, true ); }
	int write( spi_irqm_cpu_it_en_set		regData ) {return write ( regData.frame, true ); }
	int write( spi_irqm_cpu_it_en_clr		regData ) {return write ( regData.frame, true ); }
	int write( spi_irqm_pdsp_it_en			regData ) {return write ( regData.frame, true ); }
	int write( spi_irqm_it_req				regData ) {return write ( regData.frame, true ); }
	int write( spi_ftm_ft_status			regData ) {return write ( regData.frame, true ); }
	int write( spi_ftm_ft_en				regData ) {return write ( regData.frame, true ); }
	int write( spi_fg_nflt_ctrl				regData ) {return write ( regData.frame, true ); }
	int write( spi_code_patch_addr			regData ) {return write ( regData.frame, true ); }
	int write( spi_code_patch_data			regData ) {return write ( regData.frame, true ); }
	int write( spi_adc_cfg					regData ) {return write ( regData.frame, true ); }
	int write( spi_adc_ctrl					regData ) {return write ( regData.frame, true ); }
	int write( spi_adc_result				regData ) {return write ( regData.frame, true ); }
	int write( spi_per_enable				regData ) {return write ( regData.frame, true ); }
	int write( spi_per_enable_set			regData ) {return write ( regData.frame, true ); }
	int write( spi_per_enable_clr			regData ) {return write ( regData.frame, true ); }
	int write( spi_pin_ctrl					regData ) {return write ( regData.frame, true ); }
	int write( spi_system_ctrl				regData ) {return write ( regData.frame, true ); }
	int write( spi_watchdog_ctrl			regData ) {return write ( regData.frame, true ); }
	int write( spi_sys_status				regData ) {return write ( regData.frame, true ); }
	int write( spi_ana_cfg					regData ) {return write ( regData.frame, true ); }
	int write( spi_sys_timer_cfg			regData ) {return write ( regData.frame, true ); }
	int write( spi_sys_timer				regData ) {return write ( regData.frame, true ); }
	int write( spi_ipd_ctrl0				regData ) {return write ( regData.frame, true ); }
	int write( spi_ipd_status0				regData ) {return write ( regData.frame, true ); }
	int write( spi_bemf_ctrl				regData ) {return write ( regData.frame, true ); }
	int write( spi_bemf_mux					regData ) {return write ( regData.frame, true ); }
	int write( spi_bemf_status0				regData ) {return write ( regData.frame, true ); }
	int write( spi_vds_cfg					regData ) {return write ( regData.frame, true ); }
	int write( spi_sag_cfg					regData ) {return write ( regData.frame, true ); }
	int write( spi_ee_timing				regData ) {return write ( regData.frame, true ); }
	int write( spi_ee0_status				regData ) {return write ( regData.frame, true ); }
	int write( spi_ee0_ctrl					regData ) {return write ( regData.frame, true ); }
	int write( spi_ana_test0				regData ) {return write ( regData.frame, true ); }
	int write( spi_ana_test1				regData ) {return write ( regData.frame, true ); }
	int write( spi_ana_test2				regData ) {return write ( regData.frame, true ); }
	int write( spi_ana_test3				regData ) {return write ( regData.frame, true ); }
	int write( spi_dft_dmux_in				regData ) {return write ( regData.frame, true ); }
	int write( spi_dft_ctrl0				regData ) {return write ( regData.frame, true ); }
	int write( spi_dft_dmux					regData ) {return write ( regData.frame, true ); }
	int write( spi_dft_ee_cfg				regData ) {return write ( regData.frame, true ); }
	int write( spi_dft_ee0_bist				regData ) {return write ( regData.frame, true ); }
	int write( spi_dft_ee0_bist_data		regData ) {return write ( regData.frame, true ); }
	int write( spi_dft_ee1_bist				regData ) {return write ( regData.frame, true ); }
	int write( spi_dft_ee1_bist_data		regData ) {return write ( regData.frame, true ); }
	int write( spi_clkm_ctrl				regData ) {return write ( regData.frame, true ); }
	int write( spi_timer_cfg				regData ) {return write ( regData.frame, true ); }
	int write( spi_timer_txx_mux_src		regData ) {return write ( regData.frame, true ); }
	int write( spi_timer_txx_pwm_mux_src	regData ) {return write ( regData.frame, true ); }
	int write( spi_timer_txx_match			regData ) {return write ( regData.frame, true ); }
	int write( spi_timer_status				regData ) {return write ( regData.frame, true ); }
	int write( spi_timer_cnt				regData ) {return write ( regData.frame, true ); }
	int write( spi_timer_cnt_buf			regData ) {return write ( regData.frame, true ); }
	int write( spi_stimer0_cfg				regData ) {return write ( regData.frame, true ); }
	int write( spi_i2c_cfg					regData ) {return write ( regData.frame, true ); }
	int write( spi_i2c_ctrl					regData ) {return write ( regData.frame, true ); }
	int write( spi_i2c_status				regData ) {return write ( regData.frame, true ); }
	int write( spi_extpwm_cfg				regData ) {return write ( regData.frame, true ); }
	int write( spi_extpwm_min_period		regData ) {return write ( regData.frame, true ); }
	int write( spi_extpwm_max_period		regData ) {return write ( regData.frame, true ); }
	int write( spi_extpwm_demod_width		regData ) {return write ( regData.frame, true ); }
	int write( spi_extpwm_demod_period		regData ) {return write ( regData.frame, true ); }
	int write( spi_extpwm_demod_extra		regData ) {return write ( regData.frame, true ); }
	int write( spi_extpwm_status			regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_0				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_1				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_2				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_3				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_4				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_5				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_6				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_7				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_8				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_9				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_10				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_11				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_12				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_13				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_14				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_15				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_16				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_17				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_18				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_19				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_20				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_21				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_22				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_23				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_24				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_25				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_26				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_27				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_28				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_29				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_30				regData ) {return write ( regData.frame, true ); }
	int write( spi_nvm_cfg_31				regData ) {return write ( regData.frame, true ); }



	// Queue a write of a set of NUM_SITES CUSTOMER registers (different <contents> in each is possible/supported)...
	//

	int write( spi_sw_status				*regData ) { return write( (SPIFrame *)regData, true ); }
	int write( spi_ref_cmd					*regData ) { return write( (SPIFrame *)regData, true ); }
	int write( spi_brake_ctrl				*regData ) { return write( (SPIFrame *)regData, true ); }
	int write( spi_spi_cfg0					*regData ) { return write( (SPIFrame *)regData, true ); }
	int write( spi_spi_cfg1					*regData ) { return write( (SPIFrame *)regData, true ); }
	int write( spi_password_ctrl			*regData ) { return write( (SPIFrame *)regData, true ); }

	// Queue a write of a set of NUM_SITES TESTMODE registers (different <contents> in each is possible/supported)...
	//

	int write( spi_ee1_status				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_ee1_ctrl					*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_hw_password_status		*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_hw_revision				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_trim_cfg0				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_trim_cfg1				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_dig_cfg					*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_device_cfg				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_sine_ctrl				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_pwm_dt_cfg				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_pwm_period_cfg			*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_pwm_cfg					*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_pwm_ph_ctrl				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_pwm_del_c_ctrl			*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_pwm_del_b_ctrl			*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_pwm_del_a_ctrl			*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_pwm_comp1a				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_pwm_comp2a				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_pwm_comp1b				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_pwm_comp2b				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_pwm_comp1c				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_pwm_comp2c				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_msg_cfg					*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_msq_amcs_ctrl			*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_msq_cmdr0				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_msq_cmdr1				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_msq_vbb					*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_msq_vcmd					*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_msq_vtemp				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_msq_vntc					*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_msq_vos					*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_irqm_cpu_it_pend			*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_irqm_pdsp_it_pend		*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_irqm_cpu_it_en			*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_irqm_cpu_it_en_set		*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_irqm_cpu_it_en_clr		*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_irqm_pdsp_it_en			*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_irqm_it_req				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_ftm_ft_status			*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_ftm_ft_en				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_fg_nflt_ctrl				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_code_patch_addr			*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_code_patch_data			*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_adc_cfg					*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_adc_ctrl					*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_adc_result				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_per_enable				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_per_enable_set			*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_per_enable_clr			*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_pin_ctrl					*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_system_ctrl				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_watchdog_ctrl			*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_sys_status				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_ana_cfg					*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_sys_timer_cfg			*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_sys_timer				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_ipd_ctrl0				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_ipd_status0				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_bemf_ctrl				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_bemf_mux					*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_bemf_status0				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_vds_cfg					*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_sag_cfg					*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_ee_timing				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_ee0_status				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_ee0_ctrl					*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_ana_test0				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_ana_test1				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_ana_test2				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_ana_test3				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_dft_dmux_in				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_dft_ctrl0				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_dft_dmux					*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_dft_ee_cfg				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_dft_ee0_bist				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_dft_ee0_bist_data		*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_dft_ee1_bist				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_dft_ee1_bist_data		*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_clkm_ctrl				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_timer_cfg				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_timer_txx_mux_src		*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_timer_txx_pwm_mux_src	*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_timer_txx_match			*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_timer_status				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_timer_cnt				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_timer_cnt_buf			*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_stimer0_cfg				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_i2c_cfg					*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_i2c_ctrl					*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_i2c_status				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_extpwm_cfg				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_extpwm_min_period		*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_extpwm_max_period		*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_extpwm_demod_width		*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_extpwm_demod_period		*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_extpwm_demod_extra		*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_extpwm_status			*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_0				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_1				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_2				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_3				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_4				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_5				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_6				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_7				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_8				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_9				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_10				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_11				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_12				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_13				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_14				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_15				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_16				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_17				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_18				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_19				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_20				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_21				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_22				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_23				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_24				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_25				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_26				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_27				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_28				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_29				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_30				*regData ) { return write ( ( SPIFrame *) regData, false ); }
	int write( spi_nvm_cfg_31				*regData ) { return write ( ( SPIFrame *) regData, false ); }


	//-----------------------------------------------------------------------------------------------------------------
	// Low-level "generic" functions -- operate on "generic" frame-based calls
	//-----------------------------------------------------------------------------------------------------------------

	int write( SPIFrame *frame, bool Special );													// Queue a write of an array (NUM_SITES wide) of individual frames
	int write( SPIFrame frame, bool Special );													// Queue a write of a common frame to all sites
	int read( SPIFrame frame, bool Special = false );											// Queue a read of frames -- or -- return current TM/shadow value

	int write( unsigned int reg_address, unsigned long *pPayload, bool Special );							// Queue a write of per-site data
	int write( unsigned int reg_address, unsigned long wData, bool Special );								// Queue a write of common data


	// Queue a read of a customer register...
	//
	int read( spi_sw_status&			regData ) { return read( regData.frame, false ); }
	int read( spi_ref_cmd&				regData ) { return read( regData.frame, false ); }
	int read( spi_brake_ctrl&			regData ) { return read( regData.frame, false ); }
	int read( spi_spi_cfg0&				regData ) { return read( regData.frame, false ); }
	int read( spi_spi_cfg1&				regData ) { return read( regData.frame, false ); }
	int read( spi_password_ctrl&		regData ) { return read( regData.frame, false ); }

	//// Queue a read of a testmode register...
	////

		int read( spi_ee1_status&					regData ) { return read ( regData.frame, true ); }
		int read( spi_ee1_ctrl&						regData ) { return read ( regData.frame, true ); }
		int read( spi_hw_password_status&			regData ) { return read ( regData.frame, true ); }
		int read( spi_hw_revision&					regData ) { return read ( regData.frame, true ); }
		int read( spi_trim_cfg0&					regData ) { return read ( regData.frame, true ); }
		int read( spi_trim_cfg1&					regData ) { return read ( regData.frame, true ); }
		int read( spi_dig_cfg&						regData ) { return read ( regData.frame, true ); }
		int read( spi_device_cfg&					regData ) { return read ( regData.frame, true ); }
		int read( spi_sine_ctrl&					regData ) { return read ( regData.frame, true ); }
		int read( spi_pwm_dt_cfg&					regData ) { return read ( regData.frame, true ); }
		int read( spi_pwm_period_cfg&				regData ) { return read ( regData.frame, true ); }
		int read( spi_pwm_cfg&						regData ) { return read ( regData.frame, true ); }
		int read( spi_pwm_ph_ctrl&					regData ) { return read ( regData.frame, true ); }
		int read( spi_pwm_del_c_ctrl&				regData ) { return read ( regData.frame, true ); }
		int read( spi_pwm_del_b_ctrl&				regData ) { return read ( regData.frame, true ); }
		int read( spi_pwm_del_a_ctrl&				regData ) { return read ( regData.frame, true ); }
		int read( spi_pwm_comp1a&					regData ) { return read ( regData.frame, true ); }
		int read( spi_pwm_comp2a&					regData ) { return read ( regData.frame, true ); }
		int read( spi_pwm_comp1b&					regData ) { return read ( regData.frame, true ); }
		int read( spi_pwm_comp2b&					regData ) { return read ( regData.frame, true ); }
		int read( spi_pwm_comp1c&					regData ) { return read ( regData.frame, true ); }
		int read( spi_pwm_comp2c&					regData ) { return read ( regData.frame, true ); }
		int read( spi_msg_cfg&						regData ) { return read ( regData.frame, true ); }
		int read( spi_msq_amcs_ctrl&				regData ) { return read ( regData.frame, true ); }
		int read( spi_msq_cmdr0&					regData ) { return read ( regData.frame, true ); }
		int read( spi_msq_cmdr1&					regData ) { return read ( regData.frame, true ); }
		int read( spi_msq_vbb&						regData ) { return read ( regData.frame, true ); }
		int read( spi_msq_vcmd&						regData ) { return read ( regData.frame, true ); }
		int read( spi_msq_vtemp&					regData ) { return read ( regData.frame, true ); }
		int read( spi_msq_vntc&						regData ) { return read ( regData.frame, true ); }
		int read( spi_msq_vos&						regData ) { return read ( regData.frame, true ); }
		int read( spi_irqm_cpu_it_pend&				regData ) { return read ( regData.frame, true ); }
		int read( spi_irqm_pdsp_it_pend&			regData ) { return read ( regData.frame, true ); }
		int read( spi_irqm_cpu_it_en&				regData ) { return read ( regData.frame, true ); }
		int read( spi_irqm_cpu_it_en_set&			regData ) { return read ( regData.frame, true ); }
		int read( spi_irqm_cpu_it_en_clr&			regData ) { return read ( regData.frame, true ); }
		int read( spi_irqm_pdsp_it_en&				regData ) { return read ( regData.frame, true ); }
		int read( spi_irqm_it_req&					regData ) { return read ( regData.frame, true ); }
		int read( spi_ftm_ft_status&				regData ) { return read ( regData.frame, true ); }
		int read( spi_ftm_ft_en&					regData ) { return read ( regData.frame, true ); }
		int read( spi_fg_nflt_ctrl&					regData ) { return read ( regData.frame, true ); }
		int read( spi_code_patch_addr&				regData ) { return read ( regData.frame, true ); }
		int read( spi_code_patch_data&				regData ) { return read ( regData.frame, true ); }
		int read( spi_adc_cfg&						regData ) { return read ( regData.frame, true ); }
		int read( spi_adc_ctrl&						regData ) { return read ( regData.frame, true ); }
		int read( spi_adc_result&					regData ) { return read ( regData.frame, true ); }
		int read( spi_per_enable&					regData ) { return read ( regData.frame, true ); }
		int read( spi_per_enable_set&				regData ) { return read ( regData.frame, true ); }
		int read( spi_per_enable_clr&				regData ) { return read ( regData.frame, true ); }
		int read( spi_pin_ctrl&						regData ) { return read ( regData.frame, true ); }
		int read( spi_system_ctrl&					regData ) { return read ( regData.frame, true ); }
		int read( spi_watchdog_ctrl&				regData ) { return read ( regData.frame, true ); }
		int read( spi_sys_status&					regData ) { return read ( regData.frame, true ); }
		int read( spi_ana_cfg&						regData ) { return read ( regData.frame, true ); }
		int read( spi_sys_timer_cfg&				regData ) { return read ( regData.frame, true ); }
		int read( spi_sys_timer&					regData ) { return read ( regData.frame, true ); }
		int read( spi_ipd_ctrl0&					regData ) { return read ( regData.frame, true ); }
		int read( spi_ipd_status0&					regData ) { return read ( regData.frame, true ); }
		int read( spi_bemf_ctrl&					regData ) { return read ( regData.frame, true ); }
		int read( spi_bemf_mux&						regData ) { return read ( regData.frame, true ); }
		int read( spi_bemf_status0&					regData ) { return read ( regData.frame, true ); }
		int read( spi_vds_cfg&						regData ) { return read ( regData.frame, true ); }
		int read( spi_sag_cfg&						regData ) { return read ( regData.frame, true ); }
		int read( spi_ee_timing&					regData ) { return read ( regData.frame, true ); }
		int read( spi_ee0_status&					regData ) { return read ( regData.frame, true ); }
		int read( spi_ee0_ctrl&						regData ) { return read ( regData.frame, true ); }
		int read( spi_ana_test0&					regData ) { return read ( regData.frame, true ); }
		int read( spi_ana_test1&					regData ) { return read ( regData.frame, true ); }
		int read( spi_ana_test2&					regData ) { return read ( regData.frame, true ); }
		int read( spi_ana_test3&					regData ) { return read ( regData.frame, true ); }
		int read( spi_dft_dmux_in&					regData ) { return read ( regData.frame, true ); }
		int read( spi_dft_ctrl0&					regData ) { return read ( regData.frame, true ); }
		int read( spi_dft_dmux&						regData ) { return read ( regData.frame, true ); }
		int read( spi_dft_ee_cfg&					regData ) { return read ( regData.frame, true ); }
		int read( spi_dft_ee0_bist&					regData ) { return read ( regData.frame, true ); }
		int read( spi_dft_ee0_bist_data&			regData ) { return read ( regData.frame, true ); }
		int read( spi_dft_ee1_bist&					regData ) { return read ( regData.frame, true ); }
		int read( spi_dft_ee1_bist_data&			regData ) { return read ( regData.frame, true ); }
		int read( spi_clkm_ctrl&					regData ) { return read ( regData.frame, true ); }
		int read( spi_timer_cfg&					regData ) { return read ( regData.frame, true ); }
		int read( spi_timer_txx_mux_src&			regData ) { return read ( regData.frame, true ); }
		int read( spi_timer_txx_pwm_mux_src&		regData ) { return read ( regData.frame, true ); }
		int read( spi_timer_txx_match&				regData ) { return read ( regData.frame, true ); }
		int read( spi_timer_status&					regData ) { return read ( regData.frame, true ); }
		int read( spi_timer_cnt&					regData ) { return read ( regData.frame, true ); }
		int read( spi_timer_cnt_buf&				regData ) { return read ( regData.frame, true ); }
		int read( spi_stimer0_cfg&					regData ) { return read ( regData.frame, true ); }
		int read( spi_i2c_cfg&						regData ) { return read ( regData.frame, true ); }
		int read( spi_i2c_ctrl&						regData ) { return read ( regData.frame, true ); }
		int read( spi_i2c_status&					regData ) { return read ( regData.frame, true ); }
		int read( spi_extpwm_cfg&					regData ) { return read ( regData.frame, true ); }
		int read( spi_extpwm_min_period&			regData ) { return read ( regData.frame, true ); }
		int read( spi_extpwm_max_period&			regData ) { return read ( regData.frame, true ); }
		int read( spi_extpwm_demod_width&			regData ) { return read ( regData.frame, true ); }
		int read( spi_extpwm_demod_period&			regData ) { return read ( regData.frame, true ); }
		int read( spi_extpwm_demod_extra&			regData ) { return read ( regData.frame, true ); }
		int read( spi_extpwm_status&				regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_0&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_1&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_2&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_3&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_4&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_5&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_6&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_7&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_8&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_9&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_10&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_11&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_12&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_13&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_14&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_15&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_16&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_17&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_18&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_19&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_20&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_21&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_22&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_23&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_24&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_25&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_26&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_27&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_28&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_29&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_30&					regData ) { return read ( regData.frame, true ); }
		int read( spi_nvm_cfg_31&					regData ) { return read ( regData.frame, true ); }

	int read( unsigned int reg_address  );															// Queue a read of register/status

	int run( unsigned long int reg_address, unsigned long *wData, bool Special, char* analog_seq = NULL );	// Queue a write of per-site data & run
	int run( unsigned long int reg_address, unsigned long wData, bool Special, char* analog_seq = NULL );	// Queue a write of common data & run
	int run( unsigned long int reg_address, char* analog_seq = NULL );								// Queue a read of register/status & run
	int run( char* analog_seq = NULL, char* vectorSet = NULL );										// run whatever has been enqueued up to now

	UWORD dequeue( unsigned int *pwData );																	// get (next) read-data all sites
	UWORD dequeue( unsigned int *pwData, bool *pwCRCPassed );											// get (next) read_data all sites with parity status
	unsigned int dequeue( int site );																		// get (next) read-data per-site
	unsigned int dequeue( int site, bool *CRCPassed );													// get (next) read-data per-site with parity status

	// Serial-IO error-monitor controllers

	bool CRCMonitor( bool mode );																// set the parity-checking mode, returning what it was before
	bool serialErrMonitor( bool mode );																// set the SE-bit checking mode, returning what it was before

private:	// Functions...
	int queueReset( void );
	void reportCRCError( int site, unsigned int data, int act, int exp );								// report detected parity errors (on read-data -- User register assumed)											// report detected SERIAL ERRORS (from SE flag) -- NOTE: This will increase test-time, as every "run()" needs to be scanned for SE bits
	void reportSEError( int site, int frameNo );


private:	// Data/variables
	static const int	preambleBits	=		2,		//  cycles for STRn & SCK to start transfer of data
						nodeAddressBits	=		2,		//	#of node address bits
						readWriteCtrl	=		2,		//  #of RD/WR* control bits
						adrsLen			=		7,		//  #of address bits
						writeDataLen	=		16,		//  #of write-data bits
						checksumLen		=		5,		//  #of checksum bits
						postambleBits	=		2,		//  cycles for STRn & SCK o end transfer of data [350nS between STRn transitions in vector-set]
														// Total vector-count per block/frame...
						vecsPerFrame = (preambleBits + nodeAddressBits + adrsLen + readWriteCtrl + writeDataLen + checksumLen + postambleBits),
														//
						readDataLen		=		16,		//  #of read-data bits
						readCountLen	=		4,		//	#of SPI transaction counter bits
						readZerosLen	=		3,		//	#of zero-pads in response
						readSELen		=		1,		//	#of serial error bits
						readFFLen		=		1,		//	#of fault flag bits
						readStatusLen	=		15,		//  #of status bits [extra bits available in place of address & RD/WR* bit) + parity] - not used in 89510
														// Total (worst-case) capture vector-count per block/frame...
						capturesPerFrame = (readDataLen + readCountLen + readZerosLen + readSELen + readFFLen + checksumLen),
														//
					 maxIOs = 100,						// #of register read/write blocks in the queuedIO vector-sheet
														//
					 maxDepth = maxIOs*vecsPerFrame;	// Total/maximum vector-count (for all vecblockwrite() frames)
	static const int FFbit =			0,				// Offsets from start of capture to error-bits in every I/O transfer
					 SEbit =			1;
/*					 SEbit =			2,
					 EEbit =			3,
					 OTbit =			4;
*/

	__int64 FIFOin[maxDepth];	// top-down queue image [filled by successive calls to write()/read(), vecblockwrite()'d into "queuedIO" by run()]
	__int64 *pFIFOin;			// pointer to next spot in FIFOin as commands are enqueued [reset to head of FIFOin after run()-ing]
	int queuedCnt;				// count of block that have been enqueued [cleared upon any run()]

	//				_______Writes_________  _______Reads________
	enum access_e { USER_e, TESTMODE_e, REGISTER_e /*, STATUS_e */ };	// status information is accessed through a normal register write.
	access_e accessType[maxDepth];						// per-block IO-type

	__int64 captureStack[maxIOs*capturesPerFrame];		// "raw" capture scratchpad, since all captured bits must be read, then strided to get data
	__int64 *pCaptStack;								// pointer to next dequeue-point in captureStack
	int readDataCnt;									// counter for read commands to be extracted after run()-ing [cleared by run]

	bool CRCMon;										// flag to check read-parity at runtime (assume-to-be User MODE; may need more smarts here later!)
	bool serErrMon;										// flag to check SE bits at runtime -- NOTE: This will increase test-time, as every "run()" needs to be scanned for SE bits

	unsigned int FIFOout[NUM_SITES][maxIOs];					// "cooked" capture-data: per-site and parallelized as words
	BYTE  FIFO_CRC[NUM_SITES][maxIOs];
	bool  FIFO_CRC_Pass[NUM_SITES][maxIOs];			// Parity failures noted here.
	bool  *pFIFO_CRC_Pass[NUM_SITES];					// per-site pointer to next read-word parity status
	unsigned int *pFIFOout[NUM_SITES];							// per-site pointer to next read-word
};