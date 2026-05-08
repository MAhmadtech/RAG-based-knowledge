//need to define the GP user swith to use to enable the diag routine
//#define  EnableBoardDiags GP10


class BoardDiagnostic
{
public:
	
	BOOL SiteSwitches[NUM_SITES];
	BOOL allSites[NUM_SITES];
	bool BoardDiags; 
	bool LBCStatus[NUM_SITES];
	int LBC;
	int	site;

	int BoardDiagnostic_SOT(int bc_SOT);
	void BoardDignostic();
	void BoardDiagnostic_Init();
	void BoardDiagnostic_Complete(bool LBCStatus[NUM_SITES]);
	bool LBC_LogResultsAll(double LBCTestNumber, const char LBCDescription[], double LBC_LL, double LBC_UL, const char LBC_Unit[], RESULTS_STR *LBC_results, bool LBC_SiteStat[NUM_SITES]);
	bool LBC_LogResults(double LBCTestNumber, const char LBCDescription[], double LBC_LL, double LBC_UL, const char LBC_Unit[], double LBC_results,int LBC_site,bool LBC_SiteStat[NUM_SITES]);

};