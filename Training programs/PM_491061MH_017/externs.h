////extern AllegroDriver_103	drv;				// Declare the handler driver class.
extern AllegroDriver_111	drv;	

extern PRODUCT				product;
extern DSC					dsc;
extern LONG					prodCode;
extern CAS					cas;
extern TEMPER				temperature;
extern TESTLIMITS			limits;	

extern TEST_FLOOR			location;
extern HANDLER				Handler2Use;
extern PROBE_PASS			probe_pass;

extern OM_491061		OM_data_491061[NUM_SITES];
extern OM_491071		OM_data_491071[NUM_SITES];
extern bool				isPostOM;

extern int 					TED_Match_flag;
extern int 					PIB_sn;
extern char					PIB_rev[20];
extern int 					ProbeCard_sn;
extern char					ProbeCard_rev[20];
extern int 					Eagle_sn;

extern cDataCache			tdc;

extern int					gSecurityLvl;

extern bool					noScan;				// if not running SCAN, skip loading the SCAN vector file (in "mclk_setup.cpp")

extern serial_data_struct	part_data[NUM_SITES];

extern registerDefaults		regDefs_49106[],  regDefs_49107[], regDefs_49107_5[], regDefs_49107_3[];
extern const size_t			regDefsCnt_49106, regDefsCnt_49107, regDefsCnt_49107_5, regDefsCnt_49107_3;


// EEPROM Global Variables
extern int					Offline;
extern int					Eagle_SN;
extern int					AppsBoard_SN;
extern int					DibBoard_SN;
extern int					DutCard_SN;
extern int					ProbeCard_SN;
extern std:: string Dev;
extern UTILSTAT_STR			utilInfo;
extern MSINFO				msinfo;

extern EEPROM_INSTANT_STAT EEPROM_PIB;
extern EEPROM_INSTANT_STAT EEPROM_PRB;
extern EEPROM_INSTANT_STAT EEPROM_UPIB;
extern bool HW_Change;
extern bool HW_first;

extern int					gage_exec_cnt;

extern bool					gUsingTDR;			// assume TDR usage is disabled unless enabled in PDF and passes TDR-measurements

extern bool					StressEnabled;		// Stress tests at probe/postbake1 & FT/HOT (warmest temps per location)
extern bool					Post_Cont;
extern bool					Post_Sup;
extern bool					Post_Scan;


extern CCustomerRegs		custMap;			// Global register image for all customer registers
extern CTestmodeRegs		tmMap;				// Global register image for all testmode registers
extern CSerialIO			serial;				// Global serial-IO instantiation for SPI reads/writes

extern	double				delta_SHOVE[NUM_SITES][10];

extern	double				VOOS_value[NUM_SITES][2];

extern	double				OSC_20MHz_internal_clk_period [NUM_SITES];

extern double				GxyCapValue[NUM_SITES][6];
extern const char			*Gxy_Names[NUM_SITES][6];

//	Tables of resources for OnFailSite()/OnTestCompletion()...
//
// APUs
extern int	CP1a[], CP2a[], CP3a[], CP4a[], CP5a[], CP6a[];
extern int	CS1Ma[], CS1Oa[], CS1Pa[];
extern int	CS2Ma[], CS2Oa[], CS2Pa[];
extern int	CS3Ma[], CS3Oa[], CS3Pa[];
extern int	DIAGa[], ENABLEa[];
extern int	GHAa[], GHBa[], GHCa[], GLAa[], GLBa[], GLCa[];
extern int	HAa[], HBa[], HCa[], LAa[], LBa[], LCa[];
extern int	LSSAa[], LSSBa[], LSSCa[];
extern int	NCa[];
extern int	PADa[];
extern int	POKa[], RESETNa[];
extern int	SAa[], SALa[], SBa[], SBLa[], SCa[], SCLa[];
extern int  SCKa[], SDIa[], SDOa[], STRNa[];
extern int	VBBa[], VIOa[], VREGa[], OORa[];
//
//	DPUs...
extern int	CSINd[], CSOUTd[], DIAGd[], ENABLEd[];
extern int	GHAd[], GHBd[], GHCd[], GHXd[], GLAd[], GLBd[], GLCd[], GLXd[], SXLd[];
extern int	HAd[], HBd[], HCd[], LAd[], LBd[], LCd[];
extern int	POKd[], RESETNd[];
extern int	SCKd[], SDId[], SDOd[], STRNd[];
//
//	MPUs...
extern int	MPU_MPU[];
//
//	QMSs...
extern int	CS1Mq[], CS1Oq[], CS1Pq[], CS2Mq[], CS2Oq[], CS2Pq[], CS3Mq[], CS3Oq[], CS3Pq[], SDOq[];
//
//	SPUs...
extern int	CAs[], CBs[], CCs[];
extern int	POKs[];
extern int	SPU_As[], SPU_Bs[], SPU_Cs[], SPU_Ds[];
extern int  VBBs[], VBRGs[], VCPs[], VIOs[], VREGs[], OORs[];

extern int *pResourceTable[];
extern const int numberOfResourcesInTable;

extern double	LimitLo[DSSIZE];
extern double	LimitHi[DSSIZE];

extern class AWGGen			AWGLogicInputThreshold3V;
extern class AWGGen			AWGLogicInputThreshold5V;
extern class AWGGen			AWGWakeUpThreshold;
extern class AWGGen			HA_LA_STRn_LogicInputThreshold;
extern class AWGGen			HB_LB_SDI_LogicInputThreshold;
extern class AWGGen			HC_LC_SCK_LogicInputThreshold;
extern class AWGGen			programmingSupplySetupTimeVBB;
extern class AWGGen			VIOForLogicInputThreshold;
extern class AWGGen			TSDSim;
extern class AWGGen			TSDActual;
extern class AWGGen			TempWarning;
extern class AWGGen			VregUV;
extern class AWGGen			VregOV;
extern class AWGGen			VBBOV;
extern class AWGGen			VBBUV;
extern class AWGGen			VPPUV;
extern class AWGGen			VIOPOR;
extern class AWGGen			VBBPOR;
extern class AWGGen			LUV_VLM0;
extern class AWGGen			LUV_VLM1;
extern class AWGGen			LOV_VLM0;
extern class AWGGen			LOV_VLM1;
extern class AWGGen			VOORUV_VLR0;
extern class AWGGen			VOORUV_VLR1;
extern class AWGGen			VOOROV_VLR0;
extern class AWGGen			VOOROV_VLR1;
extern class AWGGen			BooststrapUV;
extern class AWGGen			VCPUV;
extern class AWGGen			GateVgsUV;
extern class AWGGen			GateVgsUVFalling;
extern class AWGGen			GateVgsLUV;
extern class AWGGen			GateVgsLUVFalling;
extern class AWGGen			GateVgsOV;
extern class AWGGen			GateVgsLOV;
extern class AWGGen			LogicOV;
extern class AWGGen			bootcapOK;
extern class AWGGen			CSDis;
extern class AWGGen			GCap;
extern class AWGGen			CxHighCurrentPulse;
extern class AWGGen			VDS_0p45V_LS;
extern class AWGGen			VDS_1p00V_LS;
extern class AWGGen			VDS_1p20V_LS;
extern class AWGGen			VDS_2p10V_LS;
extern class AWGGen			VDS_3p15V_LS;
extern class AWGGen			VDS_0p45V_HS;
extern class AWGGen			VDS_1p00V_HS;
extern class AWGGen			VDS_1p20V_HS;
extern class AWGGen			VDS_2p10V_HS;
extern class AWGGen			VDS_3p15V_HS;
extern class AWGGen			VDS_MaxThresh;
