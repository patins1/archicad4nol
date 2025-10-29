
#include "NOLUtil.h"


#include "APIEnvir.h"
#include "ACAPinc.h"
#include "APIdefs.h"

#include "definitions.hpp"

// =============================================================================
//
// System Includes
//
// =============================================================================

#include	<math.h>
#include	<stdio.h>

// =============================================================================
//
// API Includes
//
// =============================================================================

#include	"Location.hpp"
#include	"Folder.hpp"
#include	"FileSystem.hpp"




// --- Includes ----------------------------------------------------------------

#include "DGModule.hpp"
#include "IAPIAttrUIData.hpp"
#include "APIAttrUIPanel.hpp"
#include "IAPIToolUIData.hpp"
#include "APIToolUIPanel.hpp"


using namespace System;
using namespace System::Text;
using namespace System::Runtime::InteropServices;
using namespace System::Collections::Generic;

namespace BIMTools {

System::Web::Script::Serialization::JavaScriptSerializer^ getSerializer() {
		System::Web::Script::Serialization::JavaScriptSerializer^ ser = gcnew System::Web::Script::Serialization::JavaScriptSerializer(gcnew ManualResolver());
        ser->MaxJsonLength = 20 * 1024 * 1024;
		return ser;
}

// -----------------------------------------------------------------------------
// Write formatted info into the report window
// Give an alert also (with the same content)
// -----------------------------------------------------------------------------

void __clrcall WriteReport_Alert (System::String^ format)
{

        System::IO::File::WriteAllText(NOLClient+"debug\\WriteReport_Alert.txt", format);
		char* str = (char*)(void*)Marshal::StringToHGlobalAnsi(format);	
		ACAPI_WriteReport (str, true);		
		Marshal::FreeHGlobal(System::IntPtr(str));	

}		// WriteReport_Alert


void ErrorBeep (System::String^ format, int errCode)
{
	WriteReport_Alert("ErrorBeep errorCode="+errCode+" message="+format);
}

// -----------------------------------------------------------------------------
// Convert the NeigID to element type
// -----------------------------------------------------------------------------

API_ElemTypeID	Neig_To_ElemID (API_NeigID neigID)
{
	API_ElemTypeID	typeID;
	GSErrCode		err;

	err = ACAPI_Goodies (APIAny_NeigIDToElemTypeID, &neigID, &typeID);
	if (err != NoError)
		typeID = API_ZombieElemID;

	return typeID;
}		// Neig_To_ElemID


void	CHCopyC (char* text, char* to)
{
		strcpy  (to, text);
}

void CHTruncate ( char * destination, char * source, size_t num ) {
	strncpy ( source, destination, num );
}

void setUserData(API_Element &element, System::String ^json)
{
	API_ElementUserData	userData;	
	GSErrCode			err;
	
	char* str = (char*)(void*)Marshal::StringToHGlobalAnsi(json);	
	BNZeroMemory (&userData, sizeof (API_ElementUserData));
	userData.dataHdl = BMAllocateHandle (Strlen32 (str) + 1, ALLOCATE_CLEAR, 0);
	if (userData.dataHdl == NULL)
		return;			//!!! error!!!
	userData.flags = APIUserDataFlag_Copy | APIUserDataFlag_UndoAble;	
	CHCopyC (str, *userData.dataHdl);  
	userData.platformSign = GS::Win_Platform_Sign;
	err = ACAPI_Element_SetUserData (&element.header, &userData);								
	BMKillHandle (&userData.dataHdl);
	System::Runtime::InteropServices::Marshal::FreeHGlobal(System::IntPtr(str));
	if (err != NoError) 
	{
		System::IO::File::WriteAllText(NOLClient + "debug\\ErrorMessage_setUserData.txt", "Error Code "+err);
		WriteReport_Alert ("Could not set user data! \n"+"Error Code "+err);
	}
}

}

[DllImport("KERNEL32.DLL", CharSet=CharSet::Auto, EntryPoint="GetPrivateProfileString")]
System::UInt32 GetPrivateProfileString(
   String^ lpAppName,
   String^ lpKeyName,
   String^ lpDefault,
   StringBuilder^ lpReturnedString,
   System::UInt32 nSize,
   String^ lpFileName);

System::String^ Ini::IniFile::IniReadValue(System::String^ Section, System::String^ Key)
{
    StringBuilder^ temp = gcnew StringBuilder(255);
    GetPrivateProfileString(Section, Key, "", temp, 255, this->path);
    return temp->ToString();

}
