
#include "NOLUtil.h"

#include <msclr/marshal_cppstd.h>

using namespace System;
using namespace System::Text;
using namespace System::Runtime::InteropServices;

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

API_ElemTypeID	Neig_To_ElemID(API_NeigID neigID)
{
	API_ElemType	type;
	GSErrCode		err;

	err = ACAPI_Element_NeigIDToElemType(neigID, type);
	if (err != NoError)
		type = API_ZombieElemID;

	return type.typeID;
}		// Neig_To_ElemID

void CHTruncate (const char * destination, char * source, size_t num ) {
	strncpy ( source, destination, num );
}

GSErrCode setUserData(API_Element &element, System::String ^json)
{
	API_ElementUserData	userData{};	
	GSErrCode			err;
	
	char* str = (char*)(void*)Marshal::StringToHGlobalAnsi(json);	
	userData.dataHdl = BMAllocateHandle (Strlen32 (str) + 1, ALLOCATE_CLEAR, 0);
	if (userData.dataHdl == NULL)
		return APIERR_MEMFULL;			//!!! error!!!	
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
	return err;
}

GSErrCode Undo_Trampoline(void* handlePtr)
{
    GCHandle handle = GCHandle::FromIntPtr(IntPtr(handlePtr));
    auto action = (System::Func<GSErrCode>^)handle.Target;
    GSErrCode result = action();
    handle.Free();
    return result;
}

GSErrCode CallUndo(System::String^ name, System::Func<GSErrCode>^ action)
{
    // pin managed delegate
    GCHandle handle = GCHandle::Alloc(action);
    void* ptr = GCHandle::ToIntPtr(handle).ToPointer();

    std::string nameNative = msclr::interop::marshal_as<std::string>(name);

    GSErrCode err = ACAPI_CallUndoableCommand(
        nameNative.c_str(),
        [ptr]() -> GSErrCode {
            return BIMTools::Undo_Trampoline(ptr);
        }
    );

    return err;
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