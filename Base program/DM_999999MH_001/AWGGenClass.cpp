#include	"includes.h"

#include <algorithm> 
#include <numeric>

/*
At this point the user only needs to supply the number of segments needed
*/
int AWGGen::InitArray (int iSegNum, const char* AwgGiveName)
{
	iTotalNumPts = 0; // Total number of points in the AWG pattern
	iNumSegments = iSegNum; // Total number of segments

	iSegmentStartPt.resize(iSegNum);
	iSegmentStopPt.resize (iSegNum);
	iSegmentLength.resize (iSegNum);

	dSegmentStartValue.resize (iSegNum);
	dSegmentStopValue.resize (iSegNum);

	dSegmentLineType.resize (iSegNum);

	std::fill(dSegmentLineType.begin(), dSegmentLineType.end(), AD_LINE);

	dAWGArray = NULL;
	
	
	cSeq = new char [20];   
	cAwgName = new char [20];

	sprintf_s(cSeq, 50, " %sSeq", AwgGiveName);
	sprintf_s(cAwgName, 50, "%sAwg", AwgGiveName);


	return 1;
	
};

/*
The user needs to supply start value, stop value and the segment length of each segment
before calling this function.
*/
int AWGGen::CreateAWG()
{
	iTotalNumPts = accumulate(iSegmentLength.begin(), iSegmentLength.end(), 0);

	dAWGArray = new double [iTotalNumPts];

	// a simple 'x ON' type of master clock sequence
	cSeqWord = new char [20];
	sprintf_s(cSeqWord, 20, " %d ON", iTotalNumPts);

	// Now create the actual array
	int iSegCounter, iPtCounter;

	for (iSegCounter = 0, iPtCounter = 0; iSegCounter < iNumSegments; iSegCounter++)
	{
		if (iSegCounter == 0) // the first one
		{
			iSegmentStartPt [iSegCounter] = 1;
			iSegmentStopPt	[iSegCounter] = iSegmentLength[iSegCounter];
		}
		else // the rest
		{
			iSegmentStartPt [iSegCounter] = iSegmentStartPt [iSegCounter-1] + iSegmentLength[iSegCounter - 1];
			iSegmentStopPt	[iSegCounter] = iSegmentStopPt [iSegCounter-1] + iSegmentLength[iSegCounter];
		}

		int x1 = iSegmentStartPt			[iSegCounter] - 1; // because array starts at 0
		int x2 = iSegmentStopPt				[iSegCounter] - 1; // because array starts at 0
		double y1 = dSegmentStartValue 		[iSegCounter];
		double y2 = dSegmentStopValue 		[iSegCounter];
		int type = dSegmentLineType			[iSegCounter];

		double y, tao;

		for( iPtCounter = x1 ; iPtCounter <= x2; iPtCounter++)
		{
			switch (type)
			{
			case AD_LINE:			// make a line
				y = ((y2 - y1) / (x2 - x1)) * (iPtCounter - x1) + y1;  // y = mx + b
				break;
			case AD_UNIT_STEP:	// make a unit step transition
				if( iPtCounter <= (x1+(x2-x1)/2) )  // anything less than or equal to the midpoint
					y = y1;				
				else
					y = y2;				// else anything greater
				break;
			case AD_EXPO_STEP3:		// make an expotential step
				tao = 3;
			case AD_EXPO_STEP7:		// make an expotential step
				if(type == AD_EXPO_STEP7)
					tao = 7;
			case AD_EXPO_STEP5:		// make an expotential step

				if(y1 <= y2)				// if this will be a step up
					y = y1 + (y2 - y1)*(1.00 - (exp(-1.000*(iPtCounter -x1 )/((x2 - x1)/tao))));// if y1 = y2, this will give you a straight line at y1
					//y = y1 + pow((idx-x1), tao) * ( (y2-y1) / pow((x2-x1), tao)  );
				else						// else this is a step down
					y = y2 + (y1 - y2)*(exp(-1.000*( iPtCounter -x1)/((x2 - x1)/tao)));	
				break;

			case AD_EXPO_STEP:			// make an expotential step
					y = y1 + pow((iPtCounter -x1), tao) * ( (y2-y1) / pow((x2-x1), tao)  );
				break;
			case AD_TRI_WAVE:
				if( iPtCounter <= (x1+(x2-x1)/2) )  // anything less than or equal to the midpoint
					y = ((y2 - y1) / ((x1+(x2-x1)/2) - x1)) * (iPtCounter - x1) + y1;  // y = mx + b
				else
					y = ((y1 - y2) / (x2 - (x1+(x2-x1)/2))) * (iPtCounter - (x1+(x2-x1)/2)) + y2;  // y = mx + b
				break;
			} 

			dAWGArray[iPtCounter] = y;
		}
	}

	return 1;
};

/*
To look up corresponding AWG forced value for a given trip point
The user needs to do boundary check before using this function
*/

double AWGGen::AWGLoopUp(double dLocation)
{
	int iTripPoint = (int)dLocation - 1; // array starts at 0
	double dLeftOver = dLocation - floor(dLocation);
	double dReturn = dAWGArray [iTripPoint] + (dAWGArray [iTripPoint+1] - dAWGArray [iTripPoint])*dLeftOver;
	return dReturn;	
};