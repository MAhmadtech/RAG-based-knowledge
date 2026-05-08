#include <vector>

typedef enum { AD_LINE = 0, AD_UNIT_STEP, AD_EXPO_STEP, AD_EXPO_STEP3, AD_EXPO_STEP5, AD_EXPO_STEP7, AD_TRI_WAVE, AD_SAW_WAVE, INVERT_AD_EXPO_STEP, INVERT_AD_EXPO_STEP3, INVERT_AD_EXPO_STEP5, INVERT_AD_EXPO_STEP7 } AD_SEGTYPES;

class AWGGen
{
public:
	int iTotalNumPts; // Total number of points in the AWG pattern
	int iNumSegments; // Total number of segments

	std::vector <int> iSegmentStartPt;
	std::vector <int> iSegmentStopPt;
	std::vector <int> iSegmentLength;

	std::vector <double> dSegmentStartValue;
	std::vector <double> dSegmentStopValue;

	std::vector <int> dSegmentLineType;

	double* dAWGArray;
	
	char* cSeq;
	char* cSeqWord;
	char* cAwgName;

	int InitArray (int iSegNum, const char* AwgGiveName);  
	int CreateAWG ();
	double AWGLoopUp	(double dLocation);
};

