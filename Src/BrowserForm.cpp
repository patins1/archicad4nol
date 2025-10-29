#include "BrowserForm.h"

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

using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Runtime::InteropServices;

namespace Panel_Test {
	
	public enum class OLECMDID
	{
		// ...
		OLECMDID_OPTICAL_ZOOM = 63,
		OLECMDID_OPTICAL_GETZOOMRANGE = 64,
		// ...
	};

	public enum class OLECMDEXECOPT
	{
		// ...
		OLECMDEXECOPT_DONTPROMPTUSER = 2,
		// ...
	};

	public enum class OLECMDF
	{
		// ...
		OLECMDF_SUPPORTED = 1
	};

#if (__STDC__ && !defined(_FORCENAMELESSUNION)) || defined(NONAMELESSUNION) || (!defined(_MSC_EXTENSIONS) && !defined(_FORCENAMELESSUNION))
#define __VARIANT_NAME_1 n1
#define __VARIANT_NAME_2 n2
#define __VARIANT_NAME_3 n3
#define __VARIANT_NAME_4 brecVal
#else
#define __tagVARIANT
#define __VARIANT_NAME_1
#define __VARIANT_NAME_2
#define __VARIANT_NAME_3
#define __tagBRECORD
#define __VARIANT_NAME_4
#endif

typedef /* [wire_marshal] */ struct tagVARIANT VARIANT;

typedef unsigned short VARTYPE;
typedef double DOUBLE;
typedef short VARIANT_BOOL;
typedef VARIANT_BOOL _VARIANT_BOOL;
typedef LONG SCODE;
typedef struct tagCY
    {
    LONGLONG int64;
    } 	CY;
typedef double DATE;
typedef struct tagDEC
    {
    USHORT wReserved;
    BYTE scale;
    BYTE sign;
    ULONG Hi32;
    ULONGLONG Lo64;
    } 	DECIMAL;


struct tagVARIANT
    {
    union 
        {
        struct __tagVARIANT
            {
            VARTYPE vt;
            WORD wReserved1;
            WORD wReserved2;
            WORD wReserved3;
            union 
                {
                LONGLONG llVal;
                LONG lVal;
                BYTE bVal;
                SHORT iVal;
                FLOAT fltVal;
                DOUBLE dblVal;
                VARIANT_BOOL boolVal;
                _VARIANT_BOOL _bool;
                SCODE scode;
                CY cyVal;
                DATE date;
//                BSTR bstrVal;
//                IUnknown *punkVal;
//                IDispatch *pdispVal;
//                SAFEARRAY *parray;
                BYTE *pbVal;
                SHORT *piVal;
                LONG *plVal;
                LONGLONG *pllVal;
                FLOAT *pfltVal;
                DOUBLE *pdblVal;
                VARIANT_BOOL *pboolVal;
                _VARIANT_BOOL *pbool;
                SCODE *pscode;
                CY *pcyVal;
                DATE *pdate;
//                BSTR *pbstrVal;
//                IUnknown **ppunkVal;
//                IDispatch **ppdispVal;
//                SAFEARRAY **pparray;
                VARIANT *pvarVal;
                PVOID byref;
                CHAR cVal;
                USHORT uiVal;
                ULONG ulVal;
                ULONGLONG ullVal;
                INT intVal;
                UINT uintVal;
//                DECIMAL *pdecVal;
                CHAR *pcVal;
                USHORT *puiVal;
                ULONG *pulVal;
                ULONGLONG *pullVal;
                INT *pintVal;
                UINT *puintVal;
                struct __tagBRECORD
                    {
                    PVOID pvRecord;
                    PVOID *pRecInfo;//IRecordInfo *pRecInfo;
                    } 	__VARIANT_NAME_4;
                } 	__VARIANT_NAME_3;
            } 	__VARIANT_NAME_2;
        DECIMAL decVal;
        } 	__VARIANT_NAME_1;
    } ;

	[ComImport, TypeLibType(TypeLibTypeFlags::FOleAutomation | TypeLibTypeFlags::FDual | TypeLibTypeFlags::FHidden), Guid("D30C1661-CDAF-11d0-8A3E-00C04FC9E26E")]
	public interface class IWebBrowser2 //SuppressUnmanagedCodeSecurity,
	{
		[DispId(100)]
		void GoBack();
		[DispId(0x65)]
		void GoForward();
		[DispId(0x66)]
		void GoHome();
		[DispId(0x67)]
		void GoSearch();
		[DispId(0x68)]
		void Navigate([In] System::String ^Url, [In] Object ^%flags, [In] Object ^%targetFrameName, [In] Object ^%postData, [In] Object ^%headers);
		[DispId(-550)]
		void Refresh();
		[DispId(0x69)]
		void Refresh2([In] Object ^%level);
		[DispId(0x6a)]
		void Stop();
		[DispId(200)]
		property Object ^Application{Object ^get();}
		[DispId(0xc9)]
		property Object ^Parent{Object ^get();}
		[DispId(0xca)]
		property Object ^Container{Object ^get();}
		[DispId(0xcb)]
		property Object ^Document{Object ^get();}
		[DispId(0xcc)]
		property bool TopLevelContainer{bool get();}
		[DispId(0xcd)]
		property System::String ^Type{System::String ^get();}
		[DispId(0xce)]
		property int Left{int get(); void set(int value);}
		[DispId(0xcf)]
		property int Top{int get(); void set(int value);}
		[DispId(0xd0)]
		property int Width{int get(); void set(int value);}
		[DispId(0xd1)]
		property int Height{int get(); void set(int value);}
		[DispId(210)]
		property System::String ^LocationName{System::String ^get();}
		[DispId(0xd3)]
		property System::String ^LocationURL{System::String ^get();}
		[DispId(0xd4)]
		property bool Busy{bool get();}
		[DispId(300)]
		void Quit();
		[DispId(0x12d)]
		void ClientToWindow([System::Runtime::InteropServices::Out] int %pcx, [System::Runtime::InteropServices::Out] int %pcy);
		[DispId(0x12e)]
		void PutProperty([In] System::String ^property, [In] Object ^vtValue);
		[DispId(0x12f)]
		Object ^GetProperty([In] System::String ^property);
		[DispId(0)]
		property System::String ^Name{System::String ^get();}
		[DispId(-515)]
		property int HWND{int get();}
		[DispId(400)]
		property System::String ^FullName{System::String ^get();}
		[DispId(0x191)]
		property System::String ^Path{System::String ^get();}
		[DispId(0x192)]
		property bool Visible{bool get(); void set(bool value);}
		[DispId(0x193)]
		property bool StatusBar{bool get(); void set(bool value);}
		[DispId(0x194)]
		property System::String ^StatusText{System::String ^get(); void set(System::String ^value);}
		[DispId(0x195)]
		property int ToolBar{int get(); void set(int value);}
		[DispId(0x196)]
		property bool MenuBar{bool get(); void set(bool value);}
		[DispId(0x197)]
		property bool FullScreen{bool get(); void set(bool value);}
		[DispId(500)]
		void Navigate2([In] Object ^%URL, [In] Object ^%flags, [In] Object ^%targetFrameName, [In] Object ^%postData, [In] Object ^%headers);
		[DispId(0x1f5)]
		OLECMDF ^QueryStatusWB([In] OLECMDID ^cmdID);
		[DispId(0x1f6)]
		void ExecWB(OLECMDID cmdID, OLECMDEXECOPT cmdexecopt, VARIANT  *pvaIn, VARIANT *pvaOut);
		[DispId(0x1f7)]
		void ShowBrowserBar([In] Object ^%pvaClsid, [In] Object ^%pvarShow, [In] Object ^%pvarSize);
		[DispId(-525)]
		property WebBrowserReadyState ^ReadyState{WebBrowserReadyState ^get();}
		[DispId(550)]
		property bool Offline{bool get(); void set(bool value);}
		[DispId(0x227)]
		property bool Silent{bool get(); void set(bool value);}
		[DispId(0x228)]
		property bool RegisterAsBrowser{bool get(); void set(bool value);}
		[DispId(0x229)]
		property bool RegisterAsDropTarget{bool get(); void set(bool value);}
		[DispId(0x22a)]
		property bool TheaterMode{bool get(); void set(bool value);}
		[DispId(0x22b)]
		property bool AddressBar{bool get(); void set(bool value);}
		[DispId(0x22c)]
		property bool Resizable{bool get(); void set(bool value);}
	};


	
[DllImport("Ole32.dll", CharSet=CharSet::Auto, EntryPoint="OleInitialize")]
HRESULT  OleInitialize(
   _In_  LPVOID pvReserved);

static HRESULT oleResult = OleInitialize(nullptr);

static char lastWrittenFamilyFileName[1000];
	
System::Void BrowserForm::BrowserForm_KeyDown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e)
{
	sender = sender;
	switch (e->KeyCode)
	{
		case Keys::Subtract:
		case Keys::Add:
			if (e->Modifiers == Keys::Control)
			{
				zoomFactor += e->KeyCode == Keys::Add ? 1 : -1;

				VARIANT zoomVariant;
				VARIANT out;
				zoomVariant.vt = 3;//Variable type is 4-byte signed INT.
				zoomVariant.lVal = zoomFactor;
				out.vt = 0; // Variable type is not specified.

				(safe_cast<IWebBrowser2^>(webBrowser1->ActiveXInstance))->ExecWB(OLECMDID::OLECMDID_OPTICAL_ZOOM, OLECMDEXECOPT::OLECMDEXECOPT_DONTPROMPTUSER, &zoomVariant, &out);
			}
			break;
	}
}

System::Void BrowserForm::BrowserForm_Activated(System::Object^ sender, System::EventArgs^ e)
{
	e = e;
	sender = sender;
	this->webBrowser1->Focus(); // to get KeyDown event
}



void showBrowser()
{			
	BrowserForm^ dlg = BrowserForm::dlg;
	if (dlg != nullptr)
	{
		if (dlg->Visible)
		{
			dlg->BringToFront();
			return;
		}
		dlg->~BrowserForm();
		dlg = nullptr;
		BrowserForm::dlg = nullptr;
	}

	System::String^ iniPath = NOLClient+"config.ini";
	System::String^ BIMUIURL = (gcnew Ini::IniFile(NOLServer + "config.ini"))->IniReadValue("MAIN", "BIMUIURL");
	if (BIMUIURL == "")
	{
		BIMUIURL = (gcnew Ini::IniFile(iniPath))->IniReadValue("MAIN", "BIMUIURL");
		if (BIMUIURL == "")
		{
			WriteReport_Alert ("BIMUIURL not defined in " + iniPath +"!");
			return;
		}
	}

	dlg = gcnew BrowserForm();
	dlg->myObj = gcnew MyObj();
	dlg->myObj->wb = dlg;
	dlg->getWebBrowser()->ObjectForScripting = dlg->myObj; //IE	
	//dlg->browserCallback = this;  
	System::String^ userName = System::Security::Principal::WindowsIdentity::GetCurrent()->Name;
	dlg->getWebBrowser()->Navigate(BIMUIURL + "?username=" + System::Uri::EscapeUriString(userName) + "&ieversion=" + System::Uri::EscapeUriString(dlg->getWebBrowser()->Version->ToString()) + "&osversion=" + System::Uri::EscapeUriString(System::Environment::OSVersion::get()->VersionString) + "&cadtool=" + System::Uri::EscapeUriString("Archicad 14") + "&ownversion=1"); //IE
	dlg->Show();
	BrowserForm::dlg = dlg;
}

void __clrcall	WriteReport (const char* format1)
{
	format1=format1;
}		// WriteReport_Alert

void __clrcall	WriteReport (const char* format1,const char* format2)
{
	format1=format1;
	format2=format2;
}		// WriteReport_Alert

void	ucscpy (unsigned short * dest, const wchar_t * src)
{
		wcscpy  ((wchar_t *)dest, src);
}

// -----------------------------------------------------------------------------
//  Retrieves a valid location for creating library part
// -----------------------------------------------------------------------------

static GSErrCode	GetLocation (IO::Location*& loc, bool useEmbeddedLibrary)
{
	API_LibrariesInfo	libInfo;
	BNZeroMemory (&libInfo, sizeof (API_LibrariesInfo));
	loc = NULL;

	GSErrCode err = NoError;

	if (useEmbeddedLibrary) {
		// get embedded library location
		if (ACAPI_Environment (APIEnv_GetLibrariesID, &libInfo, NULL) == NoError) {
			try {
				loc = new IO::Location ((*libInfo.locations)[libInfo.embeddedLibraryIndex]);
			} catch (std::bad_alloc&) {
				return APIERR_MEMFULL;
			}
			for (Int32 ii = 0; ii < libInfo.nLib; ii++) {
				(*libInfo.locations)[ii].~Location ();
			}
			BMKillHandle (reinterpret_cast<GSHandle *> (&libInfo.locations));
			if (loc != NULL) {
				IO::Location ownFolderLoc (*loc);
				ownFolderLoc.AppendToLocal ("National Object Library");
				err = IO::fileSystem.CreateFolder (ownFolderLoc);
				if (err == NoError || err == IO::Folder::TargetExists)
					loc->AppendToLocal ("National Object Library");
			}
		}
	} else {
		// register an own folder and create in it the library part
		if (ACAPI_Environment (APIEnv_GetLibrariesID, &libInfo, NULL) == NoError) {
			IO::Location folderLoc;
			API_SpecFolderID specID = API_UserDocumentsFolderID;
			ACAPI_Environment (APIEnv_GetSpecFolderID, &specID, &folderLoc);
			folderLoc.AppendToLocal ("National Object Library");
			IO::Folder destFolder (folderLoc, IO::Folder::Create);
			if (destFolder.GetStatus () != NoError || !destFolder.IsWriteable ())
				return APIERR_GENERAL;

			loc = new IO::Location (folderLoc);

			for (Int32 ii = 0; ii < libInfo.nLib; ii++) {
				if (folderLoc == (*libInfo.locations)[ii])
					return NoError;
			}

			BMhSetSize (reinterpret_cast<GSHandle>(libInfo.locations), (libInfo.nLib + 1) * sizeof (IO::Location));
			if (BMError () != NoError)
				return APIERR_MEMFULL;

			IO::Location	*pLoc = *libInfo.locations + libInfo.nLib;
			try {
				new (pLoc) IO::Location (folderLoc);
			} catch (std::bad_alloc&) {
				DBBREAK_STR ("Not enough memory");
				return APIERR_MEMFULL;
			}
			libInfo.nLib++;

			if (ACAPI_Environment (APIEnv_SetLibrariesID, &libInfo, NULL) == NoError) {
				for (Int32 ii = 0; ii < libInfo.nLib; ii++)
					(*libInfo.locations)[ii].~Location ();
				BMKillHandle (reinterpret_cast<GSHandle *> (&libInfo.locations));
			}
		}
	}

	return NoError;
}


// =============================================================================
//
// Library Part functions
//
// =============================================================================

// -----------------------------------------------------------------------------
//  Creates a simple Library Part
// -----------------------------------------------------------------------------

static void Do_CreateLibraryPart (char* libraryName, char* script_3d, char* subtype, char* A, char* B, char* ZZYZX)
{
	GSErrCode err = NoError;

	API_LibPart libPart;
	BNZeroMemory (&libPart, sizeof (API_LibPart));
	libPart.typeID = APILib_ObjectID;
	libPart.isTemplate = false;
	libPart.isPlaceable = true;
	CHCopyC (subtype, libPart.parentUnID);	// Model Element subtype

	GS::snuprintf (libPart.docu_UName, sizeof (libPart.docu_UName) / sizeof (GS::uchar_t), libraryName);

	err = GetLocation (libPart.location, true);
	if (err != NoError) {
		WriteReport_Alert ("Library Part creation failed");
		return;
	}

	ACAPI_Environment (APIEnv_OverwriteLibPartID, (void *) (Int32) true, NULL);
	err = ACAPI_LibPart_Create (&libPart);
	ACAPI_Environment (APIEnv_OverwriteLibPartID, (void *) (Int32) false, NULL);

	if (err == NoError) {
		char* buffer;

		API_LibPartSection section;

		// Comment script section
		BNZeroMemory (&section, sizeof (API_LibPartSection));
		section.sectType = API_SectComText;
		ACAPI_LibPart_NewSection (&section);
		buffer = "Imported from National Object Library";		
		ACAPI_LibPart_WriteSection (Strlen32 (buffer), buffer);
		ACAPI_LibPart_EndSection ();

		// Master script section
		BNZeroMemory (&section, sizeof (API_LibPartSection));
		section.sectType = API_Sect1DScript;
		ACAPI_LibPart_NewSection (&section);
		buffer = "";
		ACAPI_LibPart_WriteSection (Strlen32 (buffer), buffer);
		ACAPI_LibPart_EndSection ();

		// 3D script section
		BNZeroMemory (&section, sizeof (API_LibPartSection));
		section.sectType = API_Sect3DScript;
		ACAPI_LibPart_NewSection (&section);
		buffer = script_3d;
		ACAPI_LibPart_WriteSection (Strlen32 (buffer), buffer);
		ACAPI_LibPart_EndSection ();

		// 2D script section
		BNZeroMemory (&section, sizeof (API_LibPartSection));
		section.sectType = API_Sect2DScript;
		ACAPI_LibPart_NewSection (&section);
		buffer = "PROJECT2 4, 270, 2\r\n";
		ACAPI_LibPart_WriteSection (Strlen32 (buffer), buffer);
		ACAPI_LibPart_EndSection ();

		// Parameter script section
		/*BNZeroMemory (&section, sizeof (API_LibPartSection));
		section.sectType = API_SectVLScript;
		ACAPI_LibPart_NewSection (&section);
		buffer = "VALUES \"zzyzx\" RANGE [6,]\r\n";
		ACAPI_LibPart_WriteSection (Strlen32 (buffer), buffer);
		ACAPI_LibPart_EndSection ();*/
		
		if (ZZYZX!=NULL && strlen(ZZYZX)>=1)
		{
		double zz = atof(ZZYZX);
		// Parameters section
		BNZeroMemory (&section, sizeof (API_LibPartSection));
		section.sectType = API_SectParamDef;

		API_AddParType** addPars = reinterpret_cast<API_AddParType**>(BMAllocateHandle (sizeof (API_AddParType), ALLOCATE_CLEAR, 0));
		if (addPars != NULL) {
			API_AddParType* pAddPar = (*addPars);
			pAddPar->typeID = APIParT_Mater;
			pAddPar->typeMod = 0;
			BIMTools::CHTruncate ("zzyzx", pAddPar->name, sizeof (pAddPar->name));
			/*GS::*/ucscpy (pAddPar->uDescname, L"Z Dimension (added by NOL)");
			pAddPar->value.real = zz;

			double aa = 1.0;
			double bb = 1.0;
			if (A!=NULL && strlen(A)>=1)
				aa = atof(A);
			if (B!=NULL && strlen(B)>=1)
				bb = atof(B);
			GSHandle sectionHdl = NULL;
			ACAPI_LibPart_GetSect_ParamDef (&libPart, addPars, &aa, &bb, NULL, &sectionHdl);

			API_LibPartDetails details;
			BNZeroMemory (&details, sizeof (API_LibPartDetails));
			details.object.autoHotspot = false;
			ACAPI_LibPart_SetDetails_ParamDef (&libPart, sectionHdl, &details);

			ACAPI_LibPart_AddSection (&section, sectionHdl, NULL);

			BMKillHandle (reinterpret_cast<GSHandle*>(&addPars));
			BMKillHandle (&sectionHdl);
		} else {
			err = APIERR_MEMFULL;
		}
		}
		// Save the constructed library part
		if (err == NoError)
			err = ACAPI_LibPart_Save (&libPart);

		if (libPart.location != NULL) {
			GS::UniString p;
			libPart.location->ToPath(&p);	
			strcpy(lastWrittenFamilyFileName , static_cast<const char*> (p.ToCStr ()));
			delete libPart.location;
			libPart.location = NULL;
		}
	}

	if (err == NoError)
		WriteReport ("Library Part \"%s\" created", static_cast<const char*> (GS::UniString (libPart.docu_UName).ToCStr ()));
	else
		WriteReport_Alert ("Library Part creation failed");

	return;
}		// Do_CreateLibraryPart


	
	
ObjectLibraryResponse^ importJson(System::String^ json) {
    System::IO::File::WriteAllText(NOLClient+"debug\\importPSets.json", json);
	ObjectLibraryResponse^ fooInput;
	System::Web::Script::Serialization::JavaScriptSerializer^ ser=getSerializer();

	if (json==nullptr) return nullptr;
	try { 
		fooInput = ser->Deserialize<ObjectLibraryResponse^>(json);
	}
	catch (System::Exception^ e) {
		WriteReport_Alert ("Could not deserialize JSON message from server! \n"+e->ToString());
		return nullptr;
	} 
	catch (const GS::Exception& ) {
		WriteReport_Alert ("GS::Exception ");
		//WriteReport_Alert (x.GetMessage());
		return nullptr;
	} 
	catch (...) {
		return nullptr;
	}
	if (fooInput->proprietaryContent != nullptr) 
	{	
		IO::Location* loc;
		GSErrCode err = NoError;
		err = GetLocation (loc, true);
		if (err != NoError) {
			WriteReport_Alert ("Library Part creation failed");
		} else {
			//get the path
			IO::Path* path = new IO::Path();
			loc->ToPath(path);
			System::String^ nolLibraryParts = gcnew System::String(*path)+"\\";
			delete path;
			// write gsm file
			array<System::Byte>^ content = System::Convert::FromBase64String(fooInput->proprietaryContent);
			System::String^ gsmFile = nolLibraryParts+fooInput->productLineName+".gsm";
			System::IO::File::WriteAllText(NOLClient+"debug\\NOLLibraryPartLocation.txt", gsmFile);
			System::IO::File::WriteAllBytes(gsmFile, content);
			//register gsm file
			char* c_gsmFile = (char*)(void*)Marshal::StringToHGlobalAnsi(gsmFile);	
			IO::Location    fileLoc (c_gsmFile);
			API_LibPart      libPart;
			BNZeroMemory (&libPart, sizeof (API_LibPart));
			libPart.typeID   = APILib_ObjectID;
			libPart.location = &fileLoc;
			err = ACAPI_LibPart_Register (&libPart);
			if (err != NoError) {
				WriteReport_Alert (gcnew System::String("") + "ACAPI_LibPart_Register failed"+err);
			}
			System::Runtime::InteropServices::Marshal::FreeHGlobal(System::IntPtr(c_gsmFile));	
		}
		if (loc != NULL) {
			delete loc;
			loc = NULL;
		}
	} else
	if (fooInput->libraryPart != nullptr) 
	{
		char* subtype;
		if (fooInput->productLineName->Contains("Window"))
			subtype = "{4ABD0A6E-634B-4931-B3AA-9BEE01F35CDF}-{396FA9C5-33C0-454D-B283-0DE1E26225DD}";
		else
		if (fooInput->productLineName->Contains("Door"))
			subtype = "{11E85B84-8DD1-491B-A2FE-337454A91545}-{F1FE6954-A55B-4C44-A5F7-D11AEF481CA5}";
		else
		if (fooInput->productLineName->Contains("Light") || fooInput->productLineName->Contains("Lamp") || fooInput->productLineName->Contains("Pendant"))
			subtype = "{51A838E5-0F40-4F6D-A658-CF2845581749}-{40441ED6-9512-4059-9E08-1AA469CCEE44}";
		else
		if (fooInput->productLineName->Contains("Stair"))
			subtype = "{57B7C584-5C0D-11D6-A0D8-036F034B6792}-{C66DDA1D-B4FC-47BE-B18F-2337D8447CE0}";
		else
		if (fooInput->productLineName->Contains("Wall"))
			subtype = "{0F059DC2-6053-11D7-9084-000393ABEA8E}-{1BFB4337-7924-49B6-895C-4B71AFEE585C}";
		else
		if (fooInput->productLineName->Contains("Roof"))
			subtype = "{4E5B3C37-FC62-45CC-A81D-6C48E85111AB}-{709F9AB1-C110-4763-BB01-607720073F1A}";
		else
			subtype = "{103E8D2C-8230-42E1-9597-46F84CCE28C0}-{3E98AA4D-A5AC-4ABA-95CF-4CA9D99FFD0A}";

		char* libraryName = (char*)(void*)Marshal::StringToHGlobalAnsi(fooInput->productLineName);	
		System::String^ _script_3d = fooInput->libraryPart->script_3d->Replace("'","\"");
		char* script_3d = (char*)(void*)Marshal::StringToHGlobalAnsi(_script_3d);	
		char* A = (char*)(void*)Marshal::StringToHGlobalAnsi(fooInput->libraryPart->A);	
		char* B = (char*)(void*)Marshal::StringToHGlobalAnsi(fooInput->libraryPart->B);	
		char* ZZYZX = (char*)(void*)Marshal::StringToHGlobalAnsi(fooInput->libraryPart->ZZYZX);	
        System::IO::File::WriteAllText(NOLClient+"debug\\script_3d_at_client.gdl", _script_3d);
		System::IO::File::WriteAllText(NOLClient+"debug\\libraryPart.txt", "before create "+fooInput->productLineName);
		try {
			Do_CreateLibraryPart(libraryName,script_3d,subtype,A,B,ZZYZX);
		}
		catch (...) {
			WriteReport_Alert ("Do_CreateLibraryPart failed! ");
			return nullptr;
		} 
		System::Runtime::InteropServices::Marshal::FreeHGlobal(System::IntPtr(libraryName));	
		System::Runtime::InteropServices::Marshal::FreeHGlobal(System::IntPtr(script_3d));	
		System::Runtime::InteropServices::Marshal::FreeHGlobal(System::IntPtr(A));		
		System::Runtime::InteropServices::Marshal::FreeHGlobal(System::IntPtr(B));		
		System::Runtime::InteropServices::Marshal::FreeHGlobal(System::IntPtr(ZZYZX));	
		System::IO::File::WriteAllText(NOLClient+"debug\\libraryPart.txt", "after create "+fooInput->productLineName);
		//WriteReport_Alert ("Created lib!");
		return nullptr;
	}
	return fooInput;
}
	

static void		Do_Save_IfcFile (const char* path)
{
	API_FileSavePars	fsp;
	API_SavePars_Ifc	pars_ifc;
	GSErrCode			err;

	BNZeroMemory (&fsp, sizeof (API_FileSavePars));
	fsp.fileTypeID = APIFType_IfcFile;
	fsp.file = new IO::Location (path);

	BNZeroMemory (&pars_ifc, sizeof (pars_ifc));
	pars_ifc.subType = APIIfc_2x3;

	err = ACAPI_Automate (APIDo_SaveID, &fsp, &pars_ifc);
	if (err != NoError) {
		WriteReport_Alert (gcnew System::String("") + "Error in APIDo_SaveID (Ifc): " + err);
	}

	delete fsp.file;

	return;
}		// Do_Save_IfcFile

	
System::String^ getAllProperties(System::String^ flags) {

	bool exportIfc = flags->Contains("exportIfc");

	int totalElements = 0;

	ObjectLibraryResponse^ allProps = gcnew ObjectLibraryResponse();

	API_ElemTypeID		typeID;
	UInt32				longtype;
	API_Elem_Head		elemHead;
	API_ElementUserData	userData;
	Int32				nElem, i;
	GSErrCode			err = NoError;
	char				dataStr [32000];
	char				guidStr [100];

	for (longtype = (Int32) API_FirstElemType; longtype <= (Int32) API_LastElemType; longtype++) {
		typeID = (API_ElemTypeID) longtype;
		err = ACAPI_Element_GetNum (typeID, &nElem);
		if (err != NoError) {
			continue;
		}

		BNZeroMemory (&elemHead, sizeof (API_Elem_Head));
		BNZeroMemory (&userData, sizeof (API_ElementUserData));

		for (i = 1; i <= nElem; i++) {
			if (ACAPI_Element_Filter_Index (typeID, i, 0)) {	// filter to existing elements
				totalElements++;
				elemHead.typeID = typeID;
				elemHead.index = i;
				BNZeroMemory (&userData, sizeof (API_ElementUserData));
				err = ACAPI_Element_GetUserData (&elemHead, &userData);
				if (userData.dataHdl!=0) {
					BIMTools::CHTruncate (*userData.dataHdl, dataStr, BMGetHandleSize (userData.dataHdl));
					BMKillHandle (&userData.dataHdl);
					err = ACAPI_Element_GetHeader (&elemHead); 
					if (err == NoError) {								
						APIGuid2GSGuid(elemHead.guid).ConvertToString(guidStr);
						System::String^ jsonInput= gcnew System::String(dataStr);	
						System::Web::Script::Serialization::JavaScriptSerializer^ ser=getSerializer();
						if (jsonInput!="")
						try { 
							ObjectLibraryResponse^ fooInput = ser->Deserialize<ObjectLibraryResponse^>(jsonInput);
							allProps->productLineProperties->Add(gcnew ProductLine("#GUID",gcnew System::String(guidStr)));
							allProps->productLineProperties->AddRange(fooInput->productLineProperties);
						}
						catch (System::Exception^ e) {
							WriteReport_Alert ("Could not deserialize JSON message! \n"+e->ToString());
						}
					}
				}
			}
		}
	}
	allProps->productLineProperties->Add(gcnew ProductLine("#TotalElements",gcnew System::String("")+totalElements));

	if (exportIfc) {
		System::String^ path = NOLClient + "cache\\ifcexport.ifc";				
		char* str = (char*)(void*)Marshal::StringToHGlobalAnsi(path);	
		Do_Save_IfcFile(str);
		Marshal::FreeHGlobal(System::IntPtr(str));	
		allProps->ifcContent = System::IO::File::ReadAllText(path);
	}
	
	System::String^ result;
	try { 
		System::Web::Script::Serialization::JavaScriptSerializer^ ser=getSerializer();				
		result = ser->Serialize(allProps);		
	} catch (...) {
		WriteReport_Alert ("Could not serialize to JSON message! \n");
		result = "UNDEFINED";
	} 
	System::IO::File::WriteAllText(NOLClient+"debug\\getAllProperties.json", result);
	return result;
}
	
SingletonBrowserCallback::SingletonBrowserCallback() {
}

void createBackup(API_Element &element, ObjectLibraryResponse ^backup)
{
	if (backup != nullptr)
	{
		System::String ^string_data = getSerializer()->Serialize(backup);	
		setUserData(element, string_data);
	}
}

void SingletonBrowserCallback::importPSets(System::String^ json) {
	ObjectLibraryResponse^ fooInput = importJson(json);
	if (fooInput==nullptr) return;

	API_SelectionInfo 	selectionInfo;
	API_Neig			**selNeigs = NULL;
	API_Element			element;  
	API_ElemTypeID		typeID;
	GSErrCode			err;

	int notFound = 0;
    int receivedElements = 0;        
	ObjectLibraryResponse ^backup = nullptr;
	for each (ProductLine ^line in fooInput->productLineProperties)
	{
		if (line->name->Equals("#GUID"))
		{
            createBackup(element, backup);
			BNZeroMemory (&element, sizeof (API_Element));
			char* str = (char*)(void*)Marshal::StringToHGlobalAnsi(line->value);		
			element.header.guid  = APIGuidFromString(str);
			System::Runtime::InteropServices::Marshal::FreeHGlobal(System::IntPtr(str));
			err = ACAPI_Element_Get (&element);   
			if (err == NoError) {
				backup = gcnew ObjectLibraryResponse();
            } else
			{
                notFound++;
				backup = nullptr;
			}
			receivedElements++;
			continue;
		}
		if (backup!=nullptr)
			backup->productLineProperties->Add(gcnew ProductLine(line->name, line->value));
	}
    createBackup(element, backup);
	if (receivedElements >= 1)
	{
		System::String ^msg = (receivedElements - notFound) + " element(s) have been updated.\n";
		if (notFound >= 1)
			msg += notFound + " GUIDs could not be found in the CAD model.\n";
		WriteReport_Alert (msg);
		return;
	}

	// ------- Check selection -------
	err = ACAPI_Selection_Get (&selectionInfo, &selNeigs, false);
	if (err != NoError) {
		return;
	}

	try
	{

		for (Int32 i = 0; i < selectionInfo.sel_nElem; i++) {
			typeID = Neig_To_ElemID ((*selNeigs)[i].neigID);
			if (typeID != API_ZombieElemID) {	
				BNZeroMemory (&element, sizeof (API_Element));;
				element.header.guid  = (*selNeigs)[i].guid;
				err = ACAPI_Element_Get (&element);   
				if (err == NoError) {
					try { 
						setUserData(element, json);
					}
					catch (System::Exception^ ex) {
						System::String ^message = ex->Message + "\n" + ex->StackTrace;
						System::IO::File::WriteAllText(NOLClient + "debug\\ErrorMessageProp.txt", message);
						WriteReport_Alert ("Could not deserialize JSON message! \n"+ex->ToString());
					}
				}
			}
		}
	}
	catch (System::Exception ^ex)
	{
		System::String ^message = ex->Message + "\n" + ex->StackTrace;
		System::IO::File::WriteAllText(NOLClient + "debug\\ErrorMessage.txt", message);
	}
}


	
System::String^ adjustBlobForNOLServer(System::String^ jsonInput, int elementType) {
	try {

		System::String^ objectType = "UnknownIfcType";
		if (elementType==API_WallID)
			objectType = "Wall";
		if (elementType==API_ColumnID)
			objectType = "Column";
		if (elementType==API_BeamID)
			objectType = "Beam";
		if (elementType==API_WindowID)
			objectType = "Window";
		if (elementType==API_DoorID)
			objectType = "Door";
		if (elementType==API_ObjectID)
			objectType = "FlowTerminal";
		if (elementType==API_LampID)
			objectType = "Lamp";
		if (elementType==API_SlabID)
			objectType = "Slab";
		if (elementType==API_RoofID)
			objectType = "Roof";
		if (elementType==API_MeshID)
			objectType = "Mesh";
		if (elementType==API_ZoneID)
			objectType = "Space";
		if (elementType==API_CurtainWallID)
			objectType = "CurtainWall";
		if (elementType==API_Extended_Stair)
			objectType = "Stair";

		if (elementType==API_ObjectID) {
			System::IO::File::WriteAllText(NOLClient + "debug\\NotResolved_API_ObjectID.json", jsonInput);
		}

		ObjectLibraryResponse^ fooInput = gcnew ObjectLibraryResponse();	
		System::Web::Script::Serialization::JavaScriptSerializer^ ser=getSerializer();
		if (jsonInput!="")
		try { 
			fooInput = ser->Deserialize<ObjectLibraryResponse^>(jsonInput);
		}
		catch (System::Exception^ e) {
			WriteReport_Alert ("Could not deserialize JSON message! \n"+e->ToString());
		}
		fooInput->productLineType = objectType;
		System::String^ result;
		try { 
			result = ser->Serialize(fooInput);		
		} catch (...) {
			WriteReport_Alert ("Could not serialize to JSON message! \n");
			result = objectType;
		} 
		return result;

	}
	catch (System::Exception^ ex) {
        System::String^ message = ex->Message + "\n" + ex->StackTrace;
        System::IO::File::WriteAllText(NOLClient + "debug\\ErrorMessage.txt", message);
        throw ex;
	} 
}

System::String^ SingletonBrowserCallback::getCurrentProperties(System::String^ flags) {
	bool fromAllObjects = flags->Contains("fromAllObjects");
	bool exportProprietary = flags->Contains("exportProprietary");
	if (fromAllObjects) {
		return getAllProperties(flags);
	}
	
	System::String^ result = "TYPE_NOT_SET";

	if (exportProprietary) {
		ObjectLibraryResponse^ fooInput = gcnew ObjectLibraryResponse();
		array<System::Byte>^ contents = System::IO::File::ReadAllBytes(gcnew System::String(lastWrittenFamilyFileName));
		fooInput->proprietaryContent = System::Convert::ToBase64String(contents);
		fooInput->productLineName = System::IO::Path::GetFileName(gcnew System::String(lastWrittenFamilyFileName));
		System::Web::Script::Serialization::JavaScriptSerializer^ ser=getSerializer();
		try { 
			result = ser->Serialize(fooInput);		
		} catch (...) {
			WriteReport_Alert ("Could not serialize to JSON message! \n");
		} 
	}

	API_ElementUserData	userData;
	char				dataStr [32000];
	
	API_SelectionInfo 	selectionInfo;
	API_Neig			**selNeigs = NULL;	
	API_Element			element;  
	API_ElemTypeID		typeID;
	GSErrCode			err;

	// ------- Check selection -------
	err = ACAPI_Selection_Get (&selectionInfo, &selNeigs, false);
	if (err != NoError || exportProprietary) {
	} else
	try
	{

		for (Int32 i = 0; i < selectionInfo.sel_nElem; i++) {
			typeID = Neig_To_ElemID ((*selNeigs)[i].neigID);
			if (typeID != API_ZombieElemID) {
				BNZeroMemory (&element, sizeof (API_Element));;
				element.header.guid  = (*selNeigs)[i].guid;
				err = ACAPI_Element_Get (&element);   
				if (err == NoError) {
					BNZeroMemory (&userData, sizeof (API_ElementUserData));
					err = ACAPI_Element_GetUserData (&element.header, &userData);
					if (userData.dataHdl!=0) {		
						BIMTools::CHTruncate (*userData.dataHdl, dataStr, BMGetHandleSize (userData.dataHdl));
						BMKillHandle (&userData.dataHdl);
						System::String^ jsonInput= gcnew System::String(dataStr);	
						if (jsonInput!="")
						try { 
							result = adjustBlobForNOLServer(jsonInput,typeID);
							break;
						}
						catch (System::Exception^ ex) {
							System::String ^message = ex->Message + "\n" + ex->StackTrace;
							System::IO::File::WriteAllText(NOLClient + "debug\\ErrorMessageProp.txt", message);
							WriteReport_Alert ("Could not deserialize JSON message! \n"+ex->ToString());
						}
					}
					result = adjustBlobForNOLServer("",typeID);
				}	
			}
		}
	}
	catch (System::Exception ^ex)
	{
		System::String ^message = ex->Message + "\n" + ex->StackTrace;
		System::IO::File::WriteAllText(NOLClient + "debug\\ErrorMessage.txt", message);
	}

    System::IO::File::WriteAllText(NOLClient+"debug\\getCurrentProperties.json", result);
	return result;
}

}