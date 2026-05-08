struct CPOK_TESTS
{
	double	vcp_fall[NUM_SITES];
	double	vcp_rise[NUM_SITES];
	double	vcp_hys[NUM_SITES];
};

// Global Structure Function Call
CPOK_TESTS cpumpok;

struct CPUMP_TIMING
{
	double	CP1_frequency[NUM_SITES];
	double	CP2_frequency[NUM_SITES];
}; 

//Global Class Function Call
CPUMP_TIMING cptiming;

struct CPUMP_REGULATION
{

	double	MinNomLineReg_MinLoad[NUM_SITES];
	double	MinNomLineReg_MaxLoad[NUM_SITES];
	
	double	MaxNomLineReg_MinLoad[NUM_SITES];
	double	MaxNomLineReg_MaxLoad[NUM_SITES];

	double	MaxMinLineReg_MinLoad[NUM_SITES];
	double	MaxMinLineReg_MaxLoad[NUM_SITES];

	double	LoadReg_MinLine[NUM_SITES];
	double	LoadReg_NomLine[NUM_SITES];
	double	LoadReg_MaxLine[NUM_SITES];
	
	double	VbbMin_MinLoad[NUM_SITES];
	double	VbbMin_MaxLoad[NUM_SITES];
	double	VbbNom_MinLoad[NUM_SITES];
	double	VbbNom_MaxLoad[NUM_SITES];
	double	VbbMax_MinLoad[NUM_SITES];
	double	VbbMax_MaxLoad[NUM_SITES];

};

//Global Structure Function Call
CPUMP_REGULATION cpregulation;

