#include "includes.h"
#include "cAIC.h"

int ns1,ns2,ns3,ns4;
int cs1,cs2,cs3,cs4;
int ps1,ps2,ps3,ps4;
int icnt1,icnt2,icnt3,icnt4;
int sitex_count;	
int Site;
int s;
int availableSite;
int sites;
int retrn;
int istat;
char s1[5]="";
char s2[5]="";
char s3[5]="";
char s4[5]="";
char cnt1[5],cnt2[5],cnt3[5],cnt4[5];
char *line = NULL;
FILE *inFilePtr;
static char res[2]="";//sStat check
static char res1[2]="";//sFlag check
static char check[2]="0";
static char *sFlag = "C:\\MPE_TE_auto_insertion\\FLAG.txt";
static char *sStat = "C:\\MPE_TE_auto_insertion\\STAT.txt";
static char *EXEpath = "C:\\MPE_TE_auto_insertion\\Auto_Insertion_Counter.exe";
static char String1[5],String2[5],String3[5],String4[5];
static char CS_create[100];
static char CS_count[100];


cAIC::cAIC(void)
: AIC_Bypass(false)
, bClose(false)
{
}

cAIC::~cAIC(void)
{
}

void cAIC::scan_tessID(void)
{
	Site=0;
	s=0;
	availableSite=0;
	sites =0;
	s1[0]='\0';s2[0]='\0';s3[0]='\0';s4[0]='\0';	
	//ns1=1;ns2=2;ns3=3;ns4=4;
	ns1=1;ns2=1;ns3=1;ns4=1;
	FOR_EACH_SITE( sites )
	{
		availableSite = sites + 1;			
		switch (availableSite)
		{
			case 1:
				strcpy(s1,String1);ns1=availableSite;icnt1+=1;break;
			case 2:
				strcpy(s2,String2);ns2=availableSite;icnt2+=1;break;
			case 3:
				strcpy(s3,String3);ns3=availableSite;icnt3+=1;break;
			case 4:
				strcpy(s4,String4);ns4=availableSite;icnt4+=1;break;
		}
	}
	ShellExecute(NULL,"open",EXEpath,"::::::::flag0",NULL,SW_HIDE);

site1:
	if (ns1!=0){
		char *sDescription[] = {"TESS ID Site 1: "};	
		char* Strings[] = {String1};
		retrn=PopupStringDialog("Please enter Contact Socket TESS ID for Site 1.",sDescription,Strings,sizeof(Strings)/sizeof(char *),"Note: Enter only valid TESS ID per site. If you have questions, Contact G. Ramos" );
		sprintf(CS_create,"%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s",String1,":","",":","",":","",":","",":","",":","",":","",":");
		shellexec();	
		istat=checkstat();
		if(retrn == IDCANCEL)
			{
				etsMessageBox("\nYou just BYPASSED the Auto Insertion Counter!.", MB_OK );
				String1[0]='\0';
				objAIC.AIC_Bypass=true;
				goto bypass_counter;
			}
		}	
		CS_create[0]='\0';
		if (istat==1)
		{
			goto site1;		
		}
site2:
	if (ns2!=0){
		char *sDescription[] = {"TESS ID Site 2: "};
		char* Strings[] = {String2};
		retrn=PopupStringDialog("Please enter Contact Socket TESS ID for Site 2.",sDescription,Strings,sizeof(Strings)/sizeof(char *),"Note: Enter only valid TESS ID per site. If you have questions, Contact G. Ramos" );
		sprintf(CS_create,"%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s","",":","",":",String2,":","",":","",":","",":","",":","",":");		
		shellexec();	
		istat=checkstat();
		if(retrn == IDCANCEL)
			{	
				etsMessageBox("\nYou just BYPASSED the Auto Insertion Counter!.", MB_OK );
				String2[0]='\0';
				objAIC.AIC_Bypass=true;
				goto bypass_counter;
			}
		}
		if (istat==1)
		{
			goto site2;
		}
site3:
	if (ns3!=0){
		char *sDescription[] = {"TESS ID Site 3: "};
		char* Strings[] = {String3};
		retrn=PopupStringDialog("Please enter Contact Socket TESS ID for Site 3.",sDescription,Strings,sizeof(Strings)/sizeof(char *),"Note: Enter only valid TESS ID per site. If you have questions, Contact G. Ramos" );
		sprintf(CS_create,"%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s","",":","",":","",":","",":",String3,":","",":","",":","",":");		
		shellexec();	
		istat=checkstat();
		if(retrn == IDCANCEL)
			{
				etsMessageBox("\nYou just BYPASSED the Auto Insertion Counter!.", MB_OK );
				String3[0]='\0';
				objAIC.AIC_Bypass=true;
				goto bypass_counter;
			}
		}
		if (istat==1)
		{
			goto site3;
		}
site4:
	if (ns4!=0){
		char *sDescription[] = {"TESS ID Site 4: "};
		char* Strings[] = {String4};
		retrn=PopupStringDialog("Please enter Contact Socket TESS ID for Site 4.",sDescription,Strings,sizeof(Strings)/sizeof(char *),"Note: Enter only valid TESS ID per site. If you have questions, Contact G. Ramos" );
		sprintf(CS_create,"%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s","",":","",":","",":","",":","",":","",":",String4,":","",":");		
		shellexec();	
		istat=checkstat();
		if(retrn == IDCANCEL)
			{
				etsMessageBox("\nYou just BYPASSED the Auto Insertion Counter!.", MB_OK );
				String4[0]='\0';
				objAIC.AIC_Bypass=true;
				goto bypass_counter;
			}
		}
		if (istat==1)
		{
			goto site4;
		}

bypass_counter:
		{}

}



int cAIC::checkstat(void)
{
	try
	{		
		do
		{
			//---- check Flag
			inFilePtr = fopen(sFlag, "r+");
			while (!feof(inFilePtr))
			{
				fscanf(inFilePtr, "%s", &line);sprintf(res1,"%s",&line);
			}
			fclose(inFilePtr);
		}while(res1[0]!=check[0]);
		
		//---- check Stat
		inFilePtr = fopen(sStat, "r+");
		while (!feof(inFilePtr))
		{
			fscanf(inFilePtr, "%s", &line);sprintf(res,"%s",&line);
		}
		fclose(inFilePtr);
 		if(res[0] == '1')
		{
			etsMessageBox("TESS ID mismatch detected!.\n\nPlease double-check your TESS ID per site to avoid inconvenience.",MB_OK);
			ShellExecute(NULL,"open",EXEpath,"::::::::flag0",NULL,SW_HIDE);
			return 1;
		}		
	}
	catch(...)
	{
		etsMessageBox("Exception error!.\n\nPlease double-check your TESS ID per site to avoid inconvenience.",MB_OK);
		return 1;
	}
	ShellExecute(NULL,"open",EXEpath,"::::::::flag0",NULL,SW_HIDE);
	return 0;

}



void cAIC::shellexec(void)
{
	ShellExecute(NULL,"open",EXEpath,"::::::::flag1",NULL,SW_HIDE);
	strcat(CS_create,"create");
	ShellExecute(NULL,"open",EXEpath,CS_create,NULL,SW_HIDE);
	CS_create[0]='\0';
	
	for(int i=0;i<1000000000;i++)
	{
	      //do nothing . Wait for VB program to ensure database comparison
	}

}



void cAIC::add_count(void)
{
	int	resolution=1000;
	sitex_count +=1;
	availableSite=0;
	sites =0;
 	ns1=0;ns2=0;ns3=0;ns4=0;
		FOR_EACH_SITE( sites )
		{
			availableSite = sites + 1;			
			switch (availableSite)
			{
				case 1:
					strcpy(s1,String1);ns1=availableSite;icnt1+=1;break;
				case 2:
					strcpy(s2,String2);ns2=availableSite;icnt2+=1;break;
				case 3:
					strcpy(s3,String3);ns3=availableSite;icnt3+=1;break;
				case 4:
					strcpy(s4,String4);ns4=availableSite;icnt4+=1;break;
			}
		}
	sprintf(cnt1,"%d", icnt1);
	sprintf(cnt2,"%d", icnt2);
	sprintf(cnt3,"%d", icnt3);
	sprintf(cnt4,"%d", icnt4);
	sprintf(CS_count,"%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s",s1,":",cnt1,":",s2,":",cnt2,":",s3,":",cnt3,":",s4,":",cnt4,":");
	strcat(CS_count,"count");

	if (sitex_count%resolution==0 || bClose==true)
	{	
		bClose=false;
		sitex_count=0;
		ShellExecute(NULL,"open",EXEpath,CS_count,NULL,SW_HIDE);
		icnt1 = 0; icnt2 = 0; icnt3 = 0; icnt4 = 0;
	}
	CS_count[0] = '\0';

}




void cAIC::onTestExit(int test_location, int PROBETEST, USER_SWITCHES user_switches_t)
{
	if (objAIC.AIC_Bypass == false &&  test_location != PROBETEST && GetUserSwitch( user_switches_t ))
	{
				objAIC.bClose=true;
				objAIC.add_count();
	}

}

void cAIC::onOnTestStartup(int test_location, int PROBETEST, USER_SWITCHES user_switches_t)
{

	if (objAIC.AIC_Bypass == false && test_location != PROBETEST && GetUserSwitch( user_switches_t ))
				objAIC.add_count();

}

bool cAIC::onOnTestInit(int test_location, int PROBETEST, USER_SWITCHES user_switches_t)
{
	if (objAIC.AIC_Bypass == false && test_location != PROBETEST && GetUserSwitch( user_switches_t ))
	{		
		objAIC.scan_tessID();
		if (objAIC.AIC_Bypass == true)
			{
				objAIC.AIC_Bypass = false; 
				return TRUE;
			}
			else 
				return TRUE;
	}
	else 
		return TRUE;

}

void cAIC::onUserInitEnd(USER_SWITCHES user_switches_t)
{
	SetGlobalSwitchName( user_switches_t, "Auto Insertion Counter" );//Note: Use only vacant user switch if GP1 is not available
	SetTestMainVariable(user_switches_t,	TRUE);//JMV- Enable AIC

}

void cAIC::onUserInit(void)
{
	char *Logonserver;
	Logonserver=getenv("LOGONSERVER");

	int user_login;
	user_login=GetTestMainVariable( SECURITY_LVL );

	//SHELL_LOGIN user_login;
	//user_login=(SHELL_LOGIN)GetTestMainVariable( SECURITY_LVL );

	//if (strstr(Logonserver,"\\AMPI"))
	if (strstr(Logonserver,"\\AMPI")||strstr(Logonserver,"\\AMTC"))
	{
		objAIC.AIC_Bypass = false;
	}
	else
	{
		objAIC.AIC_Bypass = true;
	}
	

}
