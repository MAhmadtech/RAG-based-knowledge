#include	"includes.h"

void Datalog_TED(int &);


// Test Function: InitTest
ETS_PRGFLOW_FUNC InitTest( int DSIndex, LPCTSTR TestLabel )
{
    // Update test numbering information
    SetTestNumber( TestNmbr[DSIndex] );
    SetSubTestNumber( SubTestNmbr[DSIndex] );

	alarmstat( 2, NULL, 1 );

	//etsMessageBox("Need to initialize register maps in InitTest! !", MB_OK);

//	userMap.init();			// clear the register-images...
	tmMap.init();

	Datalog_TED(DSIndex);
     
    return( msSiteStat( MS_ALL ) ); // Return w/status
} // END_ETS_PRGFLOW_FUNC


void Datalog_TED(int &DSIndex)
{
	LPCTSTR ID_Station;
	char	tmp_buf[20];
	int		ID, site, stop_on_fail_sw;

	ID_Station = GetTestMainVariable( STATION_ID );

    if( strncmp( ID_Station, "<not specified>", strlen("<not specified>") ) == SUCCESS )
		Eagle_SN = -1;
    else
    {
        sscanf_s( ID_Station, "%5s%i", tmp_buf, _countof(tmp_buf), &ID );
        
        if( ID == 0 )
			sscanf_s( ID_Station, "%6s%i", tmp_buf, _countof(tmp_buf), &ID );

        Eagle_SN = ID;
    }

	///////////////////////////////////////////////
	// System ID, PIB ID & rev, [Probe Card ID & rev]
	///////////////////////////////////////////////
	TED_Match_flag = 1;
	FOR_EACH_SITE( site )
	{
		SetSubTestNumber( SubTestNmbr[DSIndex] );
		msLogResult( site, DSIndex, Eagle_SN );

		if( location == PACKAGETEST )
		{
			msLogResult( site, DSIndex + 1, EEPROM_PIB.readback_SN_num_int );
			
			//if( HW_Change || ( !HW_first && EEPROM_PIB.hardware_init == false && EEPROM_PIB.new_hw_detect == true) )	//hardware change detected
			//{
			//	HW_Change = true;
			//	msLogResult( site, DSIndex + 2, 99 );
			//}
			//else
				msLogResult( site, DSIndex + 2, EEPROM_PIB.TED_match );
			
			if (EEPROM_PIB.TED_match)
				TED_Match_flag = 0;
		}
		else
		{
			msLogResult( site, DSIndex + 1, EEPROM_UPIB.readback_SN_num_int );
			
			msLogResult( site, DSIndex + 2, EEPROM_UPIB.TED_match );

			SetSubTestNumber( SubTestNmbr[DSIndex + 5] );
			msLogResult( site, DSIndex + 5, EEPROM_PRB.readback_SN_num_int );
			
			msLogResult( site, DSIndex + 6, EEPROM_PRB.TED_match );
				
			if (EEPROM_PRB.TED_match && EEPROM_UPIB.TED_match)
				TED_Match_flag = 0;
		}
		HW_first = false;

		static double temps[] = { NULL, 25.0, -40.0, 125.0 };					// ROOM, COLD, HOT (starting at index '1')

		SetSubTestNumber( SubTestNmbr[DSIndex + 7] );
		msLogResult( site, DSIndex + 7, (double)cas );							// CAS
		msLogResult( site, DSIndex + 8, (double)prodCode );					// Device
		msLogResult( site, DSIndex + 9, temps[temperature] );					// Test_Temp (temperature is '1' based)
		if( location == PACKAGETEST )
			msLogResult( site, DSIndex + 10, (double)limits );					// Test_Type
		else
		{
			SetSubTestNumber( SubTestNmbr[DSIndex + 11] );
			msLogResult( site, DSIndex + 11, (double)probe_pass );				// Probe_Type
		}
		if( GetTestSwitch(STOP_ON_FAIL) )
		{
				stop_on_fail_sw = 1; //stop on fail is off
		}		
		else
		{
				stop_on_fail_sw = 0; //stop on fail is on
		}			

		if(dsc == AA)
		{
			msLogResult( site, DSIndex + 12, AA); // Log bonding option
		}
		if(dsc == AB)
		{
			msLogResult( site, DSIndex + 12, AB); // Log bonding option
		}
		if(dsc == AC)
		{
			msLogResult( site, DSIndex + 12, AC); // Log bonding option
		}
		if(dsc == AD)
		{
			msLogResult( site, DSIndex + 12, AD); // Log bonding option
		}
		if(dsc == BA)
		{
			msLogResult( site, DSIndex + 12, BA); // Log bonding option
		}

		// StopOnFailSwitch
		FOR_EACH_SITE( site )
		{
			msLogResult( site, DSIndex + 13, stop_on_fail_sw); // Log Stop On Fail
		}
	}
    DSIndex += 12;
	SetSubTestNumber( SubTestNmbr[DSIndex] );
}