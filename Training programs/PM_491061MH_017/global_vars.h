////AllegroDriver_103	drv(NUM_SITES);
AllegroDriver_111	drv(NUM_SITES);

PRODUCT			product;
DSC				dsc;
LONG			prodCode;
CAS				cas;
TEMPER			temperature;
TESTLIMITS		limits;

TEST_FLOOR		location;
HANDLER			Handler2Use;
PROBE_PASS		probe_pass;

OM_491061		OM_data_491061[NUM_SITES];
OM_491071		OM_data_491071[NUM_SITES];

int	gage_exec_cnt;

bool			isPostOM;

int 			TED_Match_flag;
int 			PIB_sn;
char			PIB_rev[20];
int 			ProbeCard_sn;
char			ProbeCard_rev[20];
int 			Eagle_sn;

cDataCache		tdc;

int			gSecurityLvl = 0;


serial_data_struct		part_data[NUM_SITES];

// EEPROM Global Variables
int				Offline;
int				Eagle_SN;
int				AppsBoard_SN;
int				DibBoard_SN;
int				DutCard_SN;
int				ProbeCard_SN;
std::string Dev;
EEPROM_INSTANT_STAT EEPROM_PIB;
EEPROM_INSTANT_STAT EEPROM_PRB;
EEPROM_INSTANT_STAT EEPROM_UPIB;
bool		HW_Change;
bool		HW_first;

UTILSTAT_STR		utilInfo;
MSINFO				msinfo;

bool			gUsingTDR = false;			// assume TDR usage is disable unless enabled in PDF and passes TDR-measurements

bool			StressEnabled = false;		// Stress tests at probe/postbake1 & FT/HOT (warmest temps per location)
bool			Post_Cont = false;
bool			Post_Sup  = false;
bool			Post_Scan = false;

double	LimitLo[DSSIZE];
double	LimitHi[DSSIZE];

CCustomerRegs	custMap;					// Global register image for all customer registers
CTestmodeRegs	tmMap;						// Global register image for all testmode registers
CSerialIO		serial;						// Global serial-IO instantiation for SPI reads/writes

double			delta_SHOVE[NUM_SITES][10];

double			VOOS_value[NUM_SITES][2];

double			OSC_20MHz_internal_clk_period [NUM_SITES];

double	GxyCapValue[NUM_SITES][6];

const char	*Gxy_Names[NUM_SITES][6] =	{
									{	"GHA S1",	"GLA_S1",	"GHB_S1",	"GLB_S1",	"GHC_S1",	"GLC_S1"	},	
									{	"GHA_S2",	"GLA_S2",	"GHB_S2",	"GLB_S2",	"GHC_S2",	"GLC_S2"	},	
									{	"GHA_S3",	"GLA_S3",	"GHB_S3",	"GLB_S3",	"GHC_S3",	"GLC_S3"	},	
									{	"GHA_S4",	"GLA_S4",	"GHB_S4",	"GLB_S4",	"GHC_S4",	"GLC_S4"	} 
								};

//---------------------------------------------------------------------------------------------------------------------------------------
//	Tables of resources for OnFailSite()/OnTestCompletion() ... and for "namesetl()" extension
//
//	NOTES:	 1)	OnFailSite() can use these arrays to reference the pins of the test-site being failed.  Instead of "hard-coding"
//				constants for each site for eaxmple:
//
//					if( site == 1 )
//					{
//						apu12set( VBB_APU_S1, ...
//							:
//					}
//					if( site == 2 )
//					{
//						apu12set( VBB_APU_S1, ...
//							:
//					}
//						:
//					if( site == 4 )
//					{
//						apu12set( VBB_APU_S1, ...
//							:
//					}
//
//				...simply use the array-reference for the pin:
//
//					apu12set( VBBa[site], ...
//						:
//			 2) We can use "OnFailSite()" for the general shut-down routine as well (for when testing is complete and sites
//				are still passing).  
//			 2)	If you add a new array of tester-resources, be sure to add an "extern" declaration in "externs.h" for it.
//			 3)	Also, be sure to add the array to the <pResourceTable> variable below.
//			
//
//	APUs...
//						Site 1				Site 2				Site 3				Site 4				All (NUM_SITES)		Resource-type
//						==================	==================	==================	==================	==================	=============
int	CP1a[] = {			CP1_APU_S1,			CP1_APU_S2,			CP1_APU_S3,			CP1_APU_S4,			CP1_APU_GP,			NAME_APU12 };
int	CP2a[] = {			CP2_APU_S1,			CP2_APU_S2,			CP2_APU_S3,			CP2_APU_S4,			CP2_APU_GP,			NAME_APU12 };
int	CP3a[] = {			CP3_APU_S1,			CP3_APU_S2,			CP3_APU_S3,			CP3_APU_S4,			CP3_APU_GP,			NAME_APU12 };
int	CP4a[] = {			CP4_APU_S1,			CP4_APU_S2,			CP4_APU_S3,			CP4_APU_S4,			CP4_APU_GP,			NAME_APU12 };
int	CP5a[] = {			CP5_APU_S1,			CP5_APU_S2,			CP5_APU_S3,			CP5_APU_S4,			CP5_APU_GP,			NAME_APU12 };
int	CP6a[] = {			CP6_APU_S1,			CP6_APU_S2,			CP6_APU_S3,			CP6_APU_S4,			CP6_APU_GP,			NAME_APU12 };
int	CS1Ma[] = {			CS1M_APU_S1,		CS1M_APU_S2,		CS1M_APU_S3,		CS1M_APU_S4,		CS1M_APU_GP,		NAME_APU12 };				
int	CS1Oa[] = {			CS1O_APU_S1,		CS1O_APU_S2,		CS1O_APU_S3,		CS1O_APU_S4,		CS1O_APU_GP,		NAME_APU12 };				
int	CS1Pa[] = {			CS1P_APU_S1,		CS1P_APU_S2,		CS1P_APU_S3,		CS1P_APU_S4,		CS1P_APU_GP,		NAME_APU12 };				
int	CS2Ma[] = {			CS2M_APU_S1,		CS2M_APU_S2,		CS2M_APU_S3,		CS2M_APU_S4,		CS2M_APU_GP,		NAME_APU12 };				
int	CS2Oa[] = {			CS2O_APU_S1,		CS2O_APU_S2,		CS2O_APU_S3,		CS2O_APU_S4,		CS2O_APU_GP,		NAME_APU12 };				
int	CS2Pa[] = {			CS2P_APU_S1,		CS2P_APU_S2,		CS2P_APU_S3,		CS2P_APU_S4,		CS2P_APU_GP,		NAME_APU12 };				
int	CS3Ma[] = {			CS3M_APU_S1,		CS3M_APU_S2,		CS3M_APU_S3,		CS3M_APU_S4,		CS3M_APU_GP,		NAME_APU12 };				
int	CS3Oa[] = {			CS3O_APU_S1,		CS3O_APU_S2,		CS3O_APU_S3,		CS3O_APU_S4,		CS3O_APU_GP,		NAME_APU12 };				
int	CS3Pa[] = {			CS3P_APU_S1,		CS3P_APU_S2,		CS3P_APU_S3,		CS3P_APU_S4,		CS3P_APU_GP,		NAME_APU12 };				
int	DIAGa[] = {			DIAG_APU_S1,		DIAG_APU_S2,		DIAG_APU_S3,		DIAG_APU_S4,		DIAG_APU_GP,		NAME_APU12 };				
int	ENABLEa[] = {		ENABLE_APU_S1,		ENABLE_APU_S2,		ENABLE_APU_S3,		ENABLE_APU_S4,		ENABLE_APU_GP,		NAME_APU12 };						
int	GHAa[] = {			GHA_APU_S1,			GHA_APU_S2,			GHA_APU_S3,			GHA_APU_S4,			GHA_APU_GP,			NAME_APU12 };
int	GHBa[] = {			GHB_APU_S1,			GHB_APU_S2,			GHB_APU_S3,			GHB_APU_S4,			GHB_APU_GP,			NAME_APU12 };
int	GHCa[] = {			GHC_APU_S1,			GHC_APU_S2,			GHC_APU_S3,			GHC_APU_S4,			GHC_APU_GP,			NAME_APU12 };
int	GLAa[] = {			GLA_APU_S1,			GLA_APU_S2,			GLA_APU_S3,			GLA_APU_S4,			GLA_APU_GP,			NAME_APU12 };
int	GLBa[] = {			GLB_APU_S1,			GLB_APU_S2,			GLB_APU_S3,			GLB_APU_S4,			GLB_APU_GP,			NAME_APU12 };
int	GLCa[] = {			GLC_APU_S1,			GLC_APU_S2,			GLC_APU_S3,			GLC_APU_S4,			GLC_APU_GP,			NAME_APU12 };
int	HAa[] = {			HA_APU_S1,			HA_APU_S2,			HA_APU_S3,			HA_APU_S4,			HA_APU_GP,			NAME_APU12 };
int	HBa[] = {			HB_APU_S1,			HB_APU_S2,			HB_APU_S3,			HB_APU_S4,			HB_APU_GP,			NAME_APU12 };
int	HCa[] = {			HC_APU_S1,			HC_APU_S2,			HC_APU_S3,			HC_APU_S4,			HC_APU_GP,			NAME_APU12 };
int	LAa[] = {			LA_APU_S1,			LA_APU_S2,			LA_APU_S3,			LA_APU_S4,			LA_APU_GP,			NAME_APU12 };
int	LBa[] = {			LB_APU_S1,			LB_APU_S2,			LB_APU_S3,			LB_APU_S4,			LB_APU_GP,			NAME_APU12 };
int	LCa[] = {			LC_APU_S1,			LC_APU_S2,			LC_APU_S3,			LC_APU_S4,			LC_APU_GP,			NAME_APU12 };
int	LSSAa[] = {			LSSA_APU_S1,		LSSA_APU_S2,		LSSA_APU_S3,		LSSA_APU_S4,		LSSA_APU_GP,		NAME_APU12 };				
int	LSSBa[] = {			LSSB_APU_S1,		LSSB_APU_S2,		LSSB_APU_S3,		LSSB_APU_S4,		LSSB_APU_GP,		NAME_APU12 };				
int	LSSCa[] = {			LSSC_APU_S1,		LSSC_APU_S2,		LSSC_APU_S3,		LSSC_APU_S4,		LSSC_APU_GP,		NAME_APU12 };				
int	NCa[] = {			NC_APU_S1,			NC_APU_S2,			NC_APU_S3,			NC_APU_S4,			NC_APU_GP,			NAME_APU12 };
int	OORa[] = {			OOR_APU_S1,			OOR_APU_S2,			OOR_APU_S3,			OOR_APU_S4,			OOR_APU_GP,			NAME_APU12 };
int	PADa[] = {			PAD_APU_S1,			PAD_APU_S2,			PAD_APU_S3,			PAD_APU_S4,			PAD_APU_GP,			NAME_APU12 };
int	POKa[] = {			POK_APU_S1,			POK_APU_S2,			POK_APU_S3,			POK_APU_S4,			POK_APU_GP,			NAME_APU12 };
int	RESETNa[] = {		RESETN_APU_S1,		RESETN_APU_S2,		RESETN_APU_S3,		RESETN_APU_S4,		RESETN_APU_GP,		NAME_APU12 };						
int	SAa[] = {			SA_APU_S1,			SA_APU_S2,			SA_APU_S3,			SA_APU_S4,			SA_APU_GP,			NAME_APU12 };
int	SALa[] = {			SAL_APU_S1,			SAL_APU_S2,			SAL_APU_S3,			SAL_APU_S4,			SAL_APU_GP,			NAME_APU12 };
int	SBa[] = {			SB_APU_S1,			SB_APU_S2,			SB_APU_S3,			SB_APU_S4,			SB_APU_GP,			NAME_APU12 };
int	SBLa[] = {			SBL_APU_S1,			SBL_APU_S2,			SBL_APU_S3,			SBL_APU_S4,			SBL_APU_GP,			NAME_APU12 };
int	SCa[] = {			SC_APU_S1,			SC_APU_S2,			SC_APU_S3,			SC_APU_S4,			SC_APU_GP,			NAME_APU12 };
int	SCKa[] = {			SCK_APU_S1,			SCK_APU_S2,			SCK_APU_S3,			SCK_APU_S4,			SCK_APU_GP,			NAME_APU12 };
int	SCLa[] = {			SCL_APU_S1,			SCL_APU_S2,			SCL_APU_S3,			SCL_APU_S4,			SCL_APU_GP,			NAME_APU12 };
int	SDIa[] = {			SDI_APU_S1,			SDI_APU_S2,			SDI_APU_S3,			SDI_APU_S4,			SDI_APU_GP,			NAME_APU12 };
int	SDOa[] = {			SDO_APU_S1,			SDO_APU_S2,			SDO_APU_S3,			SDO_APU_S4,			SDO_APU_GP,			NAME_APU12 };
int	STRNa[] = {			STRN_APU_S1,		STRN_APU_S2,		STRN_APU_S3,		STRN_APU_S4,		STRN_APU_GP,		NAME_APU12 };				
int	VBBa[] = {			VBB_APU_S1,			VBB_APU_S2,			VBB_APU_S3,			VBB_APU_S4,			VBB_APU_GP,			NAME_APU12 };
int	VIOa[] = {			VIO_APU_S1,			VIO_APU_S2,			VIO_APU_S3,			VIO_APU_S4,			VIO_APU_GP,			NAME_APU12 };
int	VREGa[] = {			VREG_APU_S1,		VREG_APU_S2,		VREG_APU_S3,		VREG_APU_S4,		VREG_APU_GP,		NAME_APU12 };				
//
//	DPUs...
int	DIG_QTMUd[] = {			DIG_QTMU_DIGQTMU_S1,	DIG_QTMU_DIGQTMU_S2,	DIG_QTMU_DIGQTMU_S3,	DIG_QTMU_DIGQTMU_S4,	DIG_QTMU_DIGQTMU_GP,	NAME_QTMU };
//
//	MPUs...
int	MPU_MPU[] = {		MPU_MPU_S1,			MPU_MPU_S2,			MPU_MPU_S3,			MPU_MPU_S4,			MPU_MPU_GP,			NAME_MPU };
//
//	QMSs...
int	CS1Mq[] = {			CS1M_QMS_S1,		CS1M_QMS_S2,		CS1M_QMS_S3,		CS1M_QMS_S4,		CS1M_QMS_GP,		NAME_QMS };				
int	CS1Oq[] = {			CS1O_QMS_S1,		CS1O_QMS_S2,		CS1O_QMS_S3,		CS1O_QMS_S4,		CS1O_QMS_GP,		NAME_QMS };				
int	CS1Pq[] = {			CS1P_QMS_S1,		CS1P_QMS_S2,		CS1P_QMS_S3,		CS1P_QMS_S4,		CS1P_QMS_GP,		NAME_QMS };				
int	CS2Mq[] = {			CS2M_QMS_S1,		CS2M_QMS_S2,		CS2M_QMS_S3,		CS2M_QMS_S4,		CS2M_QMS_GP,		NAME_QMS };				
int	CS2Oq[] = {			CS2O_QMS_S1,		CS2O_QMS_S2,		CS2O_QMS_S3,		CS2O_QMS_S4,		CS2O_QMS_GP,		NAME_QMS };				
int	CS2Pq[] = {			CS2P_QMS_S1,		CS2P_QMS_S2,		CS2P_QMS_S3,		CS2P_QMS_S4,		CS2P_QMS_GP,		NAME_QMS };				
int	CS3Mq[] = {			CS3M_QMS_S1,		CS3M_QMS_S2,		CS3M_QMS_S3,		CS3M_QMS_S4,		CS3M_QMS_GP,		NAME_QMS };				
int	CS3Oq[] = {			CS3O_QMS_S1,		CS3O_QMS_S2,		CS3O_QMS_S3,		CS3O_QMS_S4,		CS3O_QMS_GP,		NAME_QMS };				
int	CS3Pq[] = {			CS3P_QMS_S1,		CS3P_QMS_S2,		CS3P_QMS_S3,		CS3P_QMS_S4,		CS3P_QMS_GP,		NAME_QMS };				
int	SDOq[] = {			SDO_QMS_S1,			SDO_QMS_S2,			SDO_QMS_S3,			SDO_QMS_S4,			SDO_QMS_GP,			NAME_QMS };
//
//	SPUs...
int	CAs[] = {			CA_SPU_S1,			CA_SPU_S2,			CA_SPU_S3,			CA_SPU_S4,			CA_SPU_GP,			NAME_SP100 };
int	CBs[] = {			CB_SPU_S1,			CB_SPU_S2,			CB_SPU_S3,			CB_SPU_S4,			CB_SPU_GP,			NAME_SP100 };
int	CCs[] = {			CC_SPU_S1,			CC_SPU_S2,			CC_SPU_S3,			CC_SPU_S4,			CC_SPU_GP,			NAME_SP100 };
int	OORs[] = {			OOR_SPU_S1,			OOR_SPU_S2,			OOR_SPU_S3,			OOR_SPU_S4,			OOR_SPU_GP,			NAME_SP100 };
int	POKs[] = {			POK_SPU_S1,			POK_SPU_S2,			POK_SPU_S3,			POK_SPU_S4,			POK_SPU_GP,			NAME_SP100 };
int	SPU_As[] = {		SPU_A_SPU_S1,		SPU_A_SPU_S2,		SPU_A_SPU_S3,		SPU_A_SPU_S4,		SPU_A_SPU_GP,		NAME_SP100 };						
int	SPU_Bs[] = {		SPU_B_SPU_S1,		SPU_B_SPU_S2,		SPU_B_SPU_S3,		SPU_B_SPU_S4,		SPU_B_SPU_GP,		NAME_SP100 };						
int	SPU_Cs[] = {		SPU_C_SPU_S1,		SPU_C_SPU_S2,		SPU_C_SPU_S3,		SPU_C_SPU_S4,		SPU_C_SPU_GP,		NAME_SP100 };						
int	SPU_Ds[] = {		SPU_D_SPU_S1,		SPU_D_SPU_S2,		SPU_D_SPU_S3,		SPU_D_SPU_S4,		SPU_D_SPU_GP,		NAME_SP100 };						
int	VBBs[] = {			VBB_SPU_S1,			VBB_SPU_S2,			VBB_SPU_S3,			VBB_SPU_S4,			VBB_SPU_GP,			NAME_SP100 };
int	VBRGs[] = {			VBRG_SPU_S1,		VBRG_SPU_S2,		VBRG_SPU_S3,		VBRG_SPU_S4,		VBRG_SPU_GP,		NAME_SP100 };				
int	VCPs[] = {			VCP_SPU_S1,			VCP_SPU_S2,			VCP_SPU_S3,			VCP_SPU_S4,			VCP_SPU_GP,			NAME_SP100 };
int	VIOs[] = {			VIO_SPU_S1,			VIO_SPU_S2,			VIO_SPU_S3,			VIO_SPU_S4,			VIO_SPU_GP,			NAME_SP100 };
int	VREGs[] = {			VREG_SPU_S1,		VREG_SPU_S2,		VREG_SPU_S3,		VREG_SPU_S4,		VREG_SPU_GP,		NAME_SP100 };				
//
//	This table of pointers to the arrays is in support of "namesetl()".  Any array that is added above needs to be reflected in the table
//	of pointer below!
//
int *pResourceTable[] =
{
	CP1a, CP2a, CP3a, CP4a, CP5a, CP6a,
	CS1Ma, CS1Oa, CS1Pa,
	CS2Ma, CS2Oa, CS2Pa,
	CS3Ma, CS3Oa, CS3Pa,
	DIAGa, ENABLEa,
	GHAa, GHBa, GHCa, GLAa, GLBa, GLCa,
	HAa, HBa, HCa, LAa, LBa, LCa,
	LSSAa, LSSBa, LSSCa,
	NCa,
	PADa,
	POKa, RESETNa,
	SAa, SALa, SBa, SBLa, SCa, SCLa,
	SCKa, SDIa, SDOa, STRNa,
	VBBa, VIOa, VREGa, OORa,

	DIG_QTMUd,

	MPU_MPU,

	CS1Mq, CS1Oq, CS1Pq, CS2Mq, CS2Oq, CS2Pq, CS3Mq, CS3Oq, CS3Pq, SDOq,

	CAs, CBs, CCs,
	POKs,
	SPU_As, SPU_Bs, SPU_Cs, SPU_Ds,
	VBBs, VBRGs, VCPs, VIOs, VREGs, OORs
};
//	The following "sizeof" computation needs to be here, where the compiler knows the actual size of the pointer-table above during
//	compilation!  Performing a "sizeof(pResourceTable)" statement generates errors in any source-file that has not included
//	"global_vars.h"; including "externs.h" is not sufficient, since the compiler apparently doesn't know the size via the extern 
//	reference to this array (and the linker cannot apparently backfill this piece of info!)
//
const int numberOfResourcesInTable = sizeof(pResourceTable) / sizeof(int *);

//==========================================================================================================================================
//
//	 888888ba                    oo            dP							888888ba           .8888b                   dP   dP            
//	 88    `8b                                 88							88    `8b          88   "                   88   88            
//	 88aaaa8P' .d8888b. .d8888b. dP .d8888b. d8888P .d8888b. 88d888b.		88     88 .d8888b. 88aaa  .d8888b. dP    dP 88 d8888P .d8888b.	
//	 88   `8b. 88ooood8 88'  `88 88 Y8ooooo.   88   88ooood8 88'  `88		88     88 88ooood8 88     88'  `88 88    88 88   88   Y8ooooo. 
//	 88     88 88.  ... 88.  .88 88       88   88   88.  ... 88				88    .8P 88.  ... 88     88.  .88 88.  .88 88   88         88 
//	 dP     dP `88888P' `8888P88 dP `88888P'   dP   `88888P' dP				8888888P  `88888P' dP     `88888P8 `88888P' dP   dP   `88888P' 
//	                         .88											
//	                     d8888P												
//==========================================================================================================================================
//
//	NOTES:
//
//	Creation:
//	  *	Need 2 separate tables -- one for 49106 and one for 49107
//	  * Combine all associated CAS's in each table (for the particular device, of course)
//	  * For optimum speed, do not specify registers whose value is 0x000; however, you might leave a "placeholder" commented-out
//		in case a non-zero default is ever specified (and then uncomment it, of course)
//
//	Operation:
//	  *	Table associated with user-entry ('106 or '107) is automatically sorted upon first use
//		  *	...by CAS, then by register-type (CUSTOMER vs. TEST), then by address/register-number
//	  * Sorted table is (binary) searched for matching CAS + register-type + address
//		  *	...if a match is not found in the table when the <reset()> method is called, the default value of 0x000 is returned
//		  * ...if there is an error in the PRODUCT, an ETS Fatal-error message is issued & 0xFFFF is returned
//
//==========================================================================================================================================
//
registerDefaults regDefs_49106[] =
{ //	CAS	   CUSTOMER/TEST   Register Number		Value
  //  -------  --------------  -------------------  -----
	{ CAS10495, CUSTOMER_WRITE, CONFIG_0,			0x03F },
	{ CAS10495, CUSTOMER_WRITE, CONFIG_1,			0x0AF },
	{ CAS10495, CUSTOMER_WRITE, CONFIG_2,			0x010 },
	{ CAS10495, CUSTOMER_WRITE, CONFIG_3,			0x018 },
	{ CAS10495, CUSTOMER_WRITE, CONFIG_4,			0x018 },
	{ CAS10495, CUSTOMER_WRITE, CONFIG_5,			0x008 },
	{ CAS10495, CUSTOMER_WRITE, CONFIG_6,			0x020 },
//	{ CAS10495, CUSTOMER_WRITE, CONFIG_7,			0x000 },
//	{ CAS10495, CUSTOMER_WRITE, CONFIG_8,			0x000 },
//	{ CAS10495, CUSTOMER_WRITE, CONFIG_9,			0x000 },
//	{ CAS10495, CUSTOMER_WRITE, CONFIG_10,			0x000 },
//	{ CAS10495, CUSTOMER_WRITE, CONFIG_11,			0x000 },
//	{ CAS10495, CUSTOMER_WRITE, CONFIG_12,			0x000 },
//	{ CAS10495, CUSTOMER_WRITE, CONFIG_13,			0x000 },
	{ CAS10495, CUSTOMER_WRITE, CONFIG_14,			0x092 },
//	{ CAS10495, CUSTOMER_WRITE, NVM_WRITE,			0x000 },
//	{ CAS10495, CUSTOMER_WRITE, QnA_WD,				0x000 },
	{ CAS10495, CUSTOMER_WRITE, WD_MODE,			0x0AA },
	{ CAS10495, CUSTOMER_WRITE, SOF_0,				0x18F },
	{ CAS10495, CUSTOMER_WRITE, SOF_1,				0x17F },
//	{ CAS10495, CUSTOMER_WRITE, VERIFY_COMMAND_0,	0x000 },
	{ CAS10495, CUSTOMER_WRITE, VERIFY_COMMAND_1,	0x00C },
//	{ CAS10495, CUSTOMER_WRITE, VERIFY_COMMAND_2,	0x000 },
//	{ CAS10495, CUSTOMER_WRITE, VERIFY_RESULT_0,	0x000 },
	{ CAS10495, CUSTOMER_WRITE, VERIFY_RESULT_1,	0x040 },
//	{ CAS10495, CUSTOMER_WRITE, MASK_0,				0x000 },
//	{ CAS10495, CUSTOMER_WRITE, MASK_1,				0x000 },
//	{ CAS10495, CUSTOMER_WRITE, MASK_2,				0x000 },
//	{ CAS10495, CUSTOMER_WRITE, DIAG_0,				0x000 },
//	{ CAS10495, CUSTOMER_WRITE, DIAG_1,				0x000 },
//	{ CAS10495, CUSTOMER_WRITE, DIAG_2,				0x000 },
//	{ CAS10495, CUSTOMER_WRITE, CONTROL,			0x000 }	
};
const size_t regDefsCnt_49106 = _countof( regDefs_49106 );

registerDefaults regDefs_49107[] =
{ //	CAS	   CUSTOMER/TEST   Register Number		Value
  //  -------  --------------  -------------------  -----
	{ CAS10161, CUSTOMER_WRITE, CONFIG_0,			0x03F },
	{ CAS10161, CUSTOMER_WRITE, CONFIG_2,			0x010 },
	{ CAS10161, CUSTOMER_WRITE, CONFIG_3,			0x018 },
	{ CAS10161, CUSTOMER_WRITE, CONFIG_4,			0x118 },
//	{ CAS10161, CUSTOMER_WRITE, CONFIG_5,			0x000 },
	{ CAS10161, CUSTOMER_WRITE, CONFIG_6,			0x020 },
//	{ CAS10161, CUSTOMER_WRITE, CONFIG_7,			0x000 },
//	{ CAS10161, CUSTOMER_WRITE, CONFIG_8,			0x000 },
//	{ CAS10161, CUSTOMER_WRITE, CONFIG_9,			0x000 },
//	{ CAS10161, CUSTOMER_WRITE, CONFIG_10,			0x000 },
//	{ CAS10161, CUSTOMER_WRITE, CONFIG_11,			0x000 },
//	{ CAS10161, CUSTOMER_WRITE, CONFIG_12,			0x000 },
//	{ CAS10161, CUSTOMER_WRITE, CONFIG_13,			0x000 },
//	{ CAS10161, CUSTOMER_WRITE, NVM_WRITE,			0x000 },
//	{ CAS10161, CUSTOMER_WRITE, QnA_WD,				0x000 },
	{ CAS10161, CUSTOMER_WRITE, WD_MODE,			0x0AA },
	{ CAS10161, CUSTOMER_WRITE, SOF_0,				0x18F },
	{ CAS10161, CUSTOMER_WRITE, SOF_1,				0x17F },
//	{ CAS10161, CUSTOMER_WRITE, VERIFY_COMMAND_0,	0x000 },
	{ CAS10161, CUSTOMER_WRITE, VERIFY_COMMAND_1,	0x00C },
//	{ CAS10161, CUSTOMER_WRITE, VERIFY_COMMAND_2,	0x000 },
//	{ CAS10161, CUSTOMER_WRITE, VERIFY_RESULT_0,	0x000 },
	{ CAS10161, CUSTOMER_WRITE, VERIFY_RESULT_1,	0x040 },
//	{ CAS10161, CUSTOMER_WRITE, MASK_0,				0x000 },
//	{ CAS10161, CUSTOMER_WRITE, MASK_1,				0x000 },
//	{ CAS10161, CUSTOMER_WRITE, MASK_2,				0x000 },
//	{ CAS10161, CUSTOMER_WRITE, DIAG_0,				0x000 },
//	{ CAS10161, CUSTOMER_WRITE, DIAG_1,				0x000 },
//	{ CAS10161, CUSTOMER_WRITE, DIAG_2,				0x000 },
//	{ CAS10161, CUSTOMER_WRITE, CONTROL,			0x000 }	
};
const size_t regDefsCnt_49107 = _countof( regDefs_49107 );

registerDefaults regDefs_49107_5[] =
{ //	CAS	   CUSTOMER/TEST   Register Number		Value
  //  -------  --------------  -------------------  -----
	{ CAS11528, CUSTOMER_WRITE, CONFIG_0,			0x03F },
	{ CAS11528, CUSTOMER_WRITE, CONFIG_2,			0x010 },
	{ CAS11528, CUSTOMER_WRITE, CONFIG_3,			0x018 },
	{ CAS11528, CUSTOMER_WRITE, CONFIG_4,			0x118 },
//	{ CAS11528, CUSTOMER_WRITE, CONFIG_5,			0x000 },
	{ CAS11528, CUSTOMER_WRITE, CONFIG_6,			0x0A0 },
//	{ CAS11528, CUSTOMER_WRITE, CONFIG_7,			0x000 },
//	{ CAS11528, CUSTOMER_WRITE, CONFIG_8,			0x000 },
//	{ CAS11528, CUSTOMER_WRITE, CONFIG_9,			0x000 },
//	{ CAS11528, CUSTOMER_WRITE, CONFIG_10,			0x000 },
//	{ CAS11528, CUSTOMER_WRITE, CONFIG_11,			0x000 },
//	{ CAS11528, CUSTOMER_WRITE, CONFIG_12,			0x000 },
//	{ CAS11528, CUSTOMER_WRITE, CONFIG_13,			0x000 },
//	{ CAS11528, CUSTOMER_WRITE, NVM_WRITE,			0x000 },
//	{ CAS11528, CUSTOMER_WRITE, QnA_WD,				0x000 },
	{ CAS11528, CUSTOMER_WRITE, WD_MODE,			0x0AA },
	{ CAS11528, CUSTOMER_WRITE, SOF_0,				0x18F },
	{ CAS11528, CUSTOMER_WRITE, SOF_1,				0x17F },
//	{ CAS11528, CUSTOMER_WRITE, VERIFY_COMMAND_0,	0x000 },
	{ CAS11528, CUSTOMER_WRITE, VERIFY_COMMAND_1,	0x00C },
//	{ CAS11528, CUSTOMER_WRITE, VERIFY_COMMAND_2,	0x000 },
//	{ CAS11528, CUSTOMER_WRITE, VERIFY_RESULT_0,	0x000 },
	{ CAS11528, CUSTOMER_WRITE, VERIFY_RESULT_1,	0x040 },
//	{ CAS11528, CUSTOMER_WRITE, MASK_0,				0x000 },
//	{ CAS11528, CUSTOMER_WRITE, MASK_1,				0x000 },
//	{ CAS11528, CUSTOMER_WRITE, MASK_2,				0x000 },
//	{ CAS11528, CUSTOMER_WRITE, DIAG_0,				0x000 },
//	{ CAS11528, CUSTOMER_WRITE, DIAG_1,				0x000 },
//	{ CAS11528, CUSTOMER_WRITE, DIAG_2,				0x000 },
//	{ CAS11528, CUSTOMER_WRITE, CONTROL,			0x000 }	
};
const size_t regDefsCnt_49107_5 = _countof( regDefs_49107_5 );

registerDefaults regDefs_49107_3[] =
{ //	CAS	   CUSTOMER/TEST   Register Number		Value
  //  -------  --------------  -------------------  -----
	{ CAS11529, CUSTOMER_WRITE, CONFIG_0,			0x03F },
	{ CAS11529, CUSTOMER_WRITE, CONFIG_2,			0x010 },
	{ CAS11529, CUSTOMER_WRITE, CONFIG_3,			0x018 },
	{ CAS11529, CUSTOMER_WRITE, CONFIG_4,			0x118 },
//	{ CAS11529, CUSTOMER_WRITE, CONFIG_5,			0x000 },
	{ CAS11529, CUSTOMER_WRITE, CONFIG_6,			0x020 },
//	{ CAS11529, CUSTOMER_WRITE, CONFIG_7,			0x000 },
//	{ CAS11529, CUSTOMER_WRITE, CONFIG_8,			0x000 },
//	{ CAS11529, CUSTOMER_WRITE, CONFIG_9,			0x000 },
//	{ CAS11529, CUSTOMER_WRITE, CONFIG_10,			0x000 },
//	{ CAS11529, CUSTOMER_WRITE, CONFIG_11,			0x000 },
//	{ CAS11529, CUSTOMER_WRITE, CONFIG_12,			0x000 },
//	{ CAS11529, CUSTOMER_WRITE, CONFIG_13,			0x000 },
//	{ CAS11529, CUSTOMER_WRITE, NVM_WRITE,			0x000 },
//	{ CAS11529, CUSTOMER_WRITE, QnA_WD,				0x000 },
	{ CAS11529, CUSTOMER_WRITE, WD_MODE,			0x0AA },
	{ CAS11529, CUSTOMER_WRITE, SOF_0,				0x18F },
	{ CAS11529, CUSTOMER_WRITE, SOF_1,				0x17F },
//	{ CAS11529, CUSTOMER_WRITE, VERIFY_COMMAND_0,	0x000 },
	{ CAS11529, CUSTOMER_WRITE, VERIFY_COMMAND_1,	0x00C },
//	{ CAS11529, CUSTOMER_WRITE, VERIFY_COMMAND_2,	0x000 },
//	{ CAS11529, CUSTOMER_WRITE, VERIFY_RESULT_0,	0x000 },
	{ CAS11529, CUSTOMER_WRITE, VERIFY_RESULT_1,	0x040 },
//	{ CAS11529, CUSTOMER_WRITE, MASK_0,				0x000 },
//	{ CAS11529, CUSTOMER_WRITE, MASK_1,				0x000 },
//	{ CAS11529, CUSTOMER_WRITE, MASK_2,				0x000 },
//	{ CAS11529, CUSTOMER_WRITE, DIAG_0,				0x000 },
//	{ CAS11529, CUSTOMER_WRITE, DIAG_1,				0x000 },
//	{ CAS11529, CUSTOMER_WRITE, DIAG_2,				0x000 },
//	{ CAS11529, CUSTOMER_WRITE, CONTROL,			0x000 }	
};
const size_t regDefsCnt_49107_3 = _countof( regDefs_49107_3 );

 class AWGGen			AWGLogicInputThreshold3V;
 class AWGGen			AWGLogicInputThreshold5V;
 class AWGGen			AWGWakeUpThreshold;
 class AWGGen			HA_LA_STRn_LogicInputThreshold;
 class AWGGen			HB_LB_SDI_LogicInputThreshold;
 class AWGGen			HC_LC_SCK_LogicInputThreshold;
 class AWGGen			programmingSupplySetupTimeVBB;
 class AWGGen			VIOForLogicInputThreshold;
 class AWGGen			TSDSim;
 class AWGGen			TSDActual;
 class AWGGen			TempWarning;
 class AWGGen			VregUV;
class AWGGen			VregOV;
class AWGGen			VBBOV;
class AWGGen			VBBUV;
class AWGGen			VPPUV;
class AWGGen			VIOPOR;
class AWGGen			VBBPOR;
class AWGGen			LUV_VLM0;
class AWGGen			LUV_VLM1;
class AWGGen			LOV_VLM0;
class AWGGen			LOV_VLM1;
class AWGGen			VOORUV_VLR0;
class AWGGen			VOORUV_VLR1;
class AWGGen			VOOROV_VLR0;
class AWGGen			VOOROV_VLR1;
class AWGGen			BooststrapUV;
class AWGGen			VCPUV;
class AWGGen			GateVgsUV;
class AWGGen			GateVgsUVFalling;
class AWGGen			GateVgsLUV;
class AWGGen			GateVgsLUVFalling;
class AWGGen			GateVgsOV;
class AWGGen			GateVgsLOV;
class AWGGen			LogicOV;
class AWGGen			bootcapOK;
class AWGGen			CSDis;
class AWGGen			GCap;
class AWGGen			CxHighCurrentPulse;
class AWGGen			VDS_0p45V_LS;
class AWGGen			VDS_1p00V_LS;
class AWGGen			VDS_1p20V_LS;
class AWGGen			VDS_2p10V_LS;
class AWGGen			VDS_3p15V_LS;
class AWGGen			VDS_0p45V_HS;
class AWGGen			VDS_1p00V_HS;
class AWGGen			VDS_1p20V_HS;
class AWGGen			VDS_2p10V_HS;
class AWGGen			VDS_3p15V_HS;
class AWGGen			VDS_MaxThresh;

