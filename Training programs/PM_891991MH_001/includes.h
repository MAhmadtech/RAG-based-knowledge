#include	<iostream>
#include	<fstream>
using namespace std;
#include	"ss_resource_constants.h"
//#include	"AllegroDriver_104.h"
//#include	"AllegroDriver_106.h"
#include	"AllegroDriver_115.h"
#include	"PM_891991MH_001.h"
#include	"serial.h"
#include	"CTrim491X.h"
#include	"prototype.h"
#include	"PM_891991MH_001_Awg.h"

#define		DATACACHE_ENABLED 

#if defined DATACACHE_ENABLED
	#include	"datacache_003.h"
	#pragma comment(lib, "datacache_003.lib")
	using namespace DataCache;
#endif
	 //Commented out for offline work

#include	"externs.h"

//-------------------------------------------- Auto Insertion Counter -----------------------------------------
    #include "cAIC.h"
    #include "shellapi.h"
    extern class cAIC objAIC;
//-------------------------------------------- Auto Insertion Counter -----------------------------------------
