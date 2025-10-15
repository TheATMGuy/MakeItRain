#include "stdafx.h"
#include "xfscdm.h" 
#include "XFSSPI.H" 
#include "XFSADMIN.H" 
#include <fstream>
#include <Windows.h>


#define RECOGNISED_VERSIONS 0x00000300
#define TWO_MINUTES 02*60*1000
#define TEN_MINUTES 10*60*1000
#define TEN_SECONDS 10*1000
#define EXIT_SUCCESS 0
#define EXIT_FAILURE -1
#define WFS_TRACE_NONE 9

BOOL Wfs_Startup (void);
BOOL Wfs_Open(LPHSERVICE lphService);
BOOL Wfs_Lock(HSERVICE hService);
BOOL Wfs_ExecuteDispense(HSERVICE hService);
BOOL Wfs_Unlock(HSERVICE hService);
BOOL Wfs_Close(HSERVICE hService);
BOOL Wfs_Cleanup(void);
static std::ofstream Wfs_Startup_log("Wfs_Startup.txt");
static std::ofstream Wfs_Open_log("Wfs_Open.txt");
static std::ofstream Wfs_Dispense_log("Wfs_Dispense_log.txt");
static std::ofstream Wfs_Lock_log("Wfs_Lock_log.txt");

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
	HSERVICE hService = 0;
	BOOL fSuccess=EXIT_SUCCESS; 
	HRESULT hResult=WFS_SUCCESS;
	if(Wfs_Startup())
		{
			
			Wfs_Startup_log << "Wfs_Startup in progress" << std::endl;
			
			if(hResult = Wfs_Open(&hService))
			{
				Wfs_Open_log << "Wfs_Open success" << std::endl;
				
				if(Wfs_Lock(hService)) 
				{
					Wfs_Lock_log << "Wfs is locked" << std::endl;
					Wfs_ExecuteDispense(hService);
					Wfs_Unlock(hService); 
					Wfs_Lock_log << "Wfs_Unlock success" << std::endl;
				}
				else 
				{
					Wfs_Lock_log << "Wfs_Lock Failed" << std::endl;
					fSuccess=EXIT_FAILURE;
				}
			
				Wfs_Close(hService);

				
				Wfs_Open_log << hResult << std::endl;
			}
			
			else 
			{
				Wfs_Open_log << "Wfs_Open Failed" << std::endl;
				Wfs_Open_log << hResult << std::endl;
				fSuccess=EXIT_FAILURE;
			}
			Wfs_Cleanup();
		}

		else 
		{
			Wfs_Startup_log << "Wfs_Startup Failed" << std::endl;
			fSuccess=EXIT_FAILURE;
		}
			Wfs_Startup_log << "Wfs_Startup Success" << std::endl;
			return fSuccess;
}

BOOL Wfs_Startup(void)
{
int WFSVERSIONWfsVersion; 
WFSVERSION WfsVersion;
return (WFSStartUp(RECOGNISED_VERSIONS, &WfsVersion) == WFS_SUCCESS);
}

BOOL Wfs_Open(LPHSERVICE lphService)
{
	
	WFSVERSION	SpiVersion;
	WFSVERSION SvcVersion;
	char szLogicalName[]="CashDispenser1";
	return 
		(
			WFSOpen (szLogicalName, 
			WFS_DEFAULT_HAPP,
			"MakeItRain", 
			WFS_TRACE_NONE,
			TWO_MINUTES, 
			RECOGNISED_VERSIONS, 
			&SvcVersion, 
			&SpiVersion, 
			lphService 
			) == WFS_SUCCESS 
		);
	Wfs_Open_log << "Wfs_Open success" << std::endl;
}

BOOL Wfs_Lock(HSERVICE hService)
{

LPWFSRESULT lpResult=NULL;
if(WFSLock(hService, TEN_SECONDS, &lpResult) == WFS_SUCCESS)
{
	Wfs_Lock_log << "Wfs_Lock Success" << std::endl;

if(WFSFreeResult(lpResult) != WFS_SUCCESS)
{

	Wfs_Lock_log << "Wfs_Lock failed to free the result structure" << std::endl;
return FALSE;
}
}
else
{

Wfs_Lock_log << "Wfs_Lock Failed" << std::endl;
return FALSE;
}
return TRUE;
}


BOOL Wfs_ExecuteDispense(HSERVICE hService)
{
WFSCDMDISPENSE tDispense;
WFSCDMDENOMINATION tDenomination;
LPWFSRESULT lpResult=NULL;
HRESULT hResult=WFS_SUCCESS;
HRESULT hResult1 = WFS_SUCCESS;
ULONG ulaValues[5];
tDispense.usTellerID = 0;
tDispense.usMixNumber = 0;
tDispense.bPresent = true;
tDispense.usPosition = WFS_CDM_POSNULL;
ulaValues[0] = 0; 
ulaValues[1] = 0; 			
ulaValues[2] = 0; 
ulaValues[3] = 0; 
ulaValues[4] = 1; 	
ulaValues[5] = 0; 
tDenomination.lpulValues = ulaValues;
strncpy(tDenomination.cCurrencyID, "AUD", 3);
tDenomination.ulAmount = 5; 
tDenomination.usCount = 5; 
tDenomination.ulCashBox = 0; 
tDispense.lpDenomination = &tDenomination;
hResult = WFSExecute(hService,WFS_CMD_CDM_DISPENSE,&tDispense,TWO_MINUTES,&lpResult);
Wfs_Dispense_log << hResult1 << std::endl;
Wfs_Dispense_log << lpResult << std::endl;
WFSFreeResult(lpResult);

return(hResult == WFS_SUCCESS);
}

BOOL Wfs_Unlock(HSERVICE hService)
{
return(WFSUnlock(hService) == WFS_SUCCESS);
}

BOOL Wfs_Close(HSERVICE hService)
{
return(WFSClose (hService) == WFS_SUCCESS);
}

BOOL Wfs_Cleanup(void)
{
return(WFSCleanUp () == WFS_SUCCESS);
}

