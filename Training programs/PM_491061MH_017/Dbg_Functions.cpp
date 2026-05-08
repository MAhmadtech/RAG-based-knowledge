// Dbg_Functions.cpp
//
//	Purpose:	Exposes a (command-line) user-interface to the DUTs through the Immediate Window of the VisualStudio environment
//
#include "includes.h"

#define	DBG_PRINT_COLOR		YEL
#define	NORMAL_COLOR		WHT

char *regName[] = 
{
	"config0",		"config1",		"config2",		"config3",		"config4",		"config5",		"config6",		"config7",
	"config8",		"config9",		"config10",		"config11",		"config12",		"config13",		"config14",
	"NVMwrite",		
	"QnA_WatchDog",	"WDmode",
	"SOFault0",		"SOFault1",
	"verifyCmd0",	"verifyCmd1",	"verifyCmd2",
	"verifyRslt0",	"verifyRslt1",
	"Mask0",		"Mask1",		"Mask2",
	"Diag0",		"Diag1",		"Diag2",
	"Cntrl"
};
size_t	longestRegName = 0;

char *tmodeName[] = 
{
	"dtmux",		"int_test0",	"force",		"mask",	
	"undef4",	
	"eeconf0",		"eedata0",		"eedata1",		"eedata2",		"eedata3",		"eectrl0",		"eectrl1",		"eestat",	
	"undef13",		"undef14",		"undef15",		"undef16",		"undef17",		"undef18",		"undef19",		"undef20",		"undef21",
	"fscal",
	"b_chp",
	"t3_chp0",		"t3_chp1",
	"spare0",
	"ext_test0",	"ext_test1",	"ext_test2",
	"dft_test0",	"dft_test1",
};
size_t	longestTmodeName = 0;

char *decodeCustReg( pCustRegs pReg, int regNo, char *buf, size_t len );
char *decodeTmodeReg( pTestmodeRegs pReg, int regNo, char *buf, size_t len );

	
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//		 _   _      _ 
//		| | | | ___| |_ __  
//		| |_| |/ _ \ | '_ \ 
//		|  _  |  __/ | |_) |
//		|_| |_|\___|_| .__/ 
//					 |_|    
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//
//	Please be sure to add a description of commands that you enter (or change) to this function so the end-user knows they can type:
//		help()
//	into the Immediate Window and see a meory-jogging description of command that have been implemented for them.  All output from
//	these functions will appear in the output window of the *test-program* (TestExecutive), so when using the Immediate Window in
//	VisualStudio, be sure to uncover the left side of the TestExecutive window.
//
//	Just pile the help strings into the <helpStrgs> array, keeping in mind that C/C++ will parse the lines at compile-time, looking
//	for escape characters.  I don't think that "etsprintf()" knows what to do with "\t"; it *does* start a new line upon "\n" (and
//	will not automatically interject new-lines -- so don't forget about them).  Also, don't forget about the commas separating the
//	strings.  [You actually can leave a few of them out and the C compiler will just concatenate them into a single - long - string;
//	but at some point, the string will be too long for some function/utility and will lead to "unexpected results"].
//
void help(void)
{
	char *helpStrgs[] =
	{
	//	Character spacing "ruler"
	//	-------------------------																			1...............................1
	//	          1........12........23........34........45........56........67........78........89........90........01........12........23.3
	//   123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012
        "\"Live\" Port Readers\n",
        "    r_cust(adrs)         - Read from a CUSTOMER register; use <adrs> == -1: read from them all\n",
        "    r_tm(adrs)           - Read from a TESTMODE register; use <adrs> == -1: read from them all\n",
//      "    r_eeprom(adrs)       - Read from an EEPROM register\n",
        "\n",
        "\"Shadow\" Memeory Readers\n",
        "    r_cmap(adrs)         - Print the value in CUSTOMER shadow-memory; use <adrs> == -1: read from them all\n",
        "    r_tmap(adrs)         - Print the value in TESTMODE shadow-memory; use <adrs> == -1: read from them all\n",
//		"    r_eeprom(adrs)       - Read from an EEPROM register\n",
        "\n",
        "Port Writers\n",
        "    w_cust(adrs,value)   - Write to a CUSTOMER register (content only)\n",							// Unfortuntely there seems to be an issue
        "    w_tm(adrs,value)     - Write to a TESTMODE register (content only)\n",							// with pop-ups being launched from the
//      "    w_cust(adrs,value)   - Write to a CUSTOMER register; use <value> == -99 for pop-up form\n",	// Immediate Window (system effectively hangs)
//      "    w_tm(adrs,value)     - Write to a TESTMODE register; use <value> == -99 for pop-up form\n",	// I am guessing it is a message-pump/MFC
//      "    w_eeprom(adrs,value) - Write to an EEPROM register\n",											// 
        "\n",																								
        " ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ \n",
        "Parameters\n",
        "    adrs                 - the address/port-number to be accessed\n",
        "    value                - the data to be written to the <content> portion of the frame (RW & parity are automatically computed)\n",
        "\n",
        " ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ \n",
        "Notes\n",
        "  * C syntax is used by the Immediate Window.  Therefore, function-names are case-sensitive.\n",
		"  * Full register content is shown as hex (with a \'0x\' prefix) and decimal (with a trailing \'d\')\n",
		"  * Single-bit fields are presented as [0] or [1]\n",
		"  * Multi-bit fields are displayed in decimal (with a trailing \'d\')\n",
		"  * Using the Immediate Window to update a field:\n",
        "     // Example session to set the VLM bit of config6\n",
        "       ? custMap.config6.bcom.VLM\n",
		"       0\n"
		"       custMap.config6.bcom.VLM = 1\n",
		"       1\n",
		"       serial.write( custMap.config6.frame.w )\n",
		"       serial.run()\n",
        "\n",
        "<End of help>\n"
        "\n",
    };

	etsSetTextColor( DBG_PRINT_COLOR );
	for( int i = 0; i < _countof(helpStrgs); ++i )
		etsprintf( "%s", helpStrgs[i] );
	etsSetTextColor( NORMAL_COLOR );
}

// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//		 ____                _               
//		|  _ \ ___  __ _  __| | ___ _ __ ___ 
//		| |_) / _ \/ _` |/ _` |/ _ \ '__/ __|
//		|  _ <  __/ (_| | (_| |  __/ |  \__ \
//		|_| \_\___|\__,_|\__,_|\___|_|  |___/
//
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// Read and report the content of the TEST-MODE shadow memory
int r_tmap( int regNo )
{
	int				site;
	serialFrame		regInfo;
	pTestmodeRegs	pReg;
	UWORD			regData;
	char			buf[BUFSIZ];

	// For nicer formatting, find out what the longest name of a register is (just once)
	if( longestTmodeName == 0 )
		for( int i = 0; i < _countof( tmodeName); ++i )
			if( strlen( tmodeName[i] ) > longestTmodeName)
				longestTmodeName = strlen( tmodeName[i] );

	// Change the output-pane text color...
	etsSetTextColor( DBG_PRINT_COLOR );

	// If we've been asked to dump all register values...
	if( regNo == -1 )
	{
		etsprintf( "\n --=[ TEST MODE ]=--\n" );
		for( int i = 0; i < 32; ++i )	// ...recurse on calls back to this function for each possible register-number
			if( (inrange( TM_R0, i, TM_R11 ) || inrange( TM_R22, i, TM_R31 )) && (i != TM_R4) )
				r_tmap( i );
		etsprintf( "\n" );
		return SUCCESS;
	}

	switch( regNo )
	{
	// validate the register-number...
	default:
		etsprintf( ">> Illegal register number %d (%s::serial.read) <<\n", regNo, __FUNCTION__ );
		return FAILURE;

	// "read" the shadow register(s)...
	case TM_R0:  regData = (pReg.dtmux		= &tmMap.dtmux)->		frame.fields.content; break;
	case TM_R1:	 regData = (pReg.int_test0	= &tmMap.int_test0)->	frame.fields.content; break;
	case TM_R2:  regData = (pReg.force		= &tmMap.force)->		frame.fields.content; break;
	case TM_R3:  regData = (pReg.mask		= &tmMap.mask)->		frame.fields.content; break;
//	case TM_R4:  regData = (pReg.undef4		= &tmMap.undef4)->		frame.fields.content; break;	// undefined
	case TM_R5:  regData = (pReg.eeconf0	= &tmMap.eeconf0)->		frame.fields.content; break;
	case TM_R6:  regData = (pReg.eedata0	= &tmMap.eedata0)->		frame.fields.content; break;
	case TM_R7:  regData = (pReg.eedata1	= &tmMap.eedata1)->		frame.fields.content; break;
	case TM_R8:  regData = (pReg.eedata2	= &tmMap.eedata2)->		frame.fields.content; break;
	case TM_R9:  regData = (pReg.eedata3	= &tmMap.eedata3)->		frame.fields.content; break;
	case TM_R10: regData = (pReg.eectrl0	= &tmMap.eectrl0)->		frame.fields.content; break;
	case TM_R11: regData = (pReg.eectrl1	= &tmMap.eectrl1)->		frame.fields.content; break;
	case TM_R12: regData = (pReg.eestat		= &tmMap.eestat)->		frame.fields.content; break;
//	case TM_R13: regData = (pReg.undef13	= &tmMap.undef13)->		frame.fields.content; break;	// undefined
//	case TM_R14: regData = (pReg.undef14	= &tmMap.undef14)->		frame.fields.content; break;	// undefined
//	case TM_R15: regData = (pReg.undef15	= &tmMap.undef15)->		frame.fields.content; break;	// undefined
//	case TM_R16: regData = (pReg.undef16	= &tmMap.undef16)->		frame.fields.content; break;	// undefined
//	case TM_R17: regData = (pReg.undef17	= &tmMap.undef17)->		frame.fields.content; break;	// undefined
//	case TM_R18: regData = (pReg.undef18	= &tmMap.undef18)->		frame.fields.content; break;	// undefined
//	case TM_R19: regData = (pReg.undef19	= &tmMap.undef19)->		frame.fields.content; break;	// undefined
//	case TM_R20: regData = (pReg.undef20	= &tmMap.undef20)->		frame.fields.content; break;	// undefined
//	case TM_R21: regData = (pReg.undef21	= &tmMap.undef21)->		frame.fields.content; break;	// undefined
	case TM_R22: regData = (pReg.fscal		= &tmMap.fscal)->		frame.fields.content; break;
	case TM_R23: regData = (pReg.b_chp		= &tmMap.b_chp)->		frame.fields.content; break;
	case TM_R24: regData = (pReg.t3_chp0	= &tmMap.t3_chp0)->		frame.fields.content; break;
	case TM_R25: regData = (pReg.t3_chp1	= &tmMap.t3_chp1)->		frame.fields.content; break;
	case TM_R26: regData = (pReg.spare0		= &tmMap.spare0)->		frame.fields.content; break;
	case TM_R27: regData = (pReg.ext_test0	= &tmMap.ext_test0)->	frame.fields.content; break;
	case TM_R28: regData = (pReg.ext_test1	= &tmMap.ext_test1)->	frame.fields.content; break;
	case TM_R29: regData = (pReg.ext_test2	= &tmMap.ext_test2)->	frame.fields.content; break;
	case TM_R30: regData = (pReg.dft_test0	= &tmMap.dft_test0)->	frame.fields.content; break;
	case TM_R31: regData = (pReg.dft_test1	= &tmMap.dft_test1)->	frame.fields.content; break;
	}
	etsprintf( "Reg: %2u: %-*.*s   Value: 0x%03X (%dd) ... %s\n", 
		regNo, longestTmodeName, longestTmodeName, tmodeName[regNo], 
		regData, regData,
		decodeTmodeReg( pReg, regNo, buf, sizeof(buf) ) );
	etsSetTextColor( NORMAL_COLOR );
	return SUCCESS;
}

// Read and report the content of the CUSTOMER shadow memory (will indicate last-written data *if* <custMap> was used to do the writing)
int r_cmap( int regNo )
{
	int			site;
	serialFrame regInfo;
	pCustRegs	pReg;
	UWORD		regData;
	char		buf[BUFSIZ];

	// For nicer formatting, find out what the longest name of a register is (just once)
	if( longestRegName == 0 )
		for( int i = 0; i < _countof( regName ); ++i )
			if( strlen( regName[i] ) > longestRegName )
				longestRegName = strlen( regName[i] );

	// Change the output-pane text color...
	etsSetTextColor( DBG_PRINT_COLOR );

	// If we've been asked to dump all register values...
	if( regNo == -1 )
	{
		etsprintf( "\n --=[ SHADOW MODE ]=--\n" );
		for( int i = 0; i < 32; ++i )	// ...recurse on calls back to this function for each possible register-number
			switch( i )
			{
				case CUST_R23:	// read-only
				case CUST_R24:	// read-only
				case CUST_R28:	// read-only
				case CUST_R29:	// read-only
				case CUST_R30:	// read-only
					break;

				case CUST_R1:	// unused on '107
				case CUST_R14:	// unused on '107
					if( !(product == A491061) ) break;
				default:
					r_cmap( i );
					break;
			}
		etsprintf( "\n" );
		return SUCCESS;
	}

	switch( regNo )
	{
	// validate the register-number...
	default:
		etsprintf( ">> Illegal register number %d (%s::serial.read) <<\n", regNo, __FUNCTION__ );
		return FAILURE;

	// "read" the shadow register(s)...
	case CUST_R1:
		if( !(product == A491061) ) return FAILURE;		// no CONFIG1 on the '107
		regData = (pReg.config1 = &custMap.config1)->frame.fields.content; 
		break;

	case CUST_R14:
		if( !(product == A491061) ) return FAILURE;		// no CONFIG14 on the '107
		regData = (pReg.config14 = &custMap.config14)->frame.fields.content; 
		break;

	case CUST_R0:  regData = (pReg.config0		= &custMap.config0)->		frame.fields.content; break;
	case CUST_R2:  regData = (pReg.config2		= &custMap.config2)->		frame.fields.content; break;
	case CUST_R3:  regData = (pReg.config3		= &custMap.config3)->		frame.fields.content; break;
	case CUST_R4:  regData = (pReg.config4		= &custMap.config4)->		frame.fields.content; break;
	case CUST_R5:  regData = (pReg.config5		= &custMap.config5)->		frame.fields.content; break;
	case CUST_R6:  regData = (pReg.config6		= &custMap.config6)->		frame.fields.content; break;
	case CUST_R7:  regData = (pReg.config7		= &custMap.config7)->		frame.fields.content; break;
	case CUST_R8:  regData = (pReg.config8		= &custMap.config8)->		frame.fields.content; break;
	case CUST_R9:  regData = (pReg.config9		= &custMap.config9)->		frame.fields.content; break;
	case CUST_R10: regData = (pReg.config10		= &custMap.config10)->		frame.fields.content; break;
	case CUST_R11: regData = (pReg.config11		= &custMap.config11)->		frame.fields.content; break;
	case CUST_R12: regData = (pReg.config12		= &custMap.config12)->		frame.fields.content; break;
	case CUST_R13: regData = (pReg.config13		= &custMap.config13)->		frame.fields.content; break;
	case CUST_R15: regData = (pReg.NVMwrite		= &custMap.NVMwrite)->		frame.fields.content; break;
	case CUST_R16: regData = (pReg.QnA_WatchDog = &custMap.QnA_WatchDog)->	frame.fields.content; break;
	case CUST_R17: regData = (pReg.WDmode		= &custMap.WDmode)->		frame.fields.content; break;
	case CUST_R18: regData = (pReg.SOFault0		= &custMap.SOFault0)->		frame.fields.content; break;
	case CUST_R19: regData = (pReg.SOFault1		= &custMap.SOFault1)->		frame.fields.content; break;
	case CUST_R20: regData = (pReg.verifyCmd0	= &custMap.verifyCmd0)->	frame.fields.content; break;
	case CUST_R21: regData = (pReg.verifyCmd1	= &custMap.verifyCmd1)->	frame.fields.content; break;
	case CUST_R22: regData = (pReg.verifyCmd2	= &custMap.verifyCmd2)->	frame.fields.content; break;
//	case CUST_R23: regData = (pReg.verifyRslt0	= &custMap.verifyRslt0)->	frame.fields.content; break;	// read-only
//	case CUST_R24: regData = (pReg.verifyRslt1	= &custMap.verifyRslt1)->	frame.fields.content; break;	// read-only
	case CUST_R25: regData = (pReg.Mask0		= &custMap.Mask0)->			frame.fields.content; break;
	case CUST_R26: regData = (pReg.Mask1		= &custMap.Mask1)->			frame.fields.content; break;
	case CUST_R27: regData = (pReg.Mask2		= &custMap.Mask2)->			frame.fields.content; break;
//	case CUST_R28: regData = (pReg.Diag0		= &custMap.Diag0)->			frame.fields.content; break;	// read-only
//	case CUST_R29: regData = (pReg.Diag1		= &custMap.Diag1)->			frame.fields.content; break;	// read-only
//	case CUST_R30: regData = (pReg.Diag2		= &custMap.Diag2)->			frame.fields.content; break;	// read-only
	case CUST_R31: regData = (pReg.Cntrl		= &custMap.Cntrl)->			frame.fields.content; break;
	}
	etsprintf( "Reg: %2u: %-*.*s   Value: 0x%03X (%dd) ... %s\n", 
		regNo, longestRegName, longestRegName, regName[regNo], 
		regData, regData,
		decodeCustReg( pReg, regNo, buf, sizeof(buf) ) );
	etsSetTextColor( NORMAL_COLOR );
	return SUCCESS;
}

// Read and report the content of the TEST-MODE register(s)
int r_tm( int regNo )
{
	int				site;
	serialFrame		regInfo;
	pTestmodeRegs	pReg;
	UWORD			regData[NUM_SITES];
	char			buf[BUFSIZ];

	// For nicer formatting, find out what the longest name of a register is (just once)
	if( longestTmodeName == 0 )
		for( int i = 0; i < _countof( tmodeName ); ++i )
			if( strlen( tmodeName[i] ) > longestTmodeName )
				longestTmodeName = strlen( tmodeName[i] );

	// Change the output-pane text color...
	etsSetTextColor( DBG_PRINT_COLOR );

	// If we've been asked to dump all register values...
	if( regNo == -1 )
	{
		etsprintf( "\n --=[ TEST MODE ]=--\n" );
		for( int i = 0; i < 32; ++i )	// ...recurse on calls back to this function for each possible register-number
			if( (inrange( TM_R0, i, TM_R12 ) || inrange( TM_R22, i, TM_R31 )) && (i != TM_R4) )
				r_tm( i );
		etsprintf( "\n" );
		return SUCCESS;
	}

	// validate the register-number...
	if( !(inrange(TM_R0, regNo, TM_R12) || inrange(TM_R22, regNo, TM_R31)) || regNo == TM_R4 )
		etsprintf( ">> Illegal register number %d (%s::serial.read) <<\n", regNo, __FUNCTION__ );

	else
	{
		// read the DUT(s)...
		regInfo.fields._address = regNo;		// NEEDS WORK!!!
		serial.read( regInfo );
		serial.run();
		serial.dequeue( regData );

		// for each site...
		FOR_EACH_SITE( site )
		{
			regInfo.w = regData[site];

			// read the "generic" word and cast it to the register-type (based upon the register-number)...
			switch( regNo )
			{
			case TM_R0:		pReg.dtmux =		(dtmux *)		&regInfo; break;
			case TM_R1:		pReg.int_test0 =	(int_test0 *)	&regInfo; break;
			case TM_R2: 	pReg.force =		(force *)		&regInfo; break;
			case TM_R3: 	pReg.mask =			(mask *)		&regInfo; break;
//			case TM_R4: 	pReg.undef4 =		(undef4 *)		&regInfo; break;	// undefined
			case TM_R5: 	pReg.eeconf0 =		(eeconf0 *)		&regInfo; break;
			case TM_R6: 	pReg.eedata0 =		(eedata0 *)		&regInfo; break;
			case TM_R7: 	pReg.eedata1 =		(eedata1 *)		&regInfo; break;
			case TM_R8: 	pReg.eedata2 =		(eedata2 *)		&regInfo; break;
			case TM_R9: 	pReg.eedata3 =		(eedata3 *)		&regInfo; break;
			case TM_R10:	pReg.eectrl0 =		(eectrl0 *)		&regInfo; break;
			case TM_R11:	pReg.eectrl1 =		(eectrl1 *)		&regInfo; break;
			case TM_R12:	pReg.eestat =		(eestat *)		&regInfo; break;
//			case TM_R13:	pReg.undef13 =		(undef13 *)		&regInfo; break;	// undefined
//			case TM_R14:	pReg.undef14 =		(undef14 *)		&regInfo; break;	// undefined
//			case TM_R15:	pReg.undef15 =		(undef15 *)		&regInfo; break;	// undefined
//			case TM_R16:	pReg.undef16 =		(undef16 *)		&regInfo; break;	// undefined
//			case TM_R17:	pReg.undef17 =		(undef17 *)		&regInfo; break;	// undefined
//			case TM_R18:	pReg.undef18 =		(undef18 *)		&regInfo; break;	// undefined
//			case TM_R19:	pReg.undef19 =		(undef19 *)		&regInfo; break;	// undefined
//			case TM_R20:	pReg.undef20 =		(undef20 *)		&regInfo; break;	// undefined
//			case TM_R21:	pReg.undef21 =		(undef21 *)		&regInfo; break;	// undefined
			case TM_R22:	pReg.fscal =		(fscal *)		&regInfo; break;	
			case TM_R23:	pReg.b_chp =		(b_chp *)		&regInfo; break;	
			case TM_R24:	pReg.t3_chp0 =		(t3_chp0 *)		&regInfo; break;
			case TM_R25:	pReg.t3_chp1 =		(t3_chp1 *)		&regInfo; break;		
			case TM_R26:	pReg.spare0 =		(spare0 *)		&regInfo; break;		
			case TM_R27:	pReg.ext_test0 =	(ext_test0 *)	&regInfo; break;		
			case TM_R28:	pReg.ext_test1 =	(ext_test1 *)	&regInfo; break;		
			case TM_R29:	pReg.ext_test2 =	(ext_test2 *)	&regInfo; break;		
			case TM_R30:	pReg.dft_test0 =	(dft_test0 *)	&regInfo; break;		
			case TM_R31:	pReg.dft_test1 =	(dft_test1 *)	&regInfo; break;		
			}

			etsprintf( "Site %u: Reg: %2u: %-*.*s  Value: 0x%03X (%dd) ... %s\n", 
				site+1, regNo, 
				longestRegName, longestRegName, regName[regNo], 
				regInfo.fields.content, regInfo.fields.content, 
				decodeTmodeReg( pReg, regNo, buf, sizeof(buf)) );		// ... so that the details of which register-specific bits & fields can be printed
		}
	}

	etsSetTextColor( NORMAL_COLOR );
	return SUCCESS;
}

// Read and report the content of the CUSTOMER register(s)
int r_cust( int regNo )
{
	int			site;
	serialFrame regInfo;
	pCustRegs	pReg;
	UWORD		regData[NUM_SITES];
	char		buf[BUFSIZ];

	// For nicer formatting, find out what the longest name of a register is (just once)
	if( longestRegName == 0 )
		for( int i = 0; i < _countof( regName ); ++i )
			if( strlen( regName[i] ) > longestRegName )
				longestRegName = strlen( regName[i] );

	// Change the output-pane text color...
	etsSetTextColor( DBG_PRINT_COLOR );

	// If we've been asked to dump all register values...
	if( regNo == -1 )
	{
		etsprintf( "\n --=[ CUSTOMER MODE ]=--\n" );
		for( int i = 0; i < 32; ++i )	// ...recurse on calls back to this function for each possible register-number
			if( (product == A491061 || (i != CUST_R1 && i != CUST_R14)) )
				r_cust( i );
		etsprintf( "\n" );
		return SUCCESS;
	}

	// validate the register-number...
	if( !(inrange(CUST_R0, regNo, CUST_R31) || regNo == CUST_R255) || (product != A491061 && (regNo == CUST_R1 || regNo == CUST_R14)) )
		etsprintf( ">> Illegal register number %d (%s::serial.read) <<\n", regNo, __FUNCTION__ );

	else
	{
		// read the DUT(s)...
		regInfo.fields._address = regNo;
		serial.read( regInfo );
		serial.run();
		serial.dequeue( regData );

		// for each site...
		FOR_EACH_SITE( site )
		{
			regInfo.w = regData[site];

			// read the "generic" word and cast it to the register-type (based upon the register-number)...
			switch( regNo )
			{
			case CUST_R0:	pReg.config0 =		(config0 *)		&regInfo; break;
			case CUST_R1:	pReg.config1 =		(config1 *)		&regInfo; break;
			case CUST_R2: 	pReg.config2 =		(config2 *)		&regInfo; break;
			case CUST_R3: 	pReg.config3 =		(config3 *)		&regInfo; break;
			case CUST_R4: 	pReg.config4 =		(config4 *)		&regInfo; break;
			case CUST_R5: 	pReg.config5 =		(config5 *)		&regInfo; break;
			case CUST_R6: 	pReg.config6 =		(config6 *)		&regInfo; break;
			case CUST_R7: 	pReg.config7 =		(config7 *)		&regInfo; break;
			case CUST_R8: 	pReg.config8 =		(config8 *)		&regInfo; break;
			case CUST_R9: 	pReg.config9 =		(config9 *)		&regInfo; break;
			case CUST_R10:	pReg.config10 =		(config10 *)	&regInfo; break;
			case CUST_R11:	pReg.config11 =		(config11 *)	&regInfo; break;
			case CUST_R12:	pReg.config12 =		(config12 *)	&regInfo; break;
			case CUST_R13:	pReg.config13 =		(config13 *)	&regInfo; break;
			case CUST_R14:	pReg.config14 =		(config14 *)	&regInfo; break;
			case CUST_R15:	pReg.NVMwrite =		(NVMwrite *)	&regInfo; break;	
			case CUST_R16:	pReg.QnA_WatchDog =	(QnA_WatchDog *)&regInfo; break;
			case CUST_R17:	pReg.WDmode =		(WDmode *)		&regInfo; break;		
			case CUST_R18:	pReg.SOFault0 =		(SOFault0 *)	&regInfo; break;	
			case CUST_R19:	pReg.SOFault1 =		(SOFault1 *)	&regInfo; break;	
			case CUST_R20:	pReg.verifyCmd0 =	(verifyCmd0 *)	&regInfo; break;	
			case CUST_R21:	pReg.verifyCmd1 =	(verifyCmd1 *)	&regInfo; break;	
			case CUST_R22:	pReg.verifyCmd2 =	(verifyCmd2 *)	&regInfo; break;	
			case CUST_R23:	pReg.verifyRslt0 =	(verifyRslt0 *)	&regInfo; break;	
			case CUST_R24:	pReg.verifyRslt1 =	(verifyRslt1 *)	&regInfo; break;
			case CUST_R25:	pReg.Mask0 =		(Mask0 *)		&regInfo; break;		
			case CUST_R26:	pReg.Mask1 =		(Mask1 *)		&regInfo; break;		
			case CUST_R27:	pReg.Mask2 =		(Mask2 *)		&regInfo; break;		
			case CUST_R28:	pReg.Diag0 =		(Diag0 *)		&regInfo; break;		
			case CUST_R29:	pReg.Diag1 =		(Diag1 *)		&regInfo; break;		
			case CUST_R30:	pReg.Diag2 =		(Diag2 *)		&regInfo; break;		
			case CUST_R31:	pReg.Cntrl =		(Cntrl *)		&regInfo; break;		
			case CUST_R255:	pReg.Status =		(Status *)		&regInfo; break;	
			}

			etsprintf( "Site %u: Reg: %2u: %-*.*s  Value: 0x%03X (%dd) ... %s\n", 
				site+1, regNo, 
				longestRegName, longestRegName, regName[regNo], 
				regInfo.fields.content, regInfo.fields.content, 
				decodeCustReg( pReg, regNo, buf, sizeof(buf)) );		// ... so that the details of which register-specific bits & fields can be printed
		}
	}

	etsSetTextColor( NORMAL_COLOR );
	return SUCCESS;
}

int r_eeprom( int regNo )
{
	//int site, i;

	etsSetTextColor( DBG_PRINT_COLOR );
	//if( regNo == -1 )
	//{
	//	for( int i = 0; i < 16; ++i )
	//		r_eeprom( i );
	//	return SUCCESS;
	//}

	//if( regNo < 0 || regNo > 15 )
	//{
	//	etsprintf( ">> Illegal register number %d (%s::serial.read) <<\n", regNo, __FUNCTION__ );
	//	return FAILURE;
	//}

	//serial_write( TRIM_PROD, TRIM_UNLOCK );				//	i2c write: addr= 253,data=0x4031		TRIM_PROD, TRIM_UNLOCK
	//serial_write( TEST_1, ECC_CNTRL_CLR_n );			//	i2c write: addr= 166,data=0x0004		TEST_1, ECC_CNTRL_CLR_n
	//serial_write( EE_ADD_MODE, (ULONG)regNo );			//	i2c write: addr= 162,data=0x0000		EE_ADD_MODE, 0
	//serial_write( EE_CNTRL, EE_ENABLE + EE_READ );		//	i2c write: addr= 161,data=0x0009		EE_CNTRL: EE_ENABLE + EE_READ
	//Read_Serial( EE_DATA_OUT);
	//serial_write( EE_CNTRL, (ULONG)0 );					//	i2c write: addr= 161,data=0x0000		EE_CNTRL, not EE_ENABLE
	//serial_write( TRIM_PROD, TRIM_LOCK );				//	i2c write: addr= 253,data=0x4032		TRIM_PROD, TRIM_LOCK
	//serial_write( TEST_1, ECC_ENABLE );					//	i2c write: addr= 166,data=0x0000		TEST_1, ECC_ENABLE

	//etsprintf( "EEPROM %2d    ", regNo );
	//FOR_EACH_SITE(site)									//	i2c read {Adrs}: addr= 164,data={Data}	EE_DATA_OUT (see table)
	//	etsprintf( "Site %d: 0x%04X (%dd)   ", site+1, EE_return_data[site], EE_return_data[site] );
	//etsprintf( "\n" );

	etsprintf( "EEPROM-write not implemented yet\n" );
	etsSetTextColor( NORMAL_COLOR );
	return SUCCESS;
}

// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//		__        __    _ _                
//		\ \      / / __(_) |_ ___ _ __ ___ 
//		 \ \ /\ / / '__| | __/ _ \ '__/ __|
//		  \ V  V /| |  | | ||  __/ |  \__ \
//		   \_/\_/ |_|  |_|\__\___|_|  |___/
//		                                   
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 int w_tm( int regNo, int value )
{
	serialFrame		data;

	// Present popups for fields if value == -99...
	if( value == -99 )
	{
		int			valSelects[16], fieldCnt;
		char		*fieldNames[16];

		switch( regNo )
		{
		case TM_R0: 
		{
			testmode0	data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "tmux_sel [0::127]", valSelects[fieldCnt++] = tmMap.dtmux.b.tmux_sel;
			fieldNames[fieldCnt] = "tmux_on_sdi [0::1]", valSelects[fieldCnt++] = tmMap.dtmux.b.tmux_on_sdi;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.b.tmux_sel = valSelects[fieldCnt++];
			data.b.tmux_on_sdi = valSelects[fieldCnt++];
			value = data.frame.fields.content;
			break;
		}

		case TM_R1:	
		{
			testmode1	data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "tmux_mode [0::3]", valSelects[fieldCnt++] = tmMap.int_test0.b.tmux_mode;
			fieldNames[fieldCnt] = "tm_dis_wdclk [0::1]", valSelects[fieldCnt++] = tmMap.int_test0.b.tm_dis_wdclk;
			fieldNames[fieldCnt] = "tm_dis_sleep [0::1]", valSelects[fieldCnt++] = tmMap.int_test0.b.tm_dis_sleep;
			fieldNames[fieldCnt] = "tm_treg_rd_sel [0::1]", valSelects[fieldCnt++] = tmMap.int_test0.b.tm_treg_rd_sel;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.b.tmux_mode = valSelects[fieldCnt++];
			data.b.tm_dis_wdclk = valSelects[fieldCnt++];
			data.b.tm_dis_sleep = valSelects[fieldCnt++];
			data.b.tm_treg_rd_sel = valSelects[fieldCnt++];
			value = data.frame.fields.content;
		}

		case TM_R2:	
		{
			testmode2	data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "force_fault_id [0::63]", valSelects[fieldCnt++] = tmMap.force.b.force_fault_id;
			fieldNames[fieldCnt] = "force_data [0::7]", valSelects[fieldCnt++] = tmMap.force.b.force_data;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.b.force_fault_id = valSelects[fieldCnt++];
			data.b.force_data = valSelects[fieldCnt++];
			value = data.frame.fields.content;
		}

//		case TM_R4:		// unused

		case TM_R3:	
		{
			testmode3	data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "tm_oc_fault_msk	[0::1]", valSelects[fieldCnt++] = tmMap.mask.b.tm_oc_fault_msk;
			fieldNames[fieldCnt] = "tm_ot_fault_msk	[0::1]", valSelects[fieldCnt++] = tmMap.mask.b.tm_ot_fault_msk;
			fieldNames[fieldCnt] = "tm_ee_fault_msk	[0::1]", valSelects[fieldCnt++] = tmMap.mask.b.tm_ee_fault_msk;
			fieldNames[fieldCnt] = "tm_se_fault_msk	[0::1]", valSelects[fieldCnt++] = tmMap.mask.b.tm_se_fault_msk;
			fieldNames[fieldCnt] = "tm_por_dis_msk [0::1]", valSelects[fieldCnt++] = tmMap.mask.b.tm_por_dis_msk;
			fieldNames[fieldCnt] = "tm_vpos_ov_msk [0::1]", valSelects[fieldCnt++] = tmMap.mask.b.tm_vpos_ov_msk;
			fieldNames[fieldCnt] = "tm_slow_wdclk_dis_msk [0::1]", valSelects[fieldCnt++] = tmMap.mask.b.tm_slow_wdclk_dis_msk;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.b.tm_oc_fault_msk = valSelects[fieldCnt++];
			data.b.tm_ot_fault_msk = valSelects[fieldCnt++];
			data.b.tm_ee_fault_msk = valSelects[fieldCnt++];
			data.b.tm_se_fault_msk = valSelects[fieldCnt++];
			data.b.tm_por_dis_msk = valSelects[fieldCnt++];
			data.b.tm_vpos_ov_msk = valSelects[fieldCnt++];
			data.b.tm_slow_wdclk_dis_msk = valSelects[fieldCnt++];
			value = data.frame.fields.content;
		}

		case TM_R5:	
		{
			testmode5	data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "dis_inv	[0::127]", valSelects[fieldCnt++] = tmMap.eeconf0.b.dis_inv;	
			fieldNames[fieldCnt] = "dis_ecc	[0::1]", valSelects[fieldCnt++] = tmMap.eeconf0.b.dis_ecc;
			fieldNames[fieldCnt] = "ee_speed [0::3]", valSelects[fieldCnt++] = tmMap.eeconf0.b.ee_speed;
			fieldNames[fieldCnt] = "tm_vread [0::7]", valSelects[fieldCnt++] = tmMap.eeconf0.b.tm_vread;
			fieldNames[fieldCnt] = "ee_hvp_en [0::1]", valSelects[fieldCnt++] = tmMap.eeconf0.b.ee_hvp_en;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.b.dis_inv = valSelects[fieldCnt++];
			data.b.dis_ecc = valSelects[fieldCnt++];
			data.b.ee_speed = valSelects[fieldCnt++];
			data.b.tm_vread = valSelects[fieldCnt++];
			data.b.ee_hvp_en = valSelects[fieldCnt++];
			value = data.frame.fields.content;
		}

		case TM_R6:	
		{
			testmode6	data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "ee_data_trim_data7_0 [0::255]", valSelects[fieldCnt++] = tmMap.eedata0.b.ee_data_trim_data7_0;
			fieldNames[fieldCnt] = "trim_sel [0::1]", valSelects[fieldCnt++] = tmMap.eedata0.b.trim_sel;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.b.ee_data_trim_data7_0 = valSelects[fieldCnt++];
			data.b.trim_sel = valSelects[fieldCnt++];
			value = data.frame.fields.content;
		}

		case TM_R7:	
		{
			testmode7	data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "ee_data_trim_data15_8 [0::127]", valSelects[fieldCnt++] = tmMap.eedata1.b.ee_data_trim_data15_8;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.b.ee_data_trim_data15_8 = valSelects[fieldCnt++];
			value = data.frame.fields.content;
		}

		case TM_R8:	
		{
			testmode8	data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "ee_data_trim_data23_16 [0::255]", valSelects[fieldCnt++] = tmMap.eedata2.b.ee_data_trim_data23_16;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.b.ee_data_trim_data23_16 = valSelects[fieldCnt++];
			value = data.frame.fields.content;
		}

		case TM_R9:	
		{
			testmode9	data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "ee_data_trim_data31_24 [0::255]", valSelects[fieldCnt++] = tmMap.eedata3.b.ee_data_trim_data31_24;
			fieldNames[fieldCnt] = "trim_wr [0::1]", valSelects[fieldCnt++] = tmMap.eedata3.b.trim_wr;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.b.ee_data_trim_data31_24 = valSelects[fieldCnt++];
			data.b.trim_wr = valSelects[fieldCnt++];
			value = data.frame.fields.content;
		}

		case TM_R10:
		{
			testmode10	data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "ee_addr_trim_addr [0::15]", valSelects[fieldCnt++] = tmMap.eectrl0.b.ee_addr_trim_addr;
			fieldNames[fieldCnt] = "auto_save [0::7]", valSelects[fieldCnt++] = tmMap.eectrl0.b.auto_save;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.b.ee_addr_trim_addr = valSelects[fieldCnt++];
			data.b.auto_save = valSelects[fieldCnt++];
			value = data.frame.fields.content;
		}

		case TM_R11:
		{
			testmode11	data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "ee_hvp_code [0::31]", valSelects[fieldCnt++] = tmMap.eectrl1.b.ee_hvp_code;
			fieldNames[fieldCnt] = "ee_en [0::1]", valSelects[fieldCnt++] = tmMap.eectrl1.b.ee_en;
			fieldNames[fieldCnt] = "ee_er [0::1]", valSelects[fieldCnt++] = tmMap.eectrl1.b.ee_er;
			fieldNames[fieldCnt] = "ee_pr [0::1]", valSelects[fieldCnt++] = tmMap.eectrl1.b.ee_pr;
			fieldNames[fieldCnt] = "ee_rd [0::1]", valSelects[fieldCnt++] = tmMap.eectrl1.b.ee_rd;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.b.ee_hvp_code = valSelects[fieldCnt++];
			data.b.ee_en = valSelects[fieldCnt++];
			data.b.ee_er = valSelects[fieldCnt++];
			data.b.ee_pr = valSelects[fieldCnt++];
			data.b.ee_rd = valSelects[fieldCnt++];
			value = data.frame.fields.content;
		}

//		case TM_R12:	// read-only
//		case TM_R13:	// unused
//		case TM_R14:	// unused
//		case TM_R15:	// unused
//		case TM_R16:	// unused
//		case TM_R17:	// unused
//		case TM_R18:	// unused
//		case TM_R19:	// unused
//		case TM_R20:	// unused
//		case TM_R21:	// unused

		case TM_R22:
		{
			testmode22	data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "tm_cst_force_val [0::63]", valSelects[fieldCnt++] = tmMap.fscal.b.tm_cst_force_val;
			fieldNames[fieldCnt] = "tm_cst_force [0::7]", valSelects[fieldCnt++] = tmMap.fscal.b.tm_cst_force;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.b.tm_cst_force_val = valSelects[fieldCnt++];
			data.b.tm_cst_force = valSelects[fieldCnt++];
			value = data.frame.fields.content;
		}

		case TM_R23:
		{
			testmode23	data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "tm_chp_ps [0::7]", valSelects[fieldCnt++] = tmMap.b_chp.b.tm_chp_ps;	
			fieldNames[fieldCnt] = "tm_chp_cs [0::7]", valSelects[fieldCnt++] = tmMap.b_chp.b.tm_chp_cs;	
			fieldNames[fieldCnt] = "tm_chp_shove [0::1]", valSelects[fieldCnt++] = tmMap.b_chp.b.tm_chp_shove;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.b.tm_chp_ps = valSelects[fieldCnt++];
			data.b.tm_chp_cs = valSelects[fieldCnt++];
			data.b.tm_chp_shove = valSelects[fieldCnt++];
			value = data.frame.fields.content;
		}

		case TM_R24:
		{
			testmode24	data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "tm_t3_com [0::15]", valSelects[fieldCnt++] = tmMap.t3_chp0.b.tm_t3_com;				
			fieldNames[fieldCnt] = "tm_t3_ov_filt [0::7]", valSelects[fieldCnt++] = tmMap.t3_chp0.b.tm_t3_ov_filt;			
			fieldNames[fieldCnt] = "tm_t3_noc_dt [0::1]", valSelects[fieldCnt++] = tmMap.t3_chp0.b.tm_t3_noc_dt;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.b.tm_t3_com = valSelects[fieldCnt++];
			data.b.tm_t3_ov_filt = valSelects[fieldCnt++];
			data.b.tm_t3_noc_dt = valSelects[fieldCnt++];
			value = data.frame.fields.content;
		}

		case TM_R25:
		{
			testmode25	data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "tm_t3_fsm [0::3]", valSelects[fieldCnt++] = tmMap.t3_chp1.b.tm_t3_fsm;
			fieldNames[fieldCnt] = "tm_t3_shove [0::7]", valSelects[fieldCnt++] = tmMap.t3_chp1.b.tm_t3_shove;
			fieldNames[fieldCnt] = "tm_t3_mir [0::7]", valSelects[fieldCnt++] = tmMap.t3_chp1.b.tm_t3_mir;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.b.tm_t3_fsm = valSelects[fieldCnt++];
			data.b.tm_t3_shove = valSelects[fieldCnt++];
			data.b.tm_t3_mir = valSelects[fieldCnt++];
			value = data.frame.fields.content;
		}

		case TM_R26:
		{
			testmode26	data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "tm_spare [0::511]", valSelects[fieldCnt++] = tmMap.spare0.b.tm_spare;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.b.tm_spare = valSelects[fieldCnt++];
			value = data.frame.fields.content;
		}

		case TM_R27:
		{
			testmode27	data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "tm_frctsd [0::1]", valSelects[fieldCnt++] = tmMap.ext_test0.b.tm_frctsd;
			fieldNames[fieldCnt] = "tm_tsd [0::1]", valSelects[fieldCnt++] = tmMap.ext_test0.b.tm_tsd;
			fieldNames[fieldCnt] = "tm_testslewen [0::1]", valSelects[fieldCnt++] = tmMap.ext_test0.b.tm_testslewen;
			fieldNames[fieldCnt] = "tm_bg [0::1]", valSelects[fieldCnt++] = tmMap.ext_test0.b.tm_bg;
			fieldNames[fieldCnt] = "tm_vposd_atb [0::1]", valSelects[fieldCnt++] = tmMap.ext_test0.b.tm_vposd_atb;
			fieldNames[fieldCnt] = "tm_vposa_atb [0::1]", valSelects[fieldCnt++] = tmMap.ext_test0.b.tm_vposa_atb;
			fieldNames[fieldCnt] = "tm_refok [0::1]", valSelects[fieldCnt++] = tmMap.ext_test0.b.tm_refok;
			fieldNames[fieldCnt] = "tm_vpump [0::1]", valSelects[fieldCnt++] = tmMap.ext_test0.b.tm_vpump;
			fieldNames[fieldCnt] = "tm_gdstress [0::1]", valSelects[fieldCnt++] = tmMap.ext_test0.b.tm_gdstress;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.b.tm_frctsd = valSelects[fieldCnt++];
			data.b.tm_tsd = valSelects[fieldCnt++];
			data.b.tm_testslewen = valSelects[fieldCnt++];
			data.b.tm_bg = valSelects[fieldCnt++];
			data.b.tm_vposd_atb = valSelects[fieldCnt++];
			data.b.tm_vposa_atb = valSelects[fieldCnt++];
			data.b.tm_refok = valSelects[fieldCnt++];
			data.b.tm_vpump = valSelects[fieldCnt++];
			data.b.tm_gdstress = valSelects[fieldCnt++];
			value = data.frame.fields.content;
		}

		case TM_R28:
		{
			testmode28	data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "tm_cs_atb [0::1]", valSelects[fieldCnt++] = tmMap.ext_test1.b.tm_cs_atb;
			fieldNames[fieldCnt] = "tm_viouv [0::1]", valSelects[fieldCnt++] = tmMap.ext_test1.b.tm_viouv;
			fieldNames[fieldCnt] = "tm_phs [0::3]", valSelects[fieldCnt++] = tmMap.ext_test1.b.tm_phs;
			fieldNames[fieldCnt] = "tm_dis_bc [0::1]", valSelects[fieldCnt++] = tmMap.ext_test1.b.tm_dis_bc;
			fieldNames[fieldCnt] = "tm_vppfb [0::1]", valSelects[fieldCnt++] = tmMap.ext_test1.b.tm_vppfb;
			fieldNames[fieldCnt] = "tm_en_atb [0::1]", valSelects[fieldCnt++] = tmMap.ext_test1.b.tm_en_atb;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.b.tm_cs_atb = valSelects[fieldCnt++];
			data.b.tm_viouv = valSelects[fieldCnt++];
			data.b.tm_phs = valSelects[fieldCnt++];
			data.b.tm_dis_bc = valSelects[fieldCnt++];
			data.b.tm_vppfb = valSelects[fieldCnt++];
			data.b.tm_en_atb = valSelects[fieldCnt++];
			value = data.frame.fields.content;
		}

		case TM_R29:
		{
			testmode29	data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "tm_phasem [0::1]", valSelects[fieldCnt++] = tmMap.ext_test2.b.tm_phasem;
			fieldNames[fieldCnt] = "tm_pll_vctrl [0::1]", valSelects[fieldCnt++] = tmMap.ext_test2.b.tm_pll_vctrl;
			fieldNames[fieldCnt] = "tm_pll_strobe [0::1]", valSelects[fieldCnt++] = tmMap.ext_test2.b.tm_pll_strobe;
			fieldNames[fieldCnt] = "tm_pll_mult [0::15]", valSelects[fieldCnt++] = tmMap.ext_test2.b.tm_pll_mult;
			fieldNames[fieldCnt] = "tm_en_vread [0::1]", valSelects[fieldCnt++] = tmMap.ext_test2.b.tm_en_vread;
			fieldNames[fieldCnt] = "tm_eeamp_en [0::1]", valSelects[fieldCnt++] = tmMap.ext_test2.b.tm_eeamp_en;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.b.tm_phasem = valSelects[fieldCnt++];
			data.b.tm_pll_vctrl = valSelects[fieldCnt++];
			data.b.tm_pll_strobe = valSelects[fieldCnt++];
			data.b.tm_pll_mult = valSelects[fieldCnt++];
			data.b.tm_en_vread = valSelects[fieldCnt++];
			data.b.tm_eeamp_en = valSelects[fieldCnt++];
			value = data.frame.fields.content;
		}

		case TM_R30:
		{
			testmode30	data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "scan_mode [0::1]", valSelects[fieldCnt++] = tmMap.dft_test0.b.scan_mode;			
			fieldNames[fieldCnt] = "scan_dly_mode [0::1]", valSelects[fieldCnt++] = tmMap.dft_test0.b.scan_dly_mode;
			fieldNames[fieldCnt] = "scan_iddq_mode [0::1]", valSelects[fieldCnt++] = tmMap.dft_test0.b.scan_iddq_mode;
			fieldNames[fieldCnt] = "tm_iddq_sense [0::7]", valSelects[fieldCnt++] = tmMap.dft_test0.b.tm_iddq_sense;
			fieldNames[fieldCnt] = "tm_osc_disable [0::1]", valSelects[fieldCnt++] = tmMap.dft_test0.b.tm_osc_disable;
			fieldNames[fieldCnt] = "tm_pll_disable [0::1]", valSelects[fieldCnt++] = tmMap.dft_test0.b.tm_pll_disable;
			fieldNames[fieldCnt] = "scan_stop_clk_slow [0::1]", valSelects[fieldCnt++] = tmMap.dft_test0.b.scan_stop_clk_slow;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.b.scan_mode = valSelects[fieldCnt++];
			data.b.scan_dly_mode = valSelects[fieldCnt++];
			data.b.scan_iddq_mode = valSelects[fieldCnt++];
			data.b.tm_iddq_sense = valSelects[fieldCnt++];
			data.b.tm_osc_disable = valSelects[fieldCnt++];
			data.b.tm_pll_disable = valSelects[fieldCnt++];
			data.b.scan_stop_clk_slow = valSelects[fieldCnt++];
			value = data.frame.fields.content;
		}

		case TM_R31:
		{
			testmode31	data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "tm_vpos [0::15]", valSelects[fieldCnt++] = tmMap.dft_test1.b.tm_vpos;
			fieldNames[fieldCnt] = "tm_uvlo [0::1]", valSelects[fieldCnt++] = tmMap.dft_test1.b.tm_uvlo;
			fieldNames[fieldCnt] = "tm_pll_shove [0::1]", valSelects[fieldCnt++] = tmMap.dft_test1.b.tm_pll_shove;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.b.tm_vpos = valSelects[fieldCnt++];
			data.b.tm_uvlo = valSelects[fieldCnt++];
			data.b.tm_pll_shove = valSelects[fieldCnt++];
			value = data.frame.fields.content;
		}
		} // end of switch( regNo )
	} // end of regNo == -99

	etsSetTextColor( DBG_PRINT_COLOR );

	switch( regNo )
	{
	case TM_R0:	 tmMap.dtmux.frame.fields.content = value;		serial.write( tmMap.dtmux );		break;
	case TM_R1:	 tmMap.int_test0.frame.fields.content = value;	serial.write( tmMap.int_test0 );	break;
	case TM_R2:	 tmMap.force.frame.fields.content = value;		serial.write( tmMap.force );		break;
	case TM_R3:	 tmMap.mask.frame.fields.content = value;		serial.write( tmMap.mask );			break;
//	case TM_R4:	 tmMap.undef4.frame.fields.content = value;		serial.write( tmMap.undef4 );		break;	// undefined
	case TM_R5:	 tmMap.eeconf0.frame.fields.content = value;	serial.write( tmMap.eeconf0 );		break;
	case TM_R6:	 tmMap.eedata0.frame.fields.content = value;	serial.write( tmMap.eedata0 );		break;
	case TM_R7:	 tmMap.eedata1.frame.fields.content = value;	serial.write( tmMap.eedata1 );		break;
	case TM_R8:	 tmMap.eedata2.frame.fields.content = value;	serial.write( tmMap.eedata2 );		break;
	case TM_R9:	 tmMap.eedata3.frame.fields.content = value;	serial.write( tmMap.eedata3 );		break;
	case TM_R10: tmMap.eectrl0.frame.fields.content = value;	serial.write( tmMap.eectrl0 );		break;
	case TM_R11: tmMap.eectrl1.frame.fields.content = value;	serial.write( tmMap.eectrl1 );		break;
//	case TM_R12: tmMap.eestat.frame.fields.content = value;		serial.write( tmMap.eestat );		break;	// read-only
//	case TM_R13: tmMap.undef13.frame.fields.content = value;	serial.write( tmMap.undef13 );		break;	// undefined
//	case TM_R14: tmMap.undef14.frame.fields.content = value;	serial.write( tmMap.undef14 );		break;	// undefined
//	case TM_R15: tmMap.undef15.frame.fields.content = value;	serial.write( tmMap.undef15 );		break;	// undefined
//	case TM_R16: tmMap.undef16.frame.fields.content = value;	serial.write( tmMap.undef16 );		break;	// undefined
//	case TM_R17: tmMap.undef17.frame.fields.content = value;	serial.write( tmMap.undef17 );		break;	// undefined
//	case TM_R18: tmMap.undef18.frame.fields.content = value;	serial.write( tmMap.undef18 );		break;	// undefined
//	case TM_R19: tmMap.undef19.frame.fields.content = value;	serial.write( tmMap.undef19 );		break;	// undefined
//	case TM_R20: tmMap.undef20.frame.fields.content = value;	serial.write( tmMap.undef20 );		break;	// undefined
//	case TM_R21: tmMap.undef21.frame.fields.content = value;	serial.write( tmMap.undef21 );		break;	// undefined
	case TM_R22: tmMap.fscal.frame.fields.content = value;		serial.write( tmMap.fscal );		break;
	case TM_R23: tmMap.b_chp.frame.fields.content = value;		serial.write( tmMap.b_chp );		break;
	case TM_R24: tmMap.t3_chp0.frame.fields.content = value;	serial.write( tmMap.t3_chp0 );		break;
	case TM_R25: tmMap.t3_chp1.frame.fields.content = value;	serial.write( tmMap.t3_chp1 );		break;
	case TM_R26: tmMap.spare0.frame.fields.content = value;		serial.write( tmMap.spare0 );		break;
	case TM_R27: tmMap.ext_test0.frame.fields.content = value;	serial.write( tmMap.ext_test0 );	break;
	case TM_R28: tmMap.ext_test1.frame.fields.content = value;	serial.write( tmMap.ext_test1 );	break;
	case TM_R29: tmMap.ext_test2.frame.fields.content = value;	serial.write( tmMap.ext_test2 );	break;
	case TM_R30: tmMap.dft_test0.frame.fields.content = value;	serial.write( tmMap.dft_test0 );	break;
	case TM_R31: tmMap.dft_test1.frame.fields.content = value;	serial.write( tmMap.dft_test1 );	break;
	default:
		etsprintf( ">> Illegal register number %d (%s::serial.write) <<\n", regNo, __FUNCTION__ );
		etsSetTextColor( NORMAL_COLOR );
		return FAILURE;
	}
	serial.run();

	etsSetTextColor( NORMAL_COLOR );
	return SUCCESS;
}

int w_cust( int regNo, int value )
{
	// Present popups for fields if value == -99...
	if( value == -99 )
	{
		int			valSelects[16], fieldCnt;
		char		*fieldNames[16];

		switch( regNo )
		{
		case CUST_R0: 
		{
			customer0 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "DT [0::63]", valSelects[fieldCnt++] = custMap.config0.bcom.DT;
			if( product == A491061 )
			{
				fieldNames[fieldCnt] = "OCQ [0::1]", valSelects[fieldCnt++] = custMap.config0.b6.OCQ;
				fieldNames[fieldCnt] = "GTS [0::1]", valSelects[fieldCnt++] = custMap.config0.b6.GTS;
			}
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.DT = valSelects[fieldCnt++];
			if( product == A491061 )
			{
				data.b6.OCQ = valSelects[fieldCnt++];
				data.b6.GTS = valSelects[fieldCnt++];
			}
			value = data.frame.fields.content;
			break;
		}
		
		case CUST_R1:	// no Config1 register for the '107
		{
			customer1 data;
			if( product == A491061 )
			{			
				fieldCnt = 0;
				fieldNames[fieldCnt] = "TOC [0::31]", valSelects[fieldCnt++] = custMap.config1.b6.TOC;
				fieldNames[fieldCnt] = "OCT [0::15]", valSelects[fieldCnt++] = custMap.config1.b6.OCT;
				PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

				fieldCnt = 0;
				data.b6.TOC = valSelects[fieldCnt++];
				data.b6.OCT = valSelects[fieldCnt++];
				value = data.frame.fields.content;
			}
			break;
		}

		case CUST_R2:	
		{
			customer2 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "TVD [0::63]", valSelects[fieldCnt++] = custMap.config2.bcom.TVD;
			fieldNames[fieldCnt] = "VDQ [0::1]", valSelects[fieldCnt++] = custMap.config2.bcom.VDQ;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.TVD = valSelects[fieldCnt++];
			data.bcom.VDQ = valSelects[fieldCnt++];
			value = data.frame.fields.content;
			break;
		}

		case CUST_R3:	
		{
			customer3 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "VTL [0::63]", valSelects[fieldCnt++] = custMap.config3.bcom.VTL;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.VTL = valSelects[fieldCnt++];
			value = data.frame.fields.content;
			break;
		}

		case CUST_R4: 
		{
			customer4 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "VTH [0::63]", valSelects[fieldCnt++] = custMap.config4.bcom.VTH;
			if( product != A491061 )
				fieldNames[fieldCnt] = "VTB [0::3]", valSelects[fieldCnt++] = custMap.config4.b7.VTB;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.VTH = valSelects[fieldCnt++];
			if( product != A491061 )
				data.b7.VTB = valSelects[fieldCnt++];
			value = data.frame.fields.content;
			break;
		}
		
		case CUST_R5: 
		{
			customer5 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "CPM [0::3]", valSelects[fieldCnt++] = custMap.config5.bcom.CPM;
			if( product == A491061 )
			{
				fieldNames[fieldCnt] = "OLT [0::15]", valSelects[fieldCnt++] = custMap.config5.b6.OLT;
				fieldNames[fieldCnt] = "AOL [0::1]", valSelects[fieldCnt++] = custMap.config5.b6.AOL;
			}
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.CPM = valSelects[fieldCnt++];
			if( product != A491061 )
			{
				data.b6.OLT = valSelects[fieldCnt++];
				data.b6.AOL = valSelects[fieldCnt++];
			}
			value = data.frame.fields.content;
			break;
		}
		
		case CUST_R6:
		{
			customer6 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "VPT [0::63]", valSelects[fieldCnt++] = custMap.config6.bcom.VPT;
			fieldNames[fieldCnt] = "VLM [0::1]", valSelects[fieldCnt++] = custMap.config6.b6.VLM;
			switch( product )
			{
			case A491061: fieldNames[fieldCnt] = "VLR [0::1]", valSelects[fieldCnt++] = custMap.config6.b6.VLR; break;
			case A491071:
			case A491071_5:
			case A491071_3: fieldNames[fieldCnt] = "EWD [0::1]", valSelects[fieldCnt++] = custMap.config6.b7.EWD; break;
			}
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.VPT = valSelects[fieldCnt++];
			data.b6.VLM = valSelects[fieldCnt++];
			switch( product )
			{
			case A491061: data.b6.VLR = valSelects[fieldCnt++]; break;
			case A491071:
			case A491071_5:
			case A491071_3: data.b7.EWD = valSelects[fieldCnt++]; break;
			}
			value = data.frame.fields.content;
			break;
		}

		case CUST_R7:
		{
			customer7 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "THF [0::15]", valSelects[fieldCnt++] = custMap.config7.bcom.THF;
			fieldNames[fieldCnt] = "THR [0::15]", valSelects[fieldCnt++] = custMap.config7.bcom.THR;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.THF = valSelects[fieldCnt++];
			data.bcom.THR = valSelects[fieldCnt++];
			value = data.frame.fields.content;
			break;
		}

		case CUST_R8:
		{
			customer8 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "IHF1 [0::15]", valSelects[fieldCnt++] = custMap.config8.bcom.IHF1;
			fieldNames[fieldCnt] = "IHR1 [0::15]", valSelects[fieldCnt++] = custMap.config8.bcom.IHR1;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.IHF1 = valSelects[fieldCnt++];
			data.bcom.IHR1 = valSelects[fieldCnt++];
			value = data.frame.fields.content;
			break;
		}

		case CUST_R9:
		{
			customer9 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "IHF2 [0::15]", valSelects[fieldCnt++] = custMap.config9.bcom.IHF2;
			fieldNames[fieldCnt] = "IHR2 [0::15]", valSelects[fieldCnt++] = custMap.config9.bcom.IHR2;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.IHF2 = valSelects[fieldCnt++];
			data.bcom.IHR2 = valSelects[fieldCnt++];
			value = data.frame.fields.content;
			break;
		}

		case CUST_R10:
		{
			customer10 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "TLF [0::15]", valSelects[fieldCnt++] = custMap.config10.bcom.TLF;
			fieldNames[fieldCnt] = "TLR [0::15]", valSelects[fieldCnt++] = custMap.config10.bcom.TLR;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.TLF = valSelects[fieldCnt++];
			data.bcom.TLR = valSelects[fieldCnt++];
			value = data.frame.fields.content;
			break;
		}

		case CUST_R11:
		{
			customer11 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "ILF1 [0::15]", valSelects[fieldCnt++] = custMap.config11.bcom.ILF1;
			fieldNames[fieldCnt] = "ILR1 [0::15]", valSelects[fieldCnt++] = custMap.config11.bcom.ILR1;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.ILF1 = valSelects[fieldCnt++];
			data.bcom.ILR1 = valSelects[fieldCnt++];
			value = data.frame.fields.content;
			break;
		}

		case CUST_R12:
		{
			customer12 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "ILF2 [0::15]", valSelects[fieldCnt++] = custMap.config12.bcom.ILF2;
			fieldNames[fieldCnt] = "ILR2 [0::15]", valSelects[fieldCnt++] = custMap.config12.bcom.ILR2;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.ILF2 = valSelects[fieldCnt++];
			data.bcom.ILR2 = valSelects[fieldCnt++];
			value = data.frame.fields.content;
			break;
		}

		case CUST_R13:
		{
			customer13 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "WDC [0::3]", valSelects[fieldCnt++] = custMap.config13.bcom.WDC;
			fieldNames[fieldCnt] = "QAT [0::15]", valSelects[fieldCnt++] = custMap.config13.bcom.QAT;
			if( product == A491061 )
			{
				fieldNames[fieldCnt] = "S1C [0::1]", valSelects[fieldCnt++] = custMap.config13.b6.S1C;
				fieldNames[fieldCnt] = "S2C [0::1]", valSelects[fieldCnt++] = custMap.config13.b6.S2C;
				fieldNames[fieldCnt] = "S3C [0::1]", valSelects[fieldCnt++] = custMap.config13.b6.S3C;
			}
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.WDC = valSelects[fieldCnt++];
			data.bcom.QAT = valSelects[fieldCnt++];
			if( product == A491061 )
			{
				data.b6.S1C = valSelects[fieldCnt++];
				data.b6.S2C = valSelects[fieldCnt++];
				data.b6.S3C = valSelects[fieldCnt++];
			}
			value = data.frame.fields.content;
			break;
		}

		case CUST_R14:
		{
			customer14 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "S1G [0::7]", valSelects[fieldCnt++] = custMap.config14.b6.S1G;
			fieldNames[fieldCnt] = "S2G [0::7]", valSelects[fieldCnt++] = custMap.config14.b6.S2G;
			fieldNames[fieldCnt] = "S3G [0::7]", valSelects[fieldCnt++] = custMap.config14.b6.S3G;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.b6.S1G = valSelects[fieldCnt++];
			data.b6.S2G = valSelects[fieldCnt++];
			data.b6.S3G = valSelects[fieldCnt++];

			value = data.frame.fields.content;
			break;
		}

		case CUST_R15:
		{
			customer15 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "SAV [0::3]", valSelects[fieldCnt++] = custMap.NVMwrite.bcom.SAV;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.SAV = valSelects[fieldCnt++];
			value = data.frame.fields.content;
			break;
		}

		case CUST_R16:
		{
			customer16 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "QA [0::255]", valSelects[fieldCnt++] = custMap.QnA_WatchDog.bcom.QA;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.QA = valSelects[fieldCnt++];
			value = data.frame.fields.content;
			break;
		}

		case CUST_R17:
		{
			customer17 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "WDM [0::255]", valSelects[fieldCnt++] = custMap.WDmode.bcom.WDM;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.WDM = valSelects[fieldCnt++];
			value = data.frame.fields.content;
			break;
		}

		case CUST_R18:
		{
			customer18 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "FOT [0::1]",  valSelects[fieldCnt++] = custMap.SOFault0.bcom.FOT;
			fieldNames[fieldCnt] = "FTW [0::1]",  valSelects[fieldCnt++] = custMap.SOFault0.bcom.FTW;
			fieldNames[fieldCnt] = "FLSS [0::1]", valSelects[fieldCnt++] = custMap.SOFault0.bcom.FLSS;
			fieldNames[fieldCnt] = "FCPU [0::1]", valSelects[fieldCnt++] = custMap.SOFault0.bcom.FCPU;
			fieldNames[fieldCnt] = "FSE [0::1]",  valSelects[fieldCnt++] = custMap.SOFault0.bcom.FSE;
			fieldNames[fieldCnt] = "FVLO [0::1]", valSelects[fieldCnt++] = custMap.SOFault0.bcom.FVLO;
			fieldNames[fieldCnt] = "FWD [0::1]",  valSelects[fieldCnt++] = custMap.SOFault0.bcom.FWD;
			switch( product )
			{
			case A491061: 
				fieldNames[fieldCnt] = "FVDD [0::1]", valSelects[fieldCnt++] = custMap.SOFault0.b6.FVDD; 
				break;
			case A491071:
			case A491071_5:
			case A491071_3: 
				fieldNames[fieldCnt] = "FVLU [0::1]", valSelects[fieldCnt++] = custMap.SOFault0.b7.FVLU; 
				fieldNames[fieldCnt] = "FEWD [0::1]", valSelects[fieldCnt++] = custMap.SOFault0.b7.FEWD; 
				break;
			}
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.FOT =  valSelects[fieldCnt++];
			data.bcom.FTW =  valSelects[fieldCnt++];
			data.bcom.FLSS = valSelects[fieldCnt++];
			data.bcom.FCPU = valSelects[fieldCnt++];
			data.bcom.FSE =  valSelects[fieldCnt++];
			data.bcom.FVLO = valSelects[fieldCnt++];
			data.bcom.FWD =  valSelects[fieldCnt++];
			switch( product )
			{
			case A491061: 
				data.b6.FVDD = valSelects[fieldCnt++]; 
				break;
			case A491071:
			case A491071_5:
			case A491071_3: 
				data.b7.FVLU = valSelects[fieldCnt++]; 
				data.b7.FEWD = valSelects[fieldCnt++]; 
				break;
			}
			value = data.frame.fields.content;
			break;
		}

		case CUST_R19:
		{
			customer19 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "FVSU [0::1]", valSelects[fieldCnt++] = custMap.SOFault1.bcom.FVSU;
			fieldNames[fieldCnt] = "FVSO [0::1]", valSelects[fieldCnt++] = custMap.SOFault1.bcom.FVSO;
			fieldNames[fieldCnt] = "FVRU [0::1]", valSelects[fieldCnt++] = custMap.SOFault1.bcom.FVRU;
			fieldNames[fieldCnt] = "FVRO [0::1]", valSelects[fieldCnt++] = custMap.SOFault1.bcom.FVRO;
			fieldNames[fieldCnt] = "FVBU [0::1]", valSelects[fieldCnt++] = custMap.SOFault1.bcom.FVBU;
			fieldNames[fieldCnt] = "FGSU [0::1]", valSelects[fieldCnt++] = custMap.SOFault1.bcom.FGSU;
			fieldNames[fieldCnt] = "FDSO [0::1]", valSelects[fieldCnt++] = custMap.SOFault1.bcom.FDSO;
			switch( product )
			{
			case A491061: fieldNames[fieldCnt] = "FOC [0::1]", valSelects[fieldCnt++] = custMap.SOFault1.b6.FOC; break;
			case A491071:
			case A491071_5:
			case A491071_3: fieldNames[fieldCnt] = "FBRG [0::1]", valSelects[fieldCnt++] = custMap.SOFault1.b7.FBRG; break;
			}
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.FVSU = valSelects[fieldCnt++];
			data.bcom.FVSO = valSelects[fieldCnt++];
			data.bcom.FVRU = valSelects[fieldCnt++];
			data.bcom.FVRO = valSelects[fieldCnt++];
			data.bcom.FVBU = valSelects[fieldCnt++];
			data.bcom.FGSU = valSelects[fieldCnt++];
			data.bcom.FDSO = valSelects[fieldCnt++];
			switch( product )
			{
			case A491061: data.b6.FOC  = valSelects[fieldCnt++]; break;
			case A491071:
			case A491071_5:
			case A491071_3: data.b7.FBRG = valSelects[fieldCnt++]; break;
			}
			value = data.frame.fields.content;
			break;
		}

		case CUST_R20:
		{
			customer20 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "YGU [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd0.bcom.YGU;
			fieldNames[fieldCnt] = "YSU [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd0.bcom.YSU;
			fieldNames[fieldCnt] = "YSO [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd0.bcom.YSO;
			fieldNames[fieldCnt] = "YBU [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd0.bcom.YBU;
			fieldNames[fieldCnt] = "YRU [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd0.bcom.YRU;
			fieldNames[fieldCnt] = "YRO [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd0.bcom.YRO;
			fieldNames[fieldCnt] = "YDO [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd0.bcom.YDO;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.YGU = valSelects[fieldCnt++];
			data.bcom.YSU = valSelects[fieldCnt++];
			data.bcom.YSO = valSelects[fieldCnt++];
			data.bcom.YBU = valSelects[fieldCnt++];
			data.bcom.YRU = valSelects[fieldCnt++];
			data.bcom.YRO = valSelects[fieldCnt++];
			data.bcom.YDO = valSelects[fieldCnt++];
			value = data.frame.fields.content;
			break;
		}

		case CUST_R21:
		{
			customer21 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "YGU [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd1.bcom.YSC;
			fieldNames[fieldCnt] = "YSU [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd1.bcom.YSK;
			fieldNames[fieldCnt] = "YSO [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd1.bcom.YPS;
			fieldNames[fieldCnt] = "YBU [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd1.bcom.YLO;
			fieldNames[fieldCnt] = "YRU [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd1.bcom.YPL;
			fieldNames[fieldCnt] = "YRO [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd1.bcom.YPH;
			if( product == A491061 )
			{
				fieldNames[fieldCnt] = "YOL [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd1.b6.YOL;
				fieldNames[fieldCnt] = "YOC [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd1.b6.YOC;
			}
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.YSC = valSelects[fieldCnt++];
			data.bcom.YSK = valSelects[fieldCnt++];
			data.bcom.YPS = valSelects[fieldCnt++];
			data.bcom.YLO = valSelects[fieldCnt++];
			data.bcom.YPL = valSelects[fieldCnt++];
			data.bcom.YPH = valSelects[fieldCnt++];
			if( product == A491061 )
			{
				data.b6.YOL = valSelects[fieldCnt++];
				data.b6.YOC = valSelects[fieldCnt++];
			}
			value = data.frame.fields.content;
			break;
		}

		case CUST_R22:
		{
			customer22 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "YIU [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd2.bcom.YIU;
			fieldNames[fieldCnt] = "YCP [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd2.bcom.YCP;
			fieldNames[fieldCnt] = "YLS [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd2.bcom.YLS;
			fieldNames[fieldCnt] = "YOT [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd2.bcom.YOT;
			fieldNames[fieldCnt] = "YTW [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd2.bcom.YTW;
			switch( product )
			{
			case A491061: 
				fieldNames[fieldCnt] = "YMU [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd2.b6.YMU;
				fieldNames[fieldCnt] = "YMO [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd2.b6.YMO;
				fieldNames[fieldCnt] = "YIO [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd2.b6.YIO;
				break;
			case A491071_5:
			case A491071_3: 
				fieldNames[fieldCnt] = "YBR [0::1]", valSelects[fieldCnt++] = custMap.verifyCmd2.b7.YBR;
				break;
			}
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.YIU = valSelects[fieldCnt++];
			data.bcom.YCP = valSelects[fieldCnt++];
			data.bcom.YLS = valSelects[fieldCnt++];
			data.bcom.YOT = valSelects[fieldCnt++];
			data.bcom.YTW = valSelects[fieldCnt++];
			switch( product )
			{
			case A491061: 
				data.b6.YMU = valSelects[fieldCnt++]; 
				data.b6.YMO = valSelects[fieldCnt++]; 
				data.b6.YIO = valSelects[fieldCnt++]; 
				break;
			case A491071_5:
			case A491071_3: 
				data.b7.YBR = valSelects[fieldCnt++]; 
				break;
			}
			value = data.frame.fields.content;
			break;
		}

//		case CUST_R23:	break;	// read-only
//		case CUST_R24:	break;	// read-only

		case CUST_R25:
		{
			customer25 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "ALU [0::1]", valSelects[fieldCnt++] = custMap.Mask0.bcom.ALU;
			fieldNames[fieldCnt] = "AHU [0::1]", valSelects[fieldCnt++] = custMap.Mask0.bcom.AHU;
			fieldNames[fieldCnt] = "BLU [0::1]", valSelects[fieldCnt++] = custMap.Mask0.bcom.BLU;
			fieldNames[fieldCnt] = "BHU [0::1]", valSelects[fieldCnt++] = custMap.Mask0.bcom.BHU;
			fieldNames[fieldCnt] = "CLU [0::1]", valSelects[fieldCnt++] = custMap.Mask0.bcom.CLU;
			fieldNames[fieldCnt] = "CHU [0::1]", valSelects[fieldCnt++] = custMap.Mask0.bcom.CHU;
			fieldNames[fieldCnt] = "VCPU [0::1]", valSelects[fieldCnt++] = custMap.Mask0.bcom.VCPU;
			switch( product )
			{
			case A491061: 
				fieldNames[fieldCnt] = "VDO [0::1]", valSelects[fieldCnt++] = custMap.Mask0.b6.VDO;
				fieldNames[fieldCnt] = "VDU [0::1]", valSelects[fieldCnt++] = custMap.Mask0.b6.VDU;
				break;
			case A491071_5:
			case A491071_3: 
				fieldNames[fieldCnt] = "VLU [0::1]", valSelects[fieldCnt++] = custMap.Mask0.b7.VLU;
				break;
			}
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.ALU = valSelects[fieldCnt++];
			data.bcom.AHU = valSelects[fieldCnt++];
			data.bcom.BLU = valSelects[fieldCnt++];
			data.bcom.BHU = valSelects[fieldCnt++];
			data.bcom.CLU = valSelects[fieldCnt++];
			data.bcom.CHU = valSelects[fieldCnt++];
			data.bcom.VCPU = valSelects[fieldCnt++];
			switch( product )
			{
			case A491061: 
				data.b6.VDO = valSelects[fieldCnt++]; 
				data.b6.VDU = valSelects[fieldCnt++]; 
				break;
			case A491071_5:
			case A491071_3: 
				data.b7.VLU = valSelects[fieldCnt++]; 
				break;
			}
			value = data.frame.fields.content;
			break;
		}

		case CUST_R26:
		{
			customer26 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "ALO [0::1]", valSelects[fieldCnt++] = custMap.Mask1.bcom.ALO;
			fieldNames[fieldCnt] = "AHO [0::1]", valSelects[fieldCnt++] = custMap.Mask1.bcom.AHO;
			fieldNames[fieldCnt] = "BLO [0::1]", valSelects[fieldCnt++] = custMap.Mask1.bcom.BLO;
			fieldNames[fieldCnt] = "BHO [0::1]", valSelects[fieldCnt++] = custMap.Mask1.bcom.BHO;
			fieldNames[fieldCnt] = "CLO [0::1]", valSelects[fieldCnt++] = custMap.Mask1.bcom.CLO;
			fieldNames[fieldCnt] = "CHO [0::1]", valSelects[fieldCnt++] = custMap.Mask1.bcom.CHO;
			fieldNames[fieldCnt] = "VRU [0::1]", valSelects[fieldCnt++] = custMap.Mask1.bcom.VRU;
			fieldNames[fieldCnt] = "VRO [0::1]", valSelects[fieldCnt++] = custMap.Mask1.bcom.VRO;
			if( product == A491071_5 || product == A491071_3 || product == A491071 )
				fieldNames[fieldCnt] = "VBR [0::1]", valSelects[fieldCnt++] = custMap.Mask1.b7.VBR;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.ALO = valSelects[fieldCnt++];
			data.bcom.AHO = valSelects[fieldCnt++];
			data.bcom.BLO = valSelects[fieldCnt++];
			data.bcom.BHO = valSelects[fieldCnt++];
			data.bcom.CLO = valSelects[fieldCnt++];
			data.bcom.CHO = valSelects[fieldCnt++];
			data.bcom.VRU = valSelects[fieldCnt++];
			data.bcom.VRO = valSelects[fieldCnt++];
			if( product == A491071_5 || product == A491071_3 || product == A491071 )
				data.b7.VBR = valSelects[fieldCnt++];
			value = data.frame.fields.content;
			break;
		}

		case CUST_R27:
		{
			customer27 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "LAD [0::1]", valSelects[fieldCnt++] = custMap.Mask2.bcom.LAD;
			fieldNames[fieldCnt] = "LBD [0::1]", valSelects[fieldCnt++] = custMap.Mask2.bcom.LBD;
			fieldNames[fieldCnt] = "LCD [0::1]", valSelects[fieldCnt++] = custMap.Mask2.bcom.LCD;
			fieldNames[fieldCnt] = "TW [0::1]",  valSelects[fieldCnt++] = custMap.Mask2.bcom.TW;
			fieldNames[fieldCnt] = "BSU [0::1]", valSelects[fieldCnt++] = custMap.Mask2.bcom.BSU;
			fieldNames[fieldCnt] = "VLO [0::1]", valSelects[fieldCnt++] = custMap.Mask2.bcom.VLO;
			fieldNames[fieldCnt] = "VS [0::1]",  valSelects[fieldCnt++] = custMap.Mask2.bcom.VS;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.LAD = valSelects[fieldCnt++];
			data.bcom.LBD = valSelects[fieldCnt++];
			data.bcom.LCD = valSelects[fieldCnt++];
			data.bcom.TW  = valSelects[fieldCnt++];
			data.bcom.BSU = valSelects[fieldCnt++];
			data.bcom.VLO = valSelects[fieldCnt++];
			data.bcom.VS  = valSelects[fieldCnt++];
			value = data.frame.fields.content;
			break;
		}

		case CUST_R28:
		{
			customer28 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "ALU [0::1]", valSelects[fieldCnt++] = custMap.Diag0.bcom.ALU;
			fieldNames[fieldCnt] = "AHU [0::1]", valSelects[fieldCnt++] = custMap.Diag0.bcom.AHU;
			fieldNames[fieldCnt] = "BLU [0::1]", valSelects[fieldCnt++] = custMap.Diag0.bcom.BLU;
			fieldNames[fieldCnt] = "BHU [0::1]", valSelects[fieldCnt++] = custMap.Diag0.bcom.BHU;
			fieldNames[fieldCnt] = "CLU [0::1]", valSelects[fieldCnt++] = custMap.Diag0.bcom.CLU;
			fieldNames[fieldCnt] = "CHU [0::1]", valSelects[fieldCnt++] = custMap.Diag0.bcom.CHU;
			fieldNames[fieldCnt] = "VCPU [0::1]", valSelects[fieldCnt++] = custMap.Diag0.bcom.VCPU;
			if( product == A491061 )
			{
				fieldNames[fieldCnt] = "VDO [0::1]", valSelects[fieldCnt++] = custMap.Diag0.b6.VDO;
				fieldNames[fieldCnt] = "VDU [0::1]", valSelects[fieldCnt++] = custMap.Diag0.b6.VDU;
			}
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.ALU = valSelects[fieldCnt++];
			data.bcom.AHU = valSelects[fieldCnt++];
			data.bcom.BLU = valSelects[fieldCnt++];
			data.bcom.BHU = valSelects[fieldCnt++];
			data.bcom.CLU = valSelects[fieldCnt++];
			data.bcom.CHU = valSelects[fieldCnt++];
			data.bcom.VCPU = valSelects[fieldCnt++];
			if( product == A491061 )
			{
				data.b6.VDO = valSelects[fieldCnt++];
				data.b6.VDU = valSelects[fieldCnt++];
			}
			value = data.frame.fields.content;
			break;
		}

//		case CUST_R29:	break;	// read-only
//		case CUST_R30:	break;	// read-only

		case CUST_R31:
		{
			customer31 data;
			fieldCnt = 0;
			fieldNames[fieldCnt] = "AL [0::1]", valSelects[fieldCnt++] = custMap.Cntrl.bcom.AL;
			fieldNames[fieldCnt] = "AH [0::1]", valSelects[fieldCnt++] = custMap.Cntrl.bcom.AH;
			fieldNames[fieldCnt] = "BL [0::1]", valSelects[fieldCnt++] = custMap.Cntrl.bcom.BL;
			fieldNames[fieldCnt] = "BH [0::1]", valSelects[fieldCnt++] = custMap.Cntrl.bcom.BH;
			fieldNames[fieldCnt] = "CL [0::1]", valSelects[fieldCnt++] = custMap.Cntrl.bcom.CL;
			fieldNames[fieldCnt] = "CH [0::1]", valSelects[fieldCnt++] = custMap.Cntrl.bcom.CH;
			fieldNames[fieldCnt] = "DSR [0::1]", valSelects[fieldCnt++] = custMap.Cntrl.bcom.DSR;
			fieldNames[fieldCnt] = "DG [0::1]", valSelects[fieldCnt++] = custMap.Cntrl.bcom.DG;
			PopupIntegerDialog( regName[regNo], fieldNames, valSelects, fieldCnt, "Choose" );

			fieldCnt = 0;
			data.bcom.AL = valSelects[fieldCnt++];
			data.bcom.AH = valSelects[fieldCnt++];
			data.bcom.BL = valSelects[fieldCnt++];
			data.bcom.BH = valSelects[fieldCnt++];
			data.bcom.CL = valSelects[fieldCnt++];
			data.bcom.CH = valSelects[fieldCnt++];
			data.bcom.DSR = valSelects[fieldCnt++];
			data.bcom.DG = valSelects[fieldCnt++];
			value = data.frame.fields.content;
			break;
		}
		} // end of switch( regNo )
	} // end of regNo == -99

	etsSetTextColor( DBG_PRINT_COLOR );

	switch( regNo )
	{
	case CUST_R0:	custMap.config0.frame.fields.content = value;		serial.write( custMap.config0 );		break;
	case CUST_R2:	custMap.config2.frame.fields.content = value;		serial.write( custMap.config2 );		break;
	case CUST_R3:	custMap.config3.frame.fields.content = value;		serial.write( custMap.config3 );		break;
	case CUST_R4:	custMap.config4.frame.fields.content = value;		serial.write( custMap.config4 );		break;
	case CUST_R5:	custMap.config5.frame.fields.content = value;		serial.write( custMap.config5 );		break;
	case CUST_R6:	custMap.config6.frame.fields.content = value;		serial.write( custMap.config6 );		break;
	case CUST_R7:	custMap.config7.frame.fields.content = value;		serial.write( custMap.config7 );		break;
	case CUST_R8:	custMap.config8.frame.fields.content = value;		serial.write( custMap.config8 );		break;
	case CUST_R9:	custMap.config9.frame.fields.content = value;		serial.write( custMap.config9 );		break;
	case CUST_R10:	custMap.config10.frame.fields.content = value;		serial.write( custMap.config10 );		break;
	case CUST_R11:	custMap.config11.frame.fields.content = value;		serial.write( custMap.config11 );		break;
	case CUST_R12:	custMap.config12.frame.fields.content = value;		serial.write( custMap.config12 );		break;
	case CUST_R13:	custMap.config13.frame.fields.content = value;		serial.write( custMap.config13 );		break;
	case CUST_R14:	custMap.config14.frame.fields.content = value;		serial.write( custMap.config14 );		break;
	case CUST_R15:	custMap.NVMwrite.frame.fields.content = value;		serial.write( custMap.NVMwrite );		break;
	case CUST_R16:	custMap.QnA_WatchDog.frame.fields.content = value;	serial.write( custMap.QnA_WatchDog );	break;
	case CUST_R17:	custMap.WDmode.frame.fields.content = value;		serial.write( custMap.WDmode );			break;
	case CUST_R18:	custMap.SOFault0.frame.fields.content = value;		serial.write( custMap.SOFault0 );		break;
	case CUST_R19:	custMap.SOFault1.frame.fields.content = value;		serial.write( custMap.SOFault1 );		break;
	case CUST_R20:	custMap.verifyCmd0.frame.fields.content = value;	serial.write( custMap.verifyCmd0 );		break;
	case CUST_R21:	custMap.verifyCmd1.frame.fields.content = value;	serial.write( custMap.verifyCmd1 );		break;
	case CUST_R22:	custMap.verifyCmd2.frame.fields.content = value;	serial.write( custMap.verifyCmd2 );		break;
//	case CUST_R23:	custMap.verifyRslt0.frame.fields.content = value;	serial.write( custMap.verifyRslt0 );	break;	// read-only
//	case CUST_R24:	custMap.verifyRslt1.frame.fields.content = value;	serial.write( custMap.verifyRslt1 );	break;	// read-only
	case CUST_R25:	custMap.Mask0.frame.fields.content = value;			serial.write( custMap.Mask0 );			break;
	case CUST_R26:	custMap.Mask1.frame.fields.content = value;			serial.write( custMap.Mask1 );			break;
	case CUST_R27:	custMap.Mask2.frame.fields.content = value;			serial.write( custMap.Mask2 );			break;
//	case CUST_R28:	custMap.Diag0.frame.fields.content = value;			serial.write( custMap.Diag0 );			break;	// read-only
//	case CUST_R29:	custMap.Diag1.frame.fields.content = value;			serial.write( custMap.Diag1 );			break;	// read-only
//	case CUST_R30:	custMap.Diag2.frame.fields.content = value;			serial.write( custMap.Diag2 );			break;	// read-only
	case CUST_R31:	custMap.Cntrl.frame.fields.content = value;			serial.write( custMap.Cntrl );			break;
	case CUST_R1:	
				if( product == A491061 )
				{
					custMap.config1.frame.fields.content = value;		serial.write( custMap.config1 );		break;
				}
	default:
		etsprintf( ">> Illegal register number %d (%s::serial.write) <<\n", regNo, __FUNCTION__ );
		etsSetTextColor( NORMAL_COLOR );
		return FAILURE;
	}
	serial.run();

	etsSetTextColor( NORMAL_COLOR );
	return SUCCESS;
}

int w_eeprom( int regNo, unsigned data )
{
	etsSetTextColor( DBG_PRINT_COLOR );
	etsprintf( "EEPROM-write not implemented yet\n" );
	etsSetTextColor( NORMAL_COLOR );
	return SUCCESS;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//		 ____                     _               
//		|  _ \  ___  ___ ___   __| | ___ _ __ ___ 
//		| | | |/ _ \/ __/ _ \ / _` |/ _ \ '__/ __|
//		| |_| |  __/ (_| (_) | (_| |  __/ |  \__ \
//		|____/ \___|\___\___/ \__,_|\___|_|  |___/
//
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

// Formats a string (into <retBuf>) containing details about the state of the bits/fields in the register pointed-to by <pReg>.
// The pointer is passed in so that the contents can be the shadow/image of the register or the value actually read from the device.
char *decodeCustReg( pCustRegs pReg, int regNo, char *retBuf, size_t len )
{
	char buf[BUFSIZ];

	retBuf[0] = '\0';	// terminate the return-buffer so strcat()s can be used safely.

	switch( regNo )
	{
	case CUST_R0: 
		sprintf( retBuf, "DT   = %dd", pReg.config0->bcom.DT );
		switch( product )
		{
		case A491061:
			sprintf( buf, ", OCQ  = [%d], GTS  = [%d]", pReg.config0->b6.OCQ, pReg.config0->b6.GTS ), strcat( retBuf, buf );
			break;
		}
		break;

	case CUST_R1: 
		switch( product )
		{
		case A491061:
			sprintf( retBuf, "TOC  = %dd, OCT  = %dd", pReg.config1->b6.TOC, pReg.config1->b6.OCT );
			break;
		}
		break;

	case CUST_R2:  
		sprintf( retBuf, "TVD  = %dd, VDQ  = %dd", pReg.config2->bcom.TVD, pReg.config2->bcom.VDQ );
		break; 

	case CUST_R3:  
		sprintf( retBuf, "VTL  = %dd", pReg.config3->bcom.VTL );
		break;
	
	case CUST_R4:  
		sprintf( retBuf, "VTH  = %dd", pReg.config4->bcom.VTH );
		switch( product )
		{
		case A491071_5:
		case A491071_3: 
			sprintf( buf, ", VTB  = %dd", pReg.config4->b7.VTB ), strcat( retBuf, buf );
			break;
		}
		break;

	case CUST_R5:  
		sprintf( retBuf, "CPM  = %dd", pReg.config5->bcom.CPM );
		switch( product )
		{
		case A491061:
			sprintf( buf, ", OLT  = %dd, AOL  = [%d]", pReg.config5->b6.OLT, pReg.config5->b6.AOL ), strcat( retBuf, buf );
			break;
		}
		break;

	case CUST_R6:  
		sprintf( retBuf, "VLM  = [%d]", pReg.config6->b6.VLM );
		switch( product )
		{
		case A491061:
			sprintf( buf, ", VLR  = [%d]", pReg.config6->b6.VLR ), strcat( retBuf, buf );
			break;
		case A491071_5:
		case A491071_3: 
			sprintf( buf, ", EWD  = [%d]", pReg.config6->b7.EWD ), strcat( retBuf, buf );
			break;
		}
		sprintf( buf, ", VPT  = %dd", pReg.config6->bcom.VPT ), strcat( retBuf, buf );
		break;

	case CUST_R7:  
		sprintf( retBuf, "THF  = %dd, THR  = %dd", pReg.config7->bcom.THF, pReg.config7->bcom.THR );
		break;

	case CUST_R8:  
		sprintf( retBuf, "IHF1 = %dd, IHR1 = %dd", pReg.config8->bcom.IHF1, pReg.config8->bcom.IHR1 );
		break;

	case CUST_R9:  
		sprintf( retBuf, "IHF2 = %dd, IHR2 = %dd", pReg.config9->bcom.IHF2, pReg.config9->bcom.IHR2 );
		break;

	case CUST_R10: 
		sprintf( retBuf, "TLF  = %dd, TLR  = %dd", pReg.config10->bcom.TLF, pReg.config10->bcom.TLR );
		break;

	case CUST_R11: 
		sprintf( retBuf, "ILF1 = %dd, ILR1 = %dd", pReg.config11->bcom.ILF1, pReg.config11->bcom.ILR1 );
		break;

	case CUST_R12: 
		sprintf( retBuf, "ILF2 = %dd, ILR2 = %dd", pReg.config12->bcom.ILF2, pReg.config12->bcom.ILR2 );
		break;

	case CUST_R13: 
		sprintf( retBuf, "QAT  = %dd, WDC  = %d", pReg.config13->bcom.QAT, pReg.config13->bcom.WDC );
		switch( product )
		{
		case A491061:
			sprintf( buf, ", S1C  = [%d], S2C  = [%d], S3C  = [%d]", pReg.config13->b6.S1C, pReg.config13->b6.S2C, pReg.config13->b6.S3C ), strcat( retBuf, buf );
			break;
		}
		break;

	case CUST_R14: 
		switch( product )
		{
		case A491061:
			sprintf( retBuf, "S1G  = %dd, S2G  = %dd, S3G  = %dd", pReg.config14->b6.S1G, pReg.config14->b6.S2G, pReg.config14->b6.S3G );
			break;
		}
		break;

	case CUST_R15: 
		sprintf( retBuf, "SAV  = %dd", pReg.NVMwrite->bcom.SAV );
		break;

	case CUST_R16: 
		sprintf( retBuf, "QA   = %dd", pReg.QnA_WatchDog->bcom.QA );
		break;

	case CUST_R17: 
		sprintf( retBuf, "WDM  = %dd", pReg.WDmode->bcom.WDM );
		break;

	case CUST_R18: 
		sprintf( retBuf, "FDSO = [%d], FGSU = [%d], FVBU = [%d], FVRO = [%d], FVRU = [%d], FVSO = [%d], FVSU = [%d]", 
			pReg.SOFault1->bcom.FDSO, pReg.SOFault1->bcom.FGSU, pReg.SOFault1->bcom.FVBU, pReg.SOFault1->bcom.FVRO, 
			pReg.SOFault1->bcom.FVRU, pReg.SOFault1->bcom.FVSO, pReg.SOFault1->bcom.FVSU );
		switch( product )
		{
		case A491061:
			sprintf( buf, ", FOC  = [%d]", pReg.SOFault1->b6.FOC ), strcat( retBuf, buf );
			break;
		case A491071_5:
		case A491071_3: 
			sprintf( buf, ", FBRG = [%d]", pReg.SOFault1->b7.FBRG ), strcat( retBuf, buf );
			break;
		}
		break;

	case CUST_R19: 
		sprintf( retBuf, "FWD  = [%d], FVLO = [%d], FSE  = [%d], FCPU = [%d], FLSS = [%d], FTW  = [%d], FOT  = [%d]", 
			pReg.SOFault0->bcom.FWD, pReg.SOFault0->bcom.FVLO, pReg.SOFault0->bcom.FSE, pReg.SOFault0->bcom.FCPU, 
			pReg.SOFault0->bcom.FLSS, pReg.SOFault0->bcom.FTW, pReg.SOFault0->bcom.FOT );
		switch( product )
		{
		case A491061:
			sprintf( buf, ", FVCC = [%d]", pReg.SOFault0->b6.FVDD ), strcat( retBuf, buf );
			break;
		case A491071_5:
		case A491071_3: 
			sprintf( buf, ", FEWD = [%d], FVLU = [%d]", pReg.SOFault0->b7.FEWD, pReg.SOFault0->b7.FVLU ), strcat( retBuf, buf );
			break;
		}
		break;

	case CUST_R20: 
		sprintf( retBuf, "YDO  = [%d], YRO  = [%d], YRU  = [%d], YBU  = [%d], YSO  = [%d], YSU  = [%d], YGU  = [%d]", 
			pReg.verifyCmd0->bcom.YDO, pReg.verifyCmd0->bcom.YRO, pReg.verifyCmd0->bcom.YRU, pReg.verifyCmd0->bcom.YBU, 
			pReg.verifyCmd0->bcom.YSO, pReg.verifyCmd0->bcom.YSU, pReg.verifyCmd0->bcom.YGU );
		break;

	case CUST_R21: 
		sprintf( retBuf, "YPH  = [%d], YPL  = [%d], YLO  = [%d], YPS  = [%d], YSK  = [%d], YSC  = [%d]", 
			pReg.verifyCmd1->bcom.YPH, pReg.verifyCmd1->bcom.YPL, pReg.verifyCmd1->bcom.YLO, pReg.verifyCmd1->bcom.YPS, 
			pReg.verifyCmd1->bcom.YSK, pReg.verifyCmd1->bcom.YSC );
		switch( product )
		{
		case A491061:
			sprintf( buf, ", YOC  = [%d], YOL  = [%d]", pReg.verifyCmd1->b6.YOC, pReg.verifyCmd1->b6.YOL ), strcat( retBuf, buf );
			break;
		}
		break;

	case CUST_R22: 
		sprintf( retBuf, "YTW  = [%d], YOT  = [%d], YLS  = [%d], YCP  = [%d], YIU  = [%d]", 
			pReg.verifyCmd2->bcom.YTW, pReg.verifyCmd2->bcom.YOT, pReg.verifyCmd2->bcom.YLS, pReg.verifyCmd2->bcom.YCP, pReg.verifyCmd2->bcom.YIU );
		switch( product )
		{
		case A491061:
			sprintf( buf, ", YIO  = [%d], YMO  = [%d], YMU  = [%d]", pReg.verifyCmd2->b6.YIO, pReg.verifyCmd2->b6.YMO, pReg.verifyCmd2->b6.YMU ), strcat( retBuf, buf );
			break;
		case A491071_5:
		case A491071_3: 
			sprintf( buf, ", YBR  = [%d]", pReg.verifyCmd2->b7.YBR ), strcat( retBuf, buf );
			break;
		}
		break;

	case CUST_R23:	// read only
		sprintf( retBuf, "PCD  = [%d], PBD  = [%d], PAD  = [%d], QAE  = [%d], QTO  = [%d], LCD  = [%d], LBD  = [%d], LAD  = [%d]", 
			pReg.verifyRslt0->bcom.PCD, pReg.verifyRslt0->bcom.PBD, pReg.verifyRslt0->bcom.PAD, pReg.verifyRslt0->bcom.QAE, 
			pReg.verifyRslt0->bcom.QTO, pReg.verifyRslt0->bcom.LCD, pReg.verifyRslt0->bcom.LBD, pReg.verifyRslt0->bcom.LAD );
		switch( product )
		{
		case A491071_5:
		case A491071_3: 
			sprintf( buf, ", ETO = [%d]", pReg.verifyRslt0->b7.ETO ), strcat( retBuf, buf );
			break;
		}
		break;

	case CUST_R24: 	// read only
		sprintf( retBuf, "GDO  = [%d], SCS  = [%d], SBS  = [%d], SAS  = [%d]", 
			pReg.verifyRslt1->bcom.GDO, pReg.verifyRslt1->bcom.SCS, pReg.verifyRslt1->bcom.SBS, pReg.verifyRslt1->bcom.SAS );
		switch( product )
		{
		case A491061:
			sprintf( buf, ", S3D  = [%d], S2D  = [%d], S1D  = [%d]", pReg.verifyRslt1->b6.S3D, pReg.verifyRslt1->b6.S2D, pReg.verifyRslt1->b6.S1D ), strcat( retBuf, buf );
			break;
		}
		break;

	case CUST_R25: 
		sprintf( retBuf, "VCPU = [%d], CHU  = [%d], CLU  = [%d], BHU  = [%d], BLU  = [%d], AHU  = [%d], ALU  = [%d]", 
			pReg.Mask0->bcom.VCPU, pReg.Mask0->bcom.CHU, pReg.Mask0->bcom.CLU, pReg.Mask0->bcom.BHU, 
			pReg.Mask0->bcom.BLU, pReg.Mask0->bcom.AHU, pReg.Mask0->bcom.ALU );
		switch( product )
		{
		case A491061:
			sprintf( buf, ", VDU  = [%d], VDO  = [%d]", pReg.Mask0->b6.VDU, pReg.Mask0->b6.VDO ), strcat( retBuf, buf );
			break;
		case A491071_5:
		case A491071_3: 
			sprintf( buf, ", VLU  = [%d]", pReg.Mask0->b7.VLU ), strcat( retBuf, buf );
			break;
		}
		break;

	case CUST_R26: 
		sprintf( retBuf, "VRO  = [%d], VRU  = [%d], CHO  = [%d], CLO  = [%d], BHO  = [%d], BLO  = [%d], AHO  = [%d], ALO  = [%d]", 
			pReg.Mask1->bcom.VRO, pReg.Mask1->bcom.VRU, pReg.Mask1->bcom.CHO, pReg.Mask1->bcom.CLO, 
			pReg.Mask1->bcom.BHO, pReg.Mask1->bcom.BLO, pReg.Mask1->bcom.AHO, pReg.Mask1->bcom.ALO );
		switch( product )
		{
		case A491071_5:
		case A491071_3: 
			sprintf( buf, ", VBR  = [%d]", pReg.Mask1->b7.VBR ), strcat( retBuf, buf );
			break;
		}
		break;

	case CUST_R27: 
		sprintf( retBuf, "VS   = [%d], VLO  = [%d], BSU  = [%d], TW   = [%d], LCD  = [%d], LBD  = [%d], LAD  = [%d]", 
			pReg.Mask2->bcom.VS, pReg.Mask2->bcom.VLO, pReg.Mask2->bcom.BSU, pReg.Mask2->bcom.TW, 
			pReg.Mask2->bcom.LCD, pReg.Mask2->bcom.LBD, pReg.Mask2->bcom.LAD );
		break;

	case CUST_R28: 
		sprintf( retBuf, "VCPU = [%d], CHU  = [%d], CLU  = [%d], BHU  = [%d], BLU  = [%d], AHU  = [%d], ALU  = [%d]", 
			pReg.Diag0->bcom.VCPU, pReg.Diag0->bcom.CHU, pReg.Diag0->bcom.CLU, pReg.Diag0->bcom.BHU, 
			pReg.Diag0->bcom.BLU, pReg.Diag0->bcom.AHU, pReg.Diag0->bcom.ALU );
		switch( product )
		{
		case A491061:
			sprintf( buf, ", VDU  = [%d], VDO  = [%d]", pReg.Diag0->b6.VDU, pReg.Diag0->b6.VDO ), strcat( retBuf, buf );
			break;
		}
		break;

	case CUST_R29: 
		sprintf( retBuf, "VRO  = [%d], VRU  = [%d], CHO  = [%d], CLO  = [%d], BHO  = [%d], BLO  = [%d], AHO  = [%d], ALO  = [%d]", 
			pReg.Diag1->bcom.VRO, pReg.Diag1->bcom.VRU, pReg.Diag1->bcom.CHO, pReg.Diag1->bcom.CLO, 
			pReg.Diag1->bcom.BHO, pReg.Diag1->bcom.BLO, pReg.Diag1->bcom.AHO, pReg.Diag1->bcom.ALO );
		switch( product )
		{
		case A491071_5:
		case A491071_3: 
			sprintf( buf, ", VBR = [%d]", pReg.Diag1->b7.VBR ), strcat( retBuf, buf );
			break;
		}
		break;

	case CUST_R30: 
		sprintf( retBuf, "VC   = [%d], VB   = [%d], VA   = [%d], VSO  = [%d], VSU  = [%d], OL   = [%d]", 
			pReg.Diag2->bcom.VC, pReg.Diag2->bcom.VB, pReg.Diag2->bcom.VA, 
			pReg.Diag2->bcom.VSO, pReg.Diag2->bcom.VSU, pReg.Diag2->bcom.OL );
		switch( product )
		{
		case A491061:
			sprintf( buf, ", OC3  = [%d], OC2  = [%d], OC1  = [%d]", pReg.Diag2->b6.OC3, pReg.Diag2->b6.OC2, pReg.Diag2->b6.OC1 ), strcat( retBuf, buf );
			break;
		}
		break;

	case CUST_R31: 
		sprintf( retBuf, "DG   = [%d], DSR  = [%d], CH   = [%d], CL   = [%d], BH   = [%d], BL   = [%d], AH   = [%d], AL   = [%d]", 
			pReg.Cntrl->bcom.DG, pReg.Cntrl->bcom.DSR, pReg.Cntrl->bcom.CH, pReg.Cntrl->bcom.CL, 
			pReg.Cntrl->bcom.BH, pReg.Cntrl->bcom.BL, pReg.Cntrl->bcom.AH, pReg.Cntrl->bcom.AL );
		break;
	}

	return retBuf;
}

char *decodeTmodeReg( pTestmodeRegs pReg, int regNo, char *retBuf, size_t len )
{
	char buf[BUFSIZ];

	retBuf[0] = '\0';	// terminate the return-buffer so strcat()s can be used safely.

	switch( regNo )
	{
//	case TM_R4:			// undefined test-mode register addresses
//	case TM_R13:
//	case TM_R14:
//	case TM_R15:
//	case TM_R16:
//	case TM_R17:
//	case TM_R18:
//	case TM_R19:
//	case TM_R20:
//	case TM_R21:

	case TM_R0:
		sprintf( retBuf, "tmux_on_sdi = [%d], tmux_sel = %dd", pReg.dtmux->b.tmux_on_sdi, pReg.dtmux->b.tmux_sel );
		break;

	case TM_R1:
		sprintf( retBuf, "tmux_mode = %dd, tm_treg_rd_sel = [%d], tm_dis_sleep = [%d], tm_dis_wdclk = [%d]",
			pReg.int_test0->b.tmux_mode, pReg.int_test0->b.tm_treg_rd_sel, pReg.int_test0->b.tm_dis_sleep, pReg.int_test0->b.tm_dis_wdclk );
		break;

	case TM_R2:
		sprintf( retBuf, "force_fault_id = %dd, force_data = %dd", pReg.force->b.force_fault_id, pReg.force->b.force_data );
		break;

	case TM_R3:
		sprintf( retBuf, "tm_slow_wdclk_dis_msk = [%d], tm_vpos_ov_msk = [%d], tm_por_dis_msk = [%d], tm_se_fault_msk = [%d], tm_ee_fault_msk = [%d], tm_ot_fault_msk = [%d], tm_oc_fault_msk = [%d]",
			pReg.mask->b.tm_slow_wdclk_dis_msk, pReg.mask->b.tm_vpos_ov_msk, pReg.mask->b.tm_por_dis_msk, pReg.mask->b.tm_se_fault_msk, pReg.mask->b.tm_ee_fault_msk, pReg.mask->b.tm_ot_fault_msk, pReg.mask->b.tm_oc_fault_msk );
		break;

	case TM_R5:
		sprintf( retBuf, "ee_hvp_en = [%d], tm_vread = %dd, ee_speed = %dd, dis_ecc = [%d], dis_inv = [%d] ",
			pReg.eeconf0->b.ee_hvp_en, pReg.eeconf0->b.tm_vread, pReg.eeconf0->b.ee_speed, pReg.eeconf0->b.dis_ecc, pReg.eeconf0->b.dis_inv );
		break;

	case TM_R6:
		sprintf( retBuf, "trim_sel = [%d], ee_data_trim_data7_0 = 0x%02X (%dd)", pReg.eedata0->b.trim_sel, pReg.eedata0->b.ee_data_trim_data7_0, pReg.eedata0->b.ee_data_trim_data7_0 );
		break;
	case TM_R7:
		sprintf( retBuf, "ee_data_trim_data15_8 = 0x%02X (%dd)", pReg.eedata1->b.ee_data_trim_data15_8, pReg.eedata1->b.ee_data_trim_data15_8 );
		break;
	case TM_R8:
		sprintf( retBuf, "ee_data_trim_data23_16 = 0x%02X (%dd)", pReg.eedata2->b.ee_data_trim_data23_16, pReg.eedata2->b.ee_data_trim_data23_16 );
		break;
	case TM_R9:
		sprintf( retBuf, "trim_sel = [%d], ee_data_trim_data31_24 = 0x%02X (%dd)", pReg.eedata3->b.trim_wr, pReg.eedata3->b.ee_data_trim_data31_24, pReg.eedata3->b.ee_data_trim_data31_24 );
		break;

	case TM_R10:
		sprintf( retBuf, "ee_blockmode = %dd, auto_save = %dd, ee_addr_trim_addr = %dd", pReg.eectrl0->b.ee_blockmode, pReg.eectrl0->b.auto_save, pReg.eectrl0->b.ee_addr_trim_addr );
		break;

	case TM_R11:
		sprintf( retBuf, "ee_rd = [%d], ee_pr = [%d], ee_er = [%d], ee_en = [%d], ee_hvp_code = %dd",
			pReg.eectrl1->b.ee_rd, pReg.eectrl1->b.ee_pr, pReg.eectrl1->b.ee_er, pReg.eectrl1->b.ee_en, pReg.eectrl1->b.ee_hvp_code );
		break;

	case TM_R12:
		sprintf( retBuf, "ee_busy = [%d], ee_status = %dd", pReg.eestat->b.ee_busy, pReg.eestat->b.ee_status );
		break;

	case TM_R22:
		sprintf( retBuf, "tm_cst_force = %dd, tm_cst_force_val = %dd", pReg.fscal->b.tm_cst_force, pReg.fscal->b.tm_cst_force_val );
		break;

	case TM_R23:
		sprintf( retBuf, "tm_chp_shove = [%d], tm_chp_cs = %dd, tm_chp_ps = %dd", pReg.b_chp->b.tm_chp_shove, pReg.b_chp->b.tm_chp_cs, pReg.b_chp->b.tm_chp_ps );
		break;

	case TM_R24:
		sprintf( retBuf, "tm_t3_noc_dt = [%d], tm_t3_ov_filt = %dd, tm_t3_com = %dd", pReg.t3_chp0->b.tm_t3_noc_dt, pReg.t3_chp0->b.tm_t3_ov_filt, pReg.t3_chp0->b.tm_t3_com );
		break;

	case TM_R25:
		sprintf( retBuf, "tm_t3_mir = %dd, tm_t3_shove = %dd, tm_t3_fsm = %dd", pReg.t3_chp1->b.tm_t3_mir, pReg.t3_chp1->b.tm_t3_shove, pReg.t3_chp1->b.tm_t3_fsm );
		break;

	case TM_R26:
		sprintf( retBuf, "tm_spare = 0x%03X (%dd)", pReg.spare0->b.tm_spare, pReg.spare0->b.tm_spare );
		break;

	case TM_R27:
		sprintf( retBuf, "tm_gdstress = [%d], tm_vpump = [%d], tm_refok = [%d], tm_vposa_atb = [%d], tm_vposd_atb = [%d], tm_bg = [%d], tm_testslewen = [%d], tm_tsd = [%d], tm_frctsd = [%d]",
			pReg.ext_test0->b.tm_gdstress, pReg.ext_test0->b.tm_vpump, pReg.ext_test0->b.tm_refok, pReg.ext_test0->b.tm_vposa_atb, 
			pReg.ext_test0->b.tm_vposd_atb, pReg.ext_test0->b.tm_bg, pReg.ext_test0->b.tm_testslewen, pReg.ext_test0->b.tm_tsd, pReg.ext_test0->b.tm_frctsd );
		break;

	case TM_R28:
		sprintf( retBuf, "tm_en_atb = [%d], tm_vppfb = [%d], tm_dis_bc = [%d], tm_phs = %dd, tm_viouv = [%d], tm_cs_atb = %dd",
			pReg.ext_test1->b.tm_en_atb, pReg.ext_test1->b.tm_vppfb, pReg.ext_test1->b.tm_dis_bc, pReg.ext_test1->b.tm_phs, pReg.ext_test1->b.tm_viouv, pReg.ext_test1->b.tm_cs_atb );
		break;

	case TM_R29:
		sprintf( retBuf, "tm_eeamp_en = [%d], tm_en_vread = [%d], tm_pll_mult = %dd, tm_pll_strobe = [%d], tm_pll_vctrl = [%d], tm_phasem = [%d]",
			pReg.ext_test2->b.tm_eeamp_en, pReg.ext_test2->b.tm_en_vread, pReg.ext_test2->b.tm_pll_mult, pReg.ext_test2->b.tm_pll_strobe, pReg.ext_test2->b.tm_pll_vctrl, pReg.ext_test2->b.tm_phasem );
		break;

	case TM_R30:
		sprintf( retBuf, "scan_stop_clk_slow = [%d], tm_pll_disable = [%d], tm_osc_disable = [%d], tm_iddq_sense = %dd, scan_iddq_mode = [%d], scan_dly_mode = [%d], scan_mode = [%d]",
			pReg.dft_test0->b.scan_stop_clk_slow, pReg.dft_test0->b.tm_pll_disable, pReg.dft_test0->b.tm_osc_disable, pReg.dft_test0->b.tm_iddq_sense, pReg.dft_test0->b.scan_iddq_mode, pReg.dft_test0->b.scan_dly_mode, pReg.dft_test0->b.scan_mode );
		break;

	case TM_R31:
		sprintf( retBuf, "tm_pll_shove = [%d], tm_uvlo = [%d], tm_vpos = %dd",
			pReg.dft_test1->b.tm_pll_shove, pReg.dft_test1->b.tm_uvlo, pReg.dft_test1->b.tm_vpos );
		break;
	}

	return retBuf;
}

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//			 _       _        _   
//			| |_ ___| |_ __ _| |_ 
//			| __/ __| __/ _` | __|
//			| |_\__ \ || (_| | |_ 
//			\__|___/\__\__,_|\__|
//			                      
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
char *getRsrcName( int rsrcType, int rsrcNum )
{
	static int nameCnt = 0, lastRsrc = -1;
	static NAMESET_STR *ptr = NULL;

	if( rsrcType == -1 )
	{
		if( ptr ) free( ptr ), ptr = NULL;
		return NULL;
	}
	
	char *name = "(unnamed)";
	if( lastRsrc != rsrcType )
	{
		if( ptr ) free( ptr ), ptr = NULL;
		nameCnt = namesetstat( lastRsrc= rsrcType, -1, NULL, 0 );
	//	etsprintf( "%d names\n", nameCnt );
		if( nameCnt > 0 )
		{
			ptr = (NAMESET_STR *)malloc( sizeof(NAMESET_STR) * nameCnt );
			namesetstat( rsrcType, -1, ptr,	nameCnt );
		}
	}

	for( int j = 0; j < nameCnt; ++j )
		if( ptr[j].num == rsrcNum )
		{
			name = ptr[j].name;
			break;
		}

	return name;
}

int tstat(int mode)
{
	int i;

	// CBITs...
	UINT64 cbstat;
	cbstat = cbitstat(0);
	for( i = 0; i < 64; ++i )
		if( mode == -1 || (cbstat & ((UINT64)0x1 << i)) )
			etsprintf( "CBIT %02d: %-40s: %s\n", i, getRsrcName( NAME_CBIT, i ), (cbstat & ((UINT64)0x1 << i))? "closed" : "open" );

	// GPRs...
	int kstat[32], mstat[32];
 	gprstat( kstat, mstat );
	for( i = 0; i < 32; ++i )	// ...GPKs...
	{
		if( mode == -1 || kstat[i] )
			etsprintf( "GPK %02d: %-40s: %s\n", i+1, getRsrcName( NAME_GPRK, i+1 ), (kstat[i])? "closed" : "open" );
	}
	for( i = 0; i < 32; ++i )	// ...GPMs...
		if( mode == -1 || mstat[i] )
			etsprintf( "GPM %02d: %-40s: %s\n", i+1, getRsrcName( NAME_GPRM, i+1 ), (mstat[i])? "closed" : "open" );

	// SPUs...
	SP100_STR spStat;
	for( i = 0; i < 20*2; ++i )
		if( configcheck( CONFIG_SPU100, i ) )
		{
			sp100stat( i, &spStat );
			if( spStat.output_mode == -1 && spStat.measure_mode == -1 && spStat.clk_channel == -1 )
				continue;

			etsprintf( "SPU %02i: %-40s: ", i, getRsrcName( NAME_SP100, i ) );
			etsprintf( "output_mode %d;  ", spStat.output_mode );
			etsprintf( "measure_mode %d;  ", spStat.measure_mode );
			etsprintf( "irange %d;  ", spStat.irange );
			etsprintf( "vrange %d;  ", spStat.vrange );
			etsprintf( "clamp_stat %d;  ", spStat.clamp_stat );
			etsprintf( "clk_ratio %d;  ", spStat.clk_ratio );
			etsprintf( "mclkfreq %g;  ", spStat.mclkfreq );
//			etsprintf( "measured %g;  ", spStat.measured );
			etsprintf( "forced %g;  ", spStat.forced );
			etsprintf( "clk_channel %d;  ", spStat.clk_channel );
			etsprintf( "alarms %d;  ", spStat.alarms );
			etsprintf( "posiclamp %g;  ", spStat.posiclamp );
			etsprintf( "negiclamp %g;  ", spStat.negiclamp );
			etsprintf( "posvclamp %g;  ", spStat.posvclamp );
			etsprintf( "negvclamp %g;  ", spStat.negvclamp );
			etsprintf( "mvmeas_gain %d;  ", spStat.mvmeas_gain );
			etsprintf( "imeas_gain %d;  ", spStat.mimeas_gain );
			etsprintf( "mvadc_mode %d;  ", spStat.mvadc_mode );
			etsprintf( "miadc_mode %d;  ", spStat.miadc_mode );
			etsprintf( "vfilter_mode %d;  ", spStat.vfilter_mode );
			etsprintf( "ifilter_mode %d;  ", spStat.ifilter_mode );
			etsprintf( "acfilter_mode %d;  ", spStat.acfilter_mode );
//			etsprintf( "last_meas_mode %d;  ", spStat.last_meas_mode );
//			etsprintf( "last_adc_mode %d;  ", spStat.last_adc_mode );
   			etsprintf( "trigmode %d;  ", spStat.trigmode );
			etsprintf( "trigsource %d;  ", spStat.trigsource );
			etsprintf( "triglevel %g;  ", spStat.triglevel );
			etsprintf( "holdoffcount %d;  ", spStat.holdoffcount );
			etsprintf( "pretrigcount %d;  ", spStat.pretrigcount );
			etsprintf( "posttrigcount %d;  ", spStat.posttrigcount );
//			etsprintf( "slices_available %d;  ", spStat.slices_available );
			etsprintf( "zerovmax %g;  ", spStat.zerovmax );
			etsprintf( "type_rev %u;  ", spStat.type_rev );
//			etsprintf( "stride1 %d;  ", (int)spStat.stride1 );
//			etsprintf( "stride2 %d;  ", (int)spStat.stride2 );
//			etsprintf( "stride3 %d;  ", (int)spStat.stride3 );
//			etsprintf( "stride4 %d;  ", (int)spStat.stride4 );
			etsprintf( "Pedestal %g;  ", spStat.Pedestal );
			etsprintf( "PedestalMode %d;  ", spStat.PedestalMode );
			etsprintf( "PostSumGain %d;  ", spStat.PostSumGain );
			etsprintf( "DspOptionAvailable %d;  ", spStat.DspOptionAvailable );
			etsprintf( "VDspEnable %d;  ", spStat.VDspEnable );
			etsprintf( "IDspEnable %d;  ", spStat.IDspEnable );
			etsprintf( "KelvinMode %d\n", spStat.KelvinMode );
		}

	// APUs...
	APU12_STR apStat;
	for( i = 0; i < 20*12; ++i )
		if( configcheck( CONFIG_APU_PIN, i ) )
		{
			apu12stat( i, &apStat );
			etsprintf( "APU %02i: %-40s:\n", i, getRsrcName( NAME_APU12, i ) );
		}

	getRsrcName( -1, NULL );	// clear the name-heap
	return 0;
}
