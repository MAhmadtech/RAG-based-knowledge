#include "datacomm_000.h"
#include "tinystr.h"
#include "tinyxml.h"

class __declspec(dllexport) CTrim491X
{
private:
	   HTTPWebService* webService;
	   std::string lotNumber;
	   int	waferNumber,
			waferX,
        	waferY;
       double temperature;
       double CSGainValues[3];
       double CSSimValues[3][64];
		
public:
	CTrim491X()
	{
		webService = HTTPWebService::GetInstance();
	}

	CTrim491X(char* _lotNumber, double _temperature, int _waferNumber, int _waferX, int _waferY, bool loadData=false);
	~CTrim491X(){}
	void ConvertXMLToObject(std::string data);
	void SetLotNum(char* lotNum);
	void SetWaferNum(int waferNum);
	void SetWaferX(int _waferX);
	void SetWaferY(int _waferY);
	void SetTemperature(double _temperature);
	char* GetLotNumber();
	int GetWaferNumber();
	int GetWaferX();
	int GetWaferY();
	double GetTemperature();
	double GetGainValue(unsigned index);
	double GetSimValue(unsigned index1, unsigned index2);
	void SetGainValue(unsigned index, double value);
	void SetSimValue(unsigned index1, unsigned index2, double value);
	void GetRecord();
	void GetRecord(char* _lotNumber, double _temperature, int _waferNumber, int _waferX, int _waferY);
	std::string ConvertToXML();
	char* AddRecord();
};
