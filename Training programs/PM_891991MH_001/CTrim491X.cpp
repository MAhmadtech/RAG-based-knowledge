#include "includes.h"

CTrim491X::CTrim491X(char* _lotNumber, double _temperature, int _waferNumber, int _waferX, int _waferY, bool loadData) :
	lotNumber(_lotNumber),
	waferNumber(_waferNumber),
	waferX(_waferX),
	waferY(_waferY),
	temperature(_temperature)
	{
		webService = HTTPWebService::GetInstance();
		if(loadData)
		{
			GetRecord();
		}
		else
		{
			for(int i=0; i < 3;i++)
			{
				CSGainValues[i] = 0.0;
				for(int j=0; j < 64;j++)
				{
					CSSimValues[i][j] = 0.0;
				}
			}
		}
	}

void CTrim491X::SetLotNum(char* lotNum)
{
	lotNumber.assign(lotNum);
}	
void CTrim491X::SetWaferNum(int waferNum)
{	
	waferNumber = waferNum;
}
void CTrim491X::SetWaferX(int _waferX)
{
	waferX = _waferX;
}
void CTrim491X::SetWaferY(int _waferY)
{
	waferY = _waferY;
}
void CTrim491X::SetTemperature(double _temperature)
{
	temperature = _temperature;
}
char* CTrim491X::GetLotNumber()
{
	return (char *)lotNumber.c_str();
}
int CTrim491X::GetWaferNumber()
{
	return waferNumber;
}
int CTrim491X::GetWaferX()
{
	return waferX;
}
int CTrim491X::GetWaferY()
{
	return waferY;
}
double CTrim491X::GetTemperature()
{
	return temperature;
}
double CTrim491X::GetGainValue(unsigned index)
{
	if(index > 2)
	{
		throw std::out_of_range("CTrim491X GetGain Value Array overflow detected.");
	}
	return CSGainValues[index];
}
double CTrim491X::GetSimValue(unsigned index1, unsigned index2)
{
	if( index1 > 2 || index2 > 63)
	{
		throw std::out_of_range("CTrim491X Sim Value Array overflow detected.");
	}
	return CSSimValues[index1][index2];
}
void CTrim491X::SetGainValue(unsigned index, double value)
{
	if(index > 2)
	{
		throw std::out_of_range("CTrim491X SetGain Value Array overflow detected.");
	}
	CSGainValues[index] = value ;
}

void CTrim491X::SetSimValue(unsigned index1, unsigned index2, double value)
{
	if( index1 > 2 || index2 > 63)
	{
		throw std::out_of_range("CTrim491X Sim Value Array overflow detected.");
	}
	 CSSimValues[index1][index2] = value;
}	
std::string CTrim491X::ConvertToXML()
{
	char convertBuffer[20];
	std::string returnString = "", xmlheader = "\"http://www.w3.org/2001/XMLSchema-instance\" xmlns:xsd=\"http://www.w3.org/2001/XMLSchema\"";
	TiXmlElement* DOMHeader;
	TiXmlDocument* doc = new TiXmlDocument();
	TiXmlDeclaration* decl = new TiXmlDeclaration("1.0", "UTF-8", "");
	doc->LinkEndChild(decl);
	DOMHeader = new TiXmlElement("Trim491XCStyle");
	doc->LinkEndChild(DOMHeader);
	
	TiXmlElement* lotNumberPtr = new TiXmlElement("lotNumber");
	TiXmlText*	lotNumberValue = new TiXmlText(lotNumber.c_str());
	lotNumberPtr->LinkEndChild(lotNumberValue);
	TiXmlElement* waferNumberPtr = new TiXmlElement("waferNumber");
	_itoa_s(waferNumber, convertBuffer, 10);
	TiXmlText*	waferNumberValue = new TiXmlText(convertBuffer);
	waferNumberPtr->LinkEndChild(waferNumberValue);

	TiXmlElement* waferXPtr = new TiXmlElement("waferX");
	_itoa_s(waferX, convertBuffer, 10);
	TiXmlText*	waferXValue = new TiXmlText(convertBuffer);
	waferXPtr->LinkEndChild(waferXValue);
	TiXmlElement* waferYPtr = new TiXmlElement("waferY");
	_itoa_s(waferY, convertBuffer, 10);
	TiXmlText*	waferYValue = new TiXmlText(convertBuffer);
	waferYPtr->LinkEndChild(waferYValue);
	
	TiXmlElement* temperaturePtr = new TiXmlElement("temperature");
	sprintf(convertBuffer, "%f", temperature);
		
	TiXmlText*	temperatureValue = new TiXmlText(convertBuffer);
	temperaturePtr->LinkEndChild(temperatureValue);

	TiXmlElement* CSGainValuesPtr = new TiXmlElement("CSGainValues");

	for(int i = 0; i < 3; i++)
		{
			TiXmlElement*	doubleText = new TiXmlElement("double");	
			CSGainValuesPtr->LinkEndChild(doubleText);
			sprintf(convertBuffer,"%f" ,CSGainValues[i]);
			doubleText->LinkEndChild(new TiXmlText(convertBuffer));
		}

	TiXmlElement* CSSimValues0Ptr = new TiXmlElement("CSSimValues0");

	for(int i = 0; i < 64; i++)
		{
			TiXmlElement*	doubleText = new TiXmlElement("double");	
			CSSimValues0Ptr->LinkEndChild(doubleText);
			sprintf(convertBuffer,"%f" ,CSSimValues[0][i]);
			doubleText->LinkEndChild(new TiXmlText(convertBuffer));
		}

	TiXmlElement* CSSimValues1Ptr = new TiXmlElement("CSSimValues1");

	for(int i = 0; i < 64; i++)
		{
			TiXmlElement*	doubleText = new TiXmlElement("double");	
			CSSimValues1Ptr->LinkEndChild(doubleText);
			sprintf(convertBuffer,"%f" ,CSSimValues[1][i]);
			doubleText->LinkEndChild(new TiXmlText(convertBuffer));
		}
				
	TiXmlElement* CSSimValues2Ptr = new TiXmlElement("CSSimValues2");

	for(int i = 0; i < 64; i++)
		{
			TiXmlElement*	doubleText = new TiXmlElement("double");	
			CSSimValues2Ptr->LinkEndChild(doubleText);
			sprintf(convertBuffer,"%f" ,CSSimValues[2][i]);
			doubleText->LinkEndChild(new TiXmlText(convertBuffer));
		}

	DOMHeader->LinkEndChild(lotNumberPtr);
	DOMHeader->LinkEndChild(waferNumberPtr);
	DOMHeader->LinkEndChild(waferXPtr);
	DOMHeader->LinkEndChild(waferYPtr);
	DOMHeader->LinkEndChild(temperaturePtr);
	DOMHeader->LinkEndChild(CSGainValuesPtr);
	DOMHeader->LinkEndChild(CSSimValues0Ptr);
	DOMHeader->LinkEndChild(CSSimValues1Ptr);
	DOMHeader->LinkEndChild(CSSimValues2Ptr);

	TiXmlPrinter printer;
	// attach it to the document you want to convert in to a std::string 
	doc->Accept(&printer);
	// Create a std::string and copy your document data in to the string    
	returnString = printer.CStr();

	delete doc;
	return  returnString;	
}

void CTrim491X::GetRecord()
{
	char convertBuffer[50]; 
	std::string request = "/PEDataService/Trim491XService.svc/getrecord?lotNumber=";
	request.append(lotNumber);
	request.append("&waferId=");
	_itoa_s(waferNumber, convertBuffer, 10);
	request.append(convertBuffer);
	_itoa_s(waferX, convertBuffer, 10);
	request.append("&waferX=");
	request.append(convertBuffer);
	_itoa_s(waferY, convertBuffer, 10);
	request.append("&waferY=");
	request.append(convertBuffer);
	sprintf(convertBuffer, "%f", temperature);
	request.append("&temperature=");
	request.append(convertBuffer);
	ConvertXMLToObject(webService->SendGetRequestToServer(request.c_str()));
}
char * CTrim491X::AddRecord()
{
	std::string serviceAddress = "/PEDataService/Trim491XService.svc/AddRecord";
	std::string xmlPacket = ConvertToXML();
	webService->SendPostRequestToServer(serviceAddress.c_str(),xmlPacket.c_str());
	return "Success";
}
void CTrim491X::ConvertXMLToObject(std::string data)
{
	TiXmlDocument doc;
	
	doc.Parse(data.c_str(),0,TIXML_ENCODING_UTF8 );

	std::string name;
	TiXmlElement* rootNode = doc.FirstChildElement();
		
	if(rootNode == NULL)
	{
		doc.Clear();
		throw(1);
	}

	try
	{
		for(TiXmlElement* parent = rootNode->FirstChildElement(); parent != NULL; parent = parent->NextSiblingElement())
		{
			name.assign(parent->Value());
			if(name.compare("lotNumber") == 0)
			{
				this->lotNumber = parent->GetText();	
				continue;
			}
			if(name.compare("waferNumber") == 0)
			{
				this->waferNumber = atoi(parent->GetText());	
				continue;
			}
			if(name.compare("waferX") == 0)
			{
				this->waferX = atoi(parent->GetText());	
				continue;
			}
			if(name.compare("waferY") == 0)
			{
				this->waferY = atoi(parent->GetText());	
				continue;
			}
			if(name.compare("temperature") == 0)
			{
				this->temperature = atof(parent->GetText());	
				continue;
			}

			if(name.compare("CSGainValues") == 0)
			{
				unsigned index = 0;
				//std::string currentNode = parent->FirstChildElement()->value();
				for(TiXmlElement* elem = parent->FirstChildElement(); elem != NULL; elem = elem->NextSiblingElement())
				{
					this->CSGainValues[index] = atof(elem->GetText());
					++index;
				}
			}
			if(name.compare("CSSimValues0") == 0)
			{
				unsigned index = 0;
				//std::string currentNode = parent->FirstChildElement()->value();
				for(TiXmlElement* elem = parent->FirstChildElement(); elem != NULL; elem = elem->NextSiblingElement())
				{
					this->CSSimValues[0][index] = atof(elem->GetText());
					++index;
				}
				continue;
			}
			if(name.compare("CSSimValues1") == 0)
			{
				unsigned index = 0;
				//std::string currentNode = parent->FirstChildElement()->value();
				for(TiXmlElement* elem = parent->FirstChildElement(); elem != NULL; elem = elem->NextSiblingElement())
				{
					this->CSSimValues[1][index] = atof(elem->GetText());
					++index;
				}
				continue;
			}
			if(name.compare("CSSimValues2") == 0)
			{
				unsigned index = 0;
				//std::string currentNode = parent->FirstChildElement()->value();
				for(TiXmlElement* elem = parent->FirstChildElement(); elem != NULL; elem = elem->NextSiblingElement())
				{
					this->CSSimValues[2][index] = atof(elem->GetText());
					++index;
				}
				continue;
			}
		}
	}
	catch(std::exception ex)
	{
		// error 
	}
}
void CTrim491X::GetRecord(char* _lotNumber, double _temperature, int _waferNumber, int _waferX, int _waferY)
{
	lotNumber = _lotNumber;
	waferNumber = _waferNumber;
	waferX = _waferX;
	waferY = _waferY;
	temperature = _temperature;
	GetRecord();
}
