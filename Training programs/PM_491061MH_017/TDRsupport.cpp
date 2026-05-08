#include	<malloc.h>
#include	"includes.h"
#include	"externs.h"

// Configuration parameters
#define		TMU_AVG_CNT			10
enum correctType_e { USE_MAX_e, USE_MIN_e, USE_AVG_e, USE_CONST_e };

// ------===[ TDR-file modification system/rules ]===------
//
enum opCode_e { OFFSET_e, SCALAR_e, END_RULE_e };
typedef struct modRule_s
{
	opCode_e	operation;		// code: multiply or add
	char		*sectionID;		// section-name to modify or NULL for all sections
	int			*pinList;		// pinlist: pointer to array of pins <pinOrCount> elements long -- or NULL for single pin...
	int			pinOrCount;		// count-of-elements in <pinList> or individual pin (if list is NULL)
	double		value;			// value: scaler or offset value
} modRule_t;
//
// --------------------------------------------------------

//	-----------===[ TDR file record layouts ]===-----------
//
#pragma pack( push, 1 )			// TDR file is on 1-byte boundaries, so we must pack our structures to match

typedef struct recdHdr_s		// common introduction for each record-type
{
	__int16		recLen;
	__int8		recType;
} recdHdr_t;

typedef struct TDRheader_s
{
	recdHdr_t	recType;		// 10d
	__int8		fileVer;
	__int16		opIDlen;
	char *		opID;
	__int32		saveT;
} TDRheader_t;

typedef struct TDRsecHdr_s
{
	recdHdr_t	recType;		// 20d
	__int16		secIDlen;
	char *		secID;
	__int16		load;
	double		Dlevel;
	double		Rlevel;
	double		period;
	double		stepSize;
	__int16		numPins;
} TDRsecHdr_t;

typedef struct TDRpinData_s
{
	recdHdr_t	recType;		// 30d
	__int16	pinNum;
	double	tdrOfst;
} TDRpinData_t;

typedef struct TDRtail_s
{
	recdHdr_t	recType;		// 40d as documented; 50d in actual files (2009A_85)
} TDRtail_t;

#pragma pack( pop )
//
// --------------------------------------------------------

// --------------------------------------------------------
// Local prototypes...
bool checkForEmptySockets(void);
int gatherTDRfactors( bool verbose, double *pOffsets, int rptCnt = 10, correctType_e corrType = USE_MAX_e, double corrConst = 0.0 );
int dpintdrmodify( bool verbose, char *fname, modRule_t *rules );

recdHdr_t getNextRecord( FILE *pTDRfile );
long getTDRheader( FILE *pTDRfile, recdHdr_t recHdr, TDRheader_t *pHdr );
long getSectionHeader( FILE *pTDRfile, recdHdr_t recHdr, TDRsecHdr_t *pHdr );
long getPinData( FILE *pTDRfile, recdHdr_t recHdr, TDRpinData_t *pHdr );

void freeTDRheader(TDRheader_t *pHdr);
void freeSectionHeader(TDRsecHdr_t *pHdr);

// --------------------------------------------------------
// Module-local variables
const char *pinNames[] = { "STRn", "SCK", "SDI", "HA", "LA", "HB", "LB", "HC", "LC", "EN", "CSO", "SDO", "GHx", "GLx" };
enum pinIndices_e { STRN_e = 0, SCK_e, SDI_e, HA_e, LA_e, HB_e, LB_e, HC_e, LC_e, EN_e, SDO_buff_e, SDO_e, GHx_e, GLx_e };

//	 Site 1	  Site 2   Site 3   Site 4
//	-------- -------- -------- --------	
const char* DPUs[][NUM_SITES] =							//Note: DRV pins need to be first, then RCV pins
{
	{ "IO0",  "IO16",  "IO32",  "IO48" },	// STRN
	{ "IO1",  "IO17",  "IO33",  "IO49" },	// SCK
	{ "IO2",  "IO18",  "IO34",  "IO50" },	// SDI

	{ "IO4",  "IO20",  "IO36",  "IO52" },	// HA
	{ "IO5",  "IO21",  "IO37",  "IO53" },	// LA
	{ "IO6",  "IO22",  "IO38",  "IO54" },	// HB
	{ "IO7",  "IO23",  "IO39",  "IO55" },	// LB
	{ "IO8",  "IO24",  "IO40",  "IO56" },	// HC
	{ "IO9",  "IO25",  "IO41",  "IO57" },	// LC

	{ "IO11",  "IO27",  "IO43",  "IO59"	},	// EN
	
	{ "IO15",  "IO31",  "IO47",  "IO63"	},	// SDO Buffer in	//note, this isn't part of the TDR, but needs to be here for indexing reasons

	{ "IO3",  "IO19",  "IO35",  "IO51" },	// SDO
	{ "IO12",  "IO28",  "IO44",  "IO60"	},	// GHx
	{ "IO13",  "IO29",  "IO45",  "IO61"	},	// GLx
	
	
};

const int QTMUs[NUM_SITES] =
	{
	   QTMU0,  QTMU1,  QTMU2,  QTMU3
	};

int drvPins[] =
	{
		0,  16, 32, 48,		// STRN
		1,  17,	33, 49,		// SCK
		2,  18, 34, 50,		// SDI
		
		4,  20, 36, 52,		// HA
		5,  21, 37, 53,		// LA
		6,  22, 38, 54,		// HB
		7,  23, 39, 55,		// LB
		8,  24, 40, 56,		// HC
		9,  25, 41, 57,		// LC

		11, 27, 43, 59,		// EN
		
		15, 31, 47, 63,		// SDO Buffer in
	};

int rcvPins[] =
	{
		 3,	19,	35,	51,		// SDO	//Note: SDO must be the first entry, hardcoded below
		12, 28, 44, 60,		// GHx
		13, 29, 45, 61,		// GLx
	};

char *lookupPin( int pinNum, int *pSite = NULL );
char *lookupPin( int pinNum, int *pSite )
{
	const static char	Buf_size = 64;
	static char retBuf[Buf_size];
	int wid;

	if( pinNum==0)
		lwait(1);

	for( int d = 0; d < _countof(drvPins); ++d )
		if( pinNum == drvPins[d] )
		{
			if( pinNum>9)
				wid = 0;
			else
				wid = 1;

			sprintf_s( retBuf, Buf_size, "%4s_%d %*s (IO%d)",
				pinNames[d / NUM_SITES], (d % NUM_SITES)+1, wid, "", pinNum );
			if( pSite )
				*pSite = (d % NUM_SITES);
			return retBuf;
		}

	for( int r = 0; r < _countof(rcvPins); ++r )
		if( pinNum == rcvPins[r] )
		{
			if( pinNum>9)
				wid = 0;
			else
				wid = 1;

			sprintf_s( retBuf, Buf_size, "%4s_%d %*s (IO%d)",
				pinNames[ ( _countof(drvPins) + r ) / NUM_SITES ], (r % NUM_SITES)+1, wid, "", pinNum );
			if( pSite )
				*pSite = (r % NUM_SITES);
			return retBuf;
		}

	sprintf( retBuf, "N/A Pin #%d", pinNum );
	return retBuf;
}

// --------------------------------------------------------
// Entry-point to TDR system...
//
int gSiteAvail[NUM_SITES];

// checkForTDR()
//
//	pDir -			pointer to r/w folder where TDR file can be created & modified
//	pCorrection		pointer to correction-type specification: MIN, MAX, AVG {; ## }, where ## overrides number of passes at Tprop
//															  +/-#.###				 hard-coded constant to use for all sites 
bool checkForTDR( char *pDir, char *pSDOcorrection )
{
	char *pTok;
	int repeatCnt = 10;						// default: 10 samples
	correctType_e corrType = USE_MAX_e;		// default: use-max Tprop
	double corrConst = 0.0;
	bool usingTDR = false;

	if( location != PACKAGETEST )
		return false;

	for( int site = 0; site < _countof(gSiteAvail); ++site)
		gSiteAvail[site] = configcheck( CONFIG_DPU_PIN, rcvPins[site] );	// if the SDO DPIN is there, assume the site has resources

	if( pSDOcorrection )
	{
		if( (pTok= strchr( pSDOcorrection, ';' )) != NULL )
		{
			*pTok++ = '\0';
			repeatCnt = atoi( pTok );
		}

		if(      strimatch( pSDOcorrection, "MIN" ) || strimatch( pSDOcorrection, "Minimum" ) )
			corrType = USE_MIN_e;

		else if( strimatch( pSDOcorrection, "MAX" ) || strimatch( pSDOcorrection, "Maximum" ) )
			corrType = USE_MAX_e;

		else if( strimatch( pSDOcorrection, "AVG" ) || strimatch( pSDOcorrection, "Average" ) )
			corrType = USE_AVG_e;

		else // "hard-coded" value?
		{
			switch( *pSDOcorrection )
			{
			case '+':
			case '-':
			case '.':
			case '0':
			case '1':
			case '2':
			case '3':
			case '4':
			case '5':
			case '6':
			case '7':
			case '8':
			case '9':
				corrType = USE_CONST_e;
				corrConst = atof( pSDOcorrection );
				break;

			default:
				etsSetTextColor( ERROR_COLOR );
				etsprintf( "Invalid SDO-buffer propagation-delay specification...\n"
						   "  %s\n\n"
						   "Valid properties:\n"
						   "  MIN|Minimum{;##}\n"
						   "  MAX|Maximum{;##}\n"
						   "  AVG|Average{;##}\n"
						   "  {numeric-value}\n\n"
						   "where MAX specifies to use the longest Tprop found\n"
						   "      MIN specifies to use the shortest Tprop found\n"
						   "      AVG specifies to use the average Tprop found\n"
						   "      ;## optionally specifies the number of open-socket propagation-delay samples to use [default = 10]\n"
						   "  and numeric-value specifies a constant floating-point value to use for all test-sites", pSDOcorrection );
				etsSetTextColor( TEXT_COLOR );
				break;
			}
		}
	}

	char fname[BUFSIZ];
	static char *pTemps[] = { "N/A", "ROOM", "COLD", "HOT" };
	if (false)
		sprintf( fname, "%s\\%s_%s%s_Rev%s_SN%3.3d_%s.tdr",
			pDir,
			GetTestMainVariable( TEST_NAME ),
			EEPROM_PIB.description, EEPROM_PIB.readback_TED, EEPROM_PIB.readback_rev, EEPROM_PIB.readback_SN_num_int,
			pTemps[temperature] );\
	else
		sprintf( fname, "%s\\%s_491061_2753_RevA_SN001_%s.tdr", pDir, GetTestMainVariable( TEST_NAME ), pTemps[temperature] );\
	double SDObufTprop[NUM_SITES];				// repository for SDO-buffer prop-delays
	switch( gSecurityLvl ) // Who's running this? Operator or Engineer
	{
		//----------------------------------------------------------
		// Operator: must run TDR on open socket
		case 0:			
		{
			SetOperatorInstruction( 1, "*** EMPTY SOCKET TDR CALIBRATION REQUIRED ***" );

			switch( etsMessageBox( "EMPTY SOCKET CALIBRATION IS REQUIRED\n\nAre ALL test sockets empty and up to temperature?", MB_YESNO ) )
			{
				case IDYES:
				{
					if( checkForEmptySockets() != true )
					{

						etsSetTextColor( WARNING_COLOR );
						etsMessageBox( "ALL test sockets must be empty", MB_OK );
						etsSetTextColor( TEXT_COLOR );
					}

					else if( gatherTDRfactors( false, SDObufTprop, repeatCnt, corrType, corrConst ) == SUCCESS && dpintdrsave( fname ) == SUCCESS )
					{
						// TDR factor modification rules... (now that we know the Tprop values for the SDO buffers)...
						modRule_t rules[] =
						{ // Operation Section pin-list   count or pin			factor
						  // ========= ======= ======== =================	==============
							{ OFFSET_e,	NULL,  NULL,		   rcvPins[0],  SDObufTprop[0] },	// SDO_S1: add SDO-buffer Tprop for (all of) site 1
							{ OFFSET_e,	NULL,  NULL,		   rcvPins[1],  SDObufTprop[1] },	// SDO_S2: add SDO-buffer Tprop for (all of) site 2
							{ OFFSET_e,	NULL,  NULL,		   rcvPins[2],  SDObufTprop[2] },	// SDO_S3: add SDO-buffer Tprop for (all of) site 3
							{ OFFSET_e,	NULL,  NULL,		   rcvPins[3],  SDObufTprop[3] },	// SDO_S4: add SDO-buffer Tprop for (all of) site 4
							{ SCALAR_e,	NULL,  drvPins, _countof(drvPins),			  -1.0 },	// negate TDR factors for (all) drive pins
							{ END_RULE_e }
						};
						if( dpintdrmodify( false, fname, rules ) == SUCCESS )
						{
							etsprintf( "TDR factors successfully captured and saved on this tester in: \"%s\"\n", fname );
							usingTDR = true;
						}
						else
						{
							etsSetTextColor( ERROR_COLOR );
							etsprintf( "\nTDR factors failed to be captured and/or saved on this tester in: \"%s\"\n", fname );
							etsSetTextColor( TEXT_COLOR );
						}
					}
				}
				// (no break; ... fall through here)
				//			|
				//			V
				// Fall thru to IDNO in case the TDR file was unable to save/modify/reload; in Operator mode, must exit
				//			|
				//			V
				default:
				case IDNO:
				{
					if( !usingTDR )
					{
						etsMessageBox( "The test program must exit", MB_OK );
						etsfatalerror( "Empty socket calibration is required for this device test...program must exit when this is not done" );
					}
				}
			}
		}
		break;

		//----------------------------------------------------------
		// Engineer: can run TDR on open socket, or choose to reuse factors already saved, or just run w/o TDR
		case 1:
		case 2:
		{
			int task = etsMessageBox( "Do you want to capture TDR calibration factors now?\n\n"
									  " YES:\tRequires empty test sockets!\n"
									  " NO:\tLooks for previous TDR data for this PIB on this tester\n"
									  " CANCEL:\tDo not run TDR or use TDR cal-factors", MB_YESNOCANCEL );
			switch( task )
			{
				case IDCANCEL:	// Don't use TDR at all...
				default:		//	  <usingTDR> is false; so too will be <gUsingTDR>
					etsSetTextColor( WARNING_COLOR );
					etsprintf( "TDR factors will not be used\n" );
					etsSetTextColor( TEXT_COLOR );
					break;

				case IDNO:		// Try using a cal-file...
				{
					int errNo = 0;
					onerr( &errNo );
					dpintdrload( fname );
					onerr( NULL );

					switch( errNo )
					{
					char errbuf[BUFSIZ];

					case 0:		// SUCCESS
						etsprintf( "TDR factors successfully loaded on this tester from: \"%s\"\n", fname );
						usingTDR = true;
						break;

					case 1627:	// TDR file not found
						sprintf( errbuf, "TDR datafile not found...\n\n\"%s\"", fname );
						etsMessageBox( errbuf, MB_OK );
						break;	//  ...fall through...

					default:	// Other TDR data/file issue
						sprintf( errbuf, "TDR data invalid...[%d]\n%\"s\"", errNo, fname );
						etsMessageBox( errbuf, MB_OK );
						break;	//  ...fall through...
					}
				}
				// (no break; ... fall through here)
				//			|
				//			V
				// Fall thru to IDYES case from IDNO in case the TDR file was unable to load; gives user a chance to capture new ones...
				//			|
				//			V
				case IDYES:		// Gather new TDR cal-data...
				{
					if( usingTDR || task == IDCANCEL )
						break;					// fell through from IDNO (load from file) after successfully loading an existing file or request to skip it

					else if( task == IDNO )		// fell through from IDNO (load from file) after *unsuccessfully* trying to load an existing file
					{
						etsSetTextColor( WARNING_COLOR );
						etsprintf( "Failed to load TDR data ...\n" );
						etsSetTextColor( TEXT_COLOR );
						etsprintf( "  Run TDR calibration? [Click NO to skip TDR]\n" );
					}

					SetOperatorInstruction( 1, "*** EMPTY SOCKET TDR CALIBRATION IN PROGRESS ***" );
					if( etsMessageBox( "Are all test sockets empty and up to temperature?", MB_YESNO ) == IDYES )
					{
						if( checkForEmptySockets() != true )
						{
							etsMessageBox( "ALL test sockets must be empty\n\nTDR factors will not be used", MB_OK );
							etsSetTextColor( ERROR_COLOR );
							etsprintf( "TDR factors are not being used\n" );
							etsSetTextColor( TEXT_COLOR );
						}
						else
						{
							if( gatherTDRfactors( true, SDObufTprop, repeatCnt, corrType, corrConst ) == SUCCESS && dpintdrsave( fname ) == SUCCESS  )
							{
								// TDR factor modification rules... (now that we know the Tprop values for the SDO buffers)...
								modRule_t rules[] =
								{ // Operation Section pin-list   count or pin			factor
								  // ========= ======= ======== =================	==============
									{ OFFSET_e,	NULL,  NULL,		   rcvPins[0],  SDObufTprop[0] },	// SDO_S1: add SDO-buffer Tprop for (all of) site 1
									{ OFFSET_e,	NULL,  NULL,		   rcvPins[1],  SDObufTprop[1] },	// SDO_S2: add SDO-buffer Tprop for (all of) site 2
									{ OFFSET_e,	NULL,  NULL,		   rcvPins[2],  SDObufTprop[2] },	// SDO_S3: add SDO-buffer Tprop for (all of) site 3
									{ OFFSET_e,	NULL,  NULL,		   rcvPins[3],  SDObufTprop[3] },	// SDO_S4: add SDO-buffer Tprop for (all of) site 4
									{ SCALAR_e,	NULL,  drvPins, _countof(drvPins),			  -1.0 },	// negate TDR factors for (all) drive pins
									{ END_RULE_e }
								};

								if( dpintdrmodify( true, fname, rules ) == SUCCESS )		// save the collection of TDR factors for next time
								{
									etsprintf( "TDR factors successfully captured and saved on this tester in: \"%s\"\n", fname );
									usingTDR = true;
								}
							}
							else
							{
								etsSetTextColor( ERROR_COLOR );
								etsprintf( "\nTDR factors failed to be captured and/or saved on this tester in: \"%s\"\n", fname );
								etsprintf( "TDR factors are not being used\n" );
								etsSetTextColor( TEXT_COLOR );
							}
						}
					}
					else
					{
						etsMessageBox( "TDR factors will not be used", MB_OK );
						etsSetTextColor( WARNING_COLOR );
						etsprintf( "TDR factors are not being used\n" );
						etsSetTextColor( TEXT_COLOR );
					}
					break;
				}
			}
		}
	default:
		break;
	}

	return( usingTDR );
}

// --------------------------------------------------------
// Local support functions...
//
bool checkForEmptySockets(void)
{
	int pin, site, pincount;
	double Vmeas;
	double icont = -2.0;
	bool sockEmpty = true;

	cbitopen(	C11_APUTOLSSX_OR_SPI_IN_GP,			// make sure APUs are disconnected
				C14_APUTOEPAD_OR_SDO_GP,			// make sure APUs are disconnected	
				C16_SDOTODPIN_OR_BUFFER_GP,			// connect DPIN directly to SDO
				C19_APUTOSA_OR_ENABLE_GP,			// make sure APUs are disconnected
				C20_APUTOGLB_OR_LB_GP,				// make sure APUs are disconnected
				C48_SDODISC_OR_QMS_GP );			// make sure QMS is disconnected

	cbitclose(	C18_DPINDISC_OR_HX_LX_GP,			// make sure DPINs are connected to Hx and Lx
				C6_DPINTOGXYDIV_OR_DIRECT_GP,		// bypass the divider on the outputs
				C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP,	// connect DPIN to GHA
				C9_DPINMUXTOGLB_OR_GLA_GLC_GP,		// connect DPIN to GLA
				C21_GHXTOAPU_HCM_OR_DPIN_GP,		// DPIN to GHA
				C22_GLXTOAPU_HCM_OR_DPIN_GP );		// DPIN to GHA
	lwait( 3 MS );

	// We care about the SPI lines, so do a quick continuity on the lines to make sure there's no ESD diodes there
	//
	// NOTE: cannot use groups here, since groups are classified in sites and we want to test ALL sites

	alarmset( ALARM_ALL, OFF );

	pincount = _countof(pinNames)-1; //don't check the SDO buffer

	// Setup...
	for( pin = 0; pin < pincount; ++pin )
		for( site = 0; site < NUM_SITES; ++site )
			if( gSiteAvail[site] )
				dpinviset( DPUs[pin][site], DPIN_FI, icont, DPIN_10V, DPIN_8MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );
	lwait( 10 MSEC );

	// Measure/test...
	for( pin = 0; pin < pincount; ++pin )
		for( site = 0; site < NUM_SITES; ++site )
			if( gSiteAvail[site] )
			{
				Vmeas = dpinmv( DPUs[pin][site], 21, 11, site );
				if( inrange( -0.9, Vmeas, -0.2 ) )
				{
					etsSetTextColor( WARNING_COLOR );
					etsprintf( "Site %d: Pin: %-4.4s ... failed \"opens\" test ... %6.3fV\n", site+1, pinNames[pin], Vmeas );
					sockEmpty = false;
				}
			}

	// Cleanup...
	etsSetTextColor( TEXT_COLOR );
	for( pin = 0; pin < _countof(pinNames); ++pin )
		for( site = 0; site < NUM_SITES; ++site )
			if( gSiteAvail[site] )
				dpinviset( DPUs[pin][site], DPIN_OFF, 0.0, DPIN_8V, DPIN_32MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );
	lwait( 1 MSEC );

	alarmset( ALARM_ALL, ON );

	cbitclose(	C11_APUTOLSSX_OR_SPI_IN_GP,			
				C14_APUTOEPAD_OR_SDO_GP,			
				C16_SDOTODPIN_OR_BUFFER_GP,			
				C19_APUTOSA_OR_ENABLE_GP,			
				C20_APUTOGLB_OR_LB_GP,				
				C48_SDODISC_OR_QMS_GP );			

	cbitclose(	C18_DPINDISC_OR_HX_LX_GP,			
				C6_DPINTOGXYDIV_OR_DIRECT_GP,		
				C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP,	
				C9_DPINMUXTOGLB_OR_GLA_GLC_GP,		
				C21_GHXTOAPU_HCM_OR_DPIN_GP,		
				C22_GLXTOAPU_HCM_OR_DPIN_GP );		
	lwait( 3 MS );

	return sockEmpty;
}

int gatherTDRfactors( bool verbose, double *pOffsets, int rptCnt, correctType_e corrType, double corrConst )
{
	int site;
	int stat = FAILURE;
	bool success_flag;

	cbitopen(	C11_APUTOLSSX_OR_SPI_IN_GP,			// make sure APUs are disconnected
				C14_APUTOEPAD_OR_SDO_GP,			// make sure APUs are disconnected	
				C16_SDOTODPIN_OR_BUFFER_GP,			// connect DPIN directly to SDO...for now
				C19_APUTOSA_OR_ENABLE_GP,			// make sure APUs are disconnected
				C20_APUTOGLB_OR_LB_GP,				// make sure APUs are disconnected
				C48_SDODISC_OR_QMS_GP );			// make sure QMS is disconnected

	cbitclose(	C18_DPINDISC_OR_HX_LX_GP,			// make sure DPINs are connected to Hx and Lx
				C6_DPINTOGXYDIV_OR_DIRECT_GP,		// bypass the divider on the outputs
				C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP,	// connect DPIN to GHA
				C9_DPINMUXTOGLB_OR_GLA_GLC_GP,		// connect DPIN to GLA
				C21_GHXTOAPU_HCM_OR_DPIN_GP,		// DPIN to GHA
				C22_GLXTOAPU_HCM_OR_DPIN_GP );		// DPIN to GHA
	lwait( 3 MS );

	if( dpintdr( "TDR_Group", "TDR_3p3V", DPIN_TDR_OPEN, DIG_HI, DIG_HI * 0.75, 80.0, 0.1 ) != SUCCESS )					// Get TDR data for all pins
		success_flag = false;
	else
		success_flag = true;

	cbitopen(	C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP );	// route DPIN to SDO buffer for reference
	cbitclose(	C16_SDOTODPIN_OR_BUFFER_GP,				// route SDO via buffer
				C15_SDOBUFFINTOSDO_OR_DPIN_GP );		// route D15 to SDO buffer input

	lwait( 3 MS );

	if( success_flag )
	{
		if( corrType == USE_CONST_e )
		{
			for( site = 0; site < NUM_SITES; ++site )
				if( gSiteAvail[site] )
					pOffsets[site] = corrConst;
		}
		else
		{
			double *withBuf = (double *)calloc( rptCnt * NUM_SITES, sizeof(double) );
			double withBufSngl[NUM_SITES];
			double stdev;

			alarmset( ALARM_ALL, OFF );

			for( site = 0; site < NUM_SITES; ++site )
				if( gSiteAvail[site] )
				{
					dpinforce( DPUs[SDO_buff_e][site], "0", 3.3, 0.4, site );	//set SDO buffer input low
					dpinforce( DPUs[SDO_e][site], "-", 3.3, 0.4, site );		//tristate the SDO buffer output
					dpinviset( DPUs[GHx_e][site], DPIN_LOAD, DIG_HI/2, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//set SDO buffer reference

					dpinrcvset( DPUs[SDO_buff_e][site], DPIN_RCV_IO, (DIG_HI/2)*0.7, DPIN_IGNORE_LEVEL, site );
					dpinrcvset( DPUs[SDO_e][site], DPIN_RCV_IO, (5.0) / 2.0, DPIN_IGNORE_LEVEL, site );

					qtmumode(  QTMUs[site], QTMU_TIMER, QTMU_ARMOUTOFF );
					qtmustart( QTMUs[site], DPUs[SDO_buff_e][site], QTMU_DRVH, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );
					qtmustop(  QTMUs[site], DPUs[SDO_e][site], QTMU_RCVH, QTMU_POS, 0, QTMU_NOFILTER, 0.0 );

					withBufSngl[site] = 0;
				}
			lwait( 3 MSEC );

			for( site = 0; site < NUM_SITES; ++site )
				if( gSiteAvail[site] )
				{
					dpinforce( DPUs[SDO_buff_e][site], "1", 3.3, 0.4, site );	// a strange AC-coupled glitch happens on the first one of these?
					dpinforce( DPUs[SDO_buff_e][site], "0", 3.3, 0.4, site );
				}

			// now with the buffer in place...
			for( site = 0; site < NUM_SITES; ++site )
			{
				if( gSiteAvail[site] )
					for( int i = 0; i < rptCnt; ++i )
					{
						qtmuarm( QTMUs[site], "AUTO", 1, QTMU_EDGE, QTMU_POS );
						lwait( 3 MSEC );
						dpinforce( DPUs[SDO_buff_e][site], "1", 3.3, 0.4, site );

						withBuf[site*rptCnt + i] = qtmumt( QTMUs[site], QTMU_READTIME, 0, -1, -1, 1 );

						withBufSngl[site] += withBuf[site*rptCnt + i];

						dpinforce( DPUs[SDO_buff_e][site], "0", 3.3, 0.4, site );
					}
			}

			if( verbose ) etsprintf( "\nSDO Buffer specs: [%d samples]\n", rptCnt );
			for( site = 0; site < NUM_SITES; ++site )
				if( gSiteAvail[site] )
				{
					withBufSngl[site] /= (double)rptCnt;

					double min = DBL_MAX, max = 0.0;
					for( int i = 0; i < rptCnt; ++i )
					{
						if( withBuf[site*rptCnt + i] < min ) min = withBuf[site*rptCnt + i];
						else if (withBuf[site*rptCnt + i] > max ) max = withBuf[site*rptCnt + i];
					}

					switch( corrType )
					{
					case USE_AVG_e:	pOffsets[site] = withBufSngl[site]; break;
					case USE_MIN_e:	pOffsets[site] = min; break;
					case USE_MAX_e:	pOffsets[site] = max; break;
					}
				}

			// Cleanup
			for( site = 0; site < NUM_SITES; ++site )
				if( gSiteAvail[site] )
				{
					dpinforce( DPUs[SDO_buff_e][site], "-", 3.3, 0.4, site );	//set SDO buffer input low
					dpinforce( DPUs[SDO_e][site], "-", 3.3, 0.4, site );		//tristate the SDO buffer output
					dpinviset( DPUs[GHx_e][site], DPIN_OFF, DIG_HI/2, DPIN_8V, DPIN_2MA, DPIN_CLAMP_OFF, DPIN_CLAMP_OFF, site );	//set reference
					dpinrcvset( DPUs[SDO_e][site], DPIN_OFF, DPIN_IGNORE_LEVEL, DPIN_IGNORE_LEVEL, site );
					qtmumode( QTMUs[site], QTMU_OFF, QTMU_ARMOUTOFF );
				}

			
			lwait( 2 MSEC );

			alarmset( ALARM_ALL, ON );

			free( withBuf );
		}

		stat = SUCCESS;
	}

	cbitopen(	C18_DPINDISC_OR_HX_LX_GP,			// make sure DPINs are connected to Hx and Lx
				C6_DPINTOGXYDIV_OR_DIRECT_GP,		// bypass the divider on the outputs
				C7_DPINMUXTOSDO_GHB_OR_GHA_GHC_GP,	// connect DPIN to GHA
				C9_DPINMUXTOGLB_OR_GLA_GLC_GP,		// connect DPIN to GLA
				C21_GHXTOAPU_HCM_OR_DPIN_GP,		// DPIN to GHA
				C22_GLXTOAPU_HCM_OR_DPIN_GP,		// DPIN to GHA
				C16_SDOTODPIN_OR_BUFFER_GP,			// route SDO via buffer
				C15_SDOBUFFINTOSDO_OR_DPIN_GP );	// route D15 to SDO buffer input

	return stat;
}

// --------------------------------------------------------
// Since the utilities subtract the negative TDR factors from the edges of driver-pins -- the net effect is for the system
// to delay the edges, rather than anticipate them.  We need to go through the TDR data and negate the negative driver factors
// so they subtract from the timing edges instead of adding to them.
//
// Also, since we cannot do a TDR to the SDO output-buffers -- or through them -- we TDR to the SDO pin and we measure the
// propagation delay of the SDO-buffers.  We then need to add the propagation delay values to the SDO TDR factors, so the receive
// edges are strobed that much later.
//
// From "dpintdrsave()" documentation...
//		+-----------------------------------------------------------------------------------------------
//		| File Ordering:
//		|	Header Record –		10
//		|
//		|	TDR Section 1 -		20
//		|		Pin 1 Value –	30
//		|			:
//		|			:
//		|		Pin ‘N’ Value - 30
//		|
//		|	TDR Section 2 –		20
//		|		Pin 1 Value –	30
//		|			:
//		|			:
//		|
//		|		Pin ‘N’ Value - 30
//		|			:
//		|			:
//		|
//		|	TDR Section 'M' –	20
//		|		Pin 1 Value –	30
//		|			:
//		|			:
//		|		Pin ‘N’ Value - 30
//		|
//		|	Footer Record –		40 [Actual record-ID seems to be 50d]
//		|
//		| The TDR File contains only one 10 and one 40 record.  It contains multiple 20 and 30
//		| pairs – one for each TDR setup saved in the file.
//		+-------------------------------
//
int dpintdrmodify( bool verbose, char *fname, modRule_t *pRules )
{
	FILE *pTDRfile = fopen( fname, "rb+" );
	long seekPtr = 0L;
	int tokcnt = 0;
	int stat = FAILURE;

	if( pTDRfile )
	{
		bool done = false, modified = false;
		modRule_t *pRuleList;
		recdHdr_t nextRecdID;
		TDRheader_t hdr;
		TDRsecHdr_t secHdr;
		TDRpinData_t pinData;
		char *pCurSecName = NULL;

		// check rev-level of EagleVision to know if sign-correction is needed or not!

		do {
			nextRecdID = getNextRecord( pTDRfile );
			switch( nextRecdID.recType )
			{
			case 10: // File header record
				getTDRheader( pTDRfile, nextRecdID, &hdr );
				if( verbose )
				{
					etsprintf( "\nTDR factor file information:\n" );
					etsprintf( "  File:    \"%s\"\n", fname );
					etsprintf( "  Version: %d\n", hdr.fileVer );
					etsprintf( "  User:    %s\n", hdr.opID );
				}
				break;

			case 20: // Section header record
				if( pCurSecName )
					freeSectionHeader( &secHdr ), pCurSecName = NULL;
				getSectionHeader( pTDRfile, nextRecdID, &secHdr );
				pCurSecName = secHdr.secID;
				if( verbose )
				{
					etsprintf( "\nTDR factor set:\n" );
					etsprintf( "  Name: \"%s\"\n", secHdr.secID );
					etsprintf( "  Driven @%g V\n", secHdr.Dlevel );
					etsprintf( "  Strobe @%g V\n", secHdr.Rlevel );
					etsprintf( "  Step:   %g nS\n",   secHdr.stepSize );
					etsprintf( "  Period: %g nS\n\n", secHdr.period );
				}
				break;

			case 30: // Section data record
				modified = false;
				if( (seekPtr= getPinData( pTDRfile, nextRecdID, &pinData )) >= 0L )
				{
					bool rule_exists = false;

					for( pRuleList = pRules; pRuleList->operation != END_RULE_e; ++pRuleList )
					{
						if( pRuleList->sectionID == NULL || strimatch( pRuleList->sectionID, pCurSecName ) )
						{
							if( pRuleList->pinList == NULL )	// individual pin rule
							{
								if( pRuleList->pinOrCount == pinData.pinNum )
								{
									int site;
									char *pPinDesc = lookupPin( pinData.pinNum, &site);
									
									if( verbose && gSiteAvail[site] ) etsprintf( "    %s: TDR value = %6.2f nS", pPinDesc, pinData.tdrOfst );

									switch( pRuleList->operation )
									{
									case SCALAR_e: 
										pinData.tdrOfst *= pRuleList->value; 
										if( verbose && gSiteAvail[site] ) etsprintf( " * %g\n", pRuleList->value );
										modified = true; 
										break;
									case OFFSET_e: 
										pinData.tdrOfst += pRuleList->value; 
										if( verbose && gSiteAvail[site] ) etsprintf( " + %g\n", pRuleList->value );
										modified = true; 
										break;
									}
									rule_exists = true;
								}
							}
							else								// list-of-pins rule
							{
								for( int i = 0; i < pRuleList->pinOrCount; ++i )
									if( pRuleList->pinList[i] == pinData.pinNum )
									{
										int site;
										char *pPinDesc = lookupPin( pinData.pinNum, &site);

										if( verbose && gSiteAvail[site] ) etsprintf( "    %s: TDR value = %6.2f nS", pPinDesc, pinData.tdrOfst );
										switch( pRuleList->operation )
										{
										case SCALAR_e: 
											pinData.tdrOfst *= pRuleList->value; 
											if( verbose && gSiteAvail[site] ) etsprintf( " * %g\n", pRuleList->value );
											modified = true; 
											break;
										case OFFSET_e: pinData.tdrOfst += pRuleList->value; 
											if( verbose && gSiteAvail[site] ) etsprintf( " + %g\n", pRuleList->value );
											modified = true; 
											break;
										}

										rule_exists = true;
									}
							}
						}
					}

					if( !rule_exists )
					{
						int site;
						char *pPinDesc = lookupPin( pinData.pinNum, &site);

						if( verbose && gSiteAvail[site] ) etsprintf( "    %s: TDR value = %6.2f nS \n", pPinDesc, pinData.tdrOfst );
					}
				}

				if( modified )
				{
					fseek( pTDRfile, seekPtr, SEEK_SET );
					fwrite( &pinData, sizeof(TDRpinData_t), 1, pTDRfile );
					fseek( pTDRfile, 0, SEEK_CUR );	// sync the read-ptr with the write-ptr! ...
				}	// (see https://stackoverflow.com/questions/1713819/why-is-fseek-or-fflush-always-required-between-reading-and-writing-in-the-update)
				break;

			case 50: // Tail record (in reality)		*** Need to report this error to ETS/Teradyne ***
			case 40: // Tail record (as documented)
				stat = SUCCESS;
				done = true;
				break;

			default: // Unrecognized record-header type -- catch-all; shouldn't get here
			case 0:  // Bad record header read
				etsSetTextColor( ERROR_COLOR );
				etsprintf( "\nTDR file error ... unexpected record-type encountered...\n  Record-length: %3d\n  Record-type:   %3d\n", nextRecdID.recLen, nextRecdID.recType );
				etsSetTextColor( TEXT_COLOR );
				done = true;
				break;
			}
		} while( !done );

		if( verbose ) etsprintf( "\n" );

		// done with fields
		freeTDRheader( &hdr );
		freeSectionHeader( &secHdr );

		fclose( pTDRfile );
	}
	else
	{
		etsSetTextColor( ERROR_COLOR );
		etsprintf( "TDR factors were not stored or could not be opened from: \"%s\"\n", fname );
		etsSetTextColor( ERROR_COLOR );
	}

	if( stat == SUCCESS )
	{
		int errNo = 0;
		onerr( &errNo );
		dpintdrload( fname );		// reload the modified file
		onerr( NULL );

		switch( errNo )
		{
		char errbuf[BUFSIZ];

		case 0:		// SUCCESS
			etsprintf( "TDR factors successfully reloaded on this tester from: \"%s\"\n", fname );
			break;

		case 1627:	// TDR file not found
			sprintf( errbuf, "TDR datafile not found...\n\n\"%s\"", fname );
			etsMessageBox( errbuf, MB_OK );
			stat = FAILURE;
			break;

		default:	// Other TDR data/file issue
			sprintf( errbuf, "TDR data invalid...[%d]\n%\"s\"", errNo, fname );
			etsMessageBox( errbuf, MB_OK );
			stat = FAILURE;
			break;
		}
	}

	return stat;
}

/*	------===[ TDR file accessors ]===------ */

// Reads the common header from any record-type.
// Leaves file-pointer pointing at next record-specific data.
// Returns structure with record-length and record-type
recdHdr_t getNextRecord( FILE *pTDRfile )
{
	int tokcnt = 0;
	recdHdr_t retRecd = {0,0};

	if( 1 == fscanf(pTDRfile, "%2c", &retRecd.recLen) ) ++tokcnt;		// len
	if( 1 == fscanf(pTDRfile, "%c",  &retRecd.recType) ) ++tokcnt;		// type

	return retRecd;
}

long getTDRheader( FILE *pTDRfile, recdHdr_t recHdr, TDRheader_t *pHdr )
{
	long floc = ftell( pTDRfile ) - sizeof(recdHdr_t);
	int tokcnt = 2;													// 2 tokens in the common record-headder

	pHdr->recType = recHdr;
	pHdr->opID = NULL;	// nul-out the string/heap-ptr
	if( 1 == fscanf(pTDRfile, "%c",  &pHdr->fileVer) ) ++tokcnt;	// ver
	if( 1 == fscanf(pTDRfile, "%2c", &pHdr->opIDlen) ) ++tokcnt;	// len - operator ID

	pHdr->opID = (char *)malloc( pHdr->opIDlen );
	if( 1 == fscanf(pTDRfile, "%[^\0]%*c", pHdr->opID) ) ++tokcnt;	// operator ID

	if( 1 == fscanf(pTDRfile, "%4c", &pHdr->saveT) ) ++tokcnt;		// saved time/date

	fseek( pTDRfile, floc + pHdr->recType.recLen, SEEK_SET );		// seek to the end of this record, but...
	return (tokcnt == 6)? floc : -1L;								// if all fields were read, return head of this block
}

long getSectionHeader( FILE *pTDRfile, recdHdr_t recHdr, TDRsecHdr_t *pHdr )
{
	long floc = ftell( pTDRfile ) - sizeof(recdHdr_t);
	int tokcnt = 2;													// 2 tokens in the common record-headder

	pHdr->recType = recHdr;
	pHdr->secID = NULL;	// nul-out the string/heap-ptr

	if( 1 == fscanf(pTDRfile, "%2c", &pHdr->secIDlen) ) ++tokcnt;	// len - section ID

	pHdr->secID = (char *)malloc( pHdr->secIDlen );
	if( 1 == fscanf(pTDRfile, "%[^\0]%*c", pHdr->secID) ) ++tokcnt;	// section ID

	if( 1 == fscanf(pTDRfile, "%2c", &pHdr->load) ) ++tokcnt;		// TDR pin loading

	if( 1 == fscanf(pTDRfile, "%8c", &pHdr->Dlevel) ) ++tokcnt;		// drive-voltage
	if( 1 == fscanf(pTDRfile, "%8c", &pHdr->Rlevel) ) ++tokcnt;		// receive thresh
	if( 1 == fscanf(pTDRfile, "%8c", &pHdr->period) ) ++tokcnt;		// period
	if( 1 == fscanf(pTDRfile, "%8c", &pHdr->stepSize) ) ++tokcnt;	// step

	if( 1 == fscanf(pTDRfile, "%2c", &pHdr->numPins) ) ++tokcnt;	// step

	fseek( pTDRfile, floc + pHdr->recType.recLen, SEEK_SET );		// seek to the end of this record, but...
	return (tokcnt == 10)? floc : -1L;								// if all fields were read, return head of this block
}

long getPinData( FILE *pTDRfile, recdHdr_t recHdr, TDRpinData_t *pHdr )
{
	long floc = ftell( pTDRfile ) - sizeof(recdHdr_t);
	int tokcnt = 2;													// 2 tokens in the common record-headder

	pHdr->recType = recHdr;
	if( 1 == fscanf(pTDRfile, "%2c", &pHdr->pinNum) ) ++tokcnt;		// TDR pin number
	if( 1 == fscanf(pTDRfile, "%8c", &pHdr->tdrOfst) ) ++tokcnt;	// TDR offset

	fseek( pTDRfile, floc + pHdr->recType.recLen, SEEK_SET );		// seek to the end of this record, but...
	return (tokcnt == 4)? floc : -1L;								// if all fields were read, return head of this block
}

void freeTDRheader(TDRheader_t *pHdr)
{
	if( pHdr->opID ) free( pHdr->opID ), pHdr->opID = NULL;
}

void freeSectionHeader(TDRsecHdr_t *pHdr)
{
	if( pHdr->secID ) free( pHdr->secID ), pHdr->secID = NULL;
}

