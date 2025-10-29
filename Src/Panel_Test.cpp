// *****************************************************************************
// Source code for the Panel Test Add-On
// API Development Kit 16; Mac/Win
//
// Namespaces:			Contact person:
//	PanelTest
//
// [SG compatible] - Yes
// *****************************************************************************

// --- Includes ----------------------------------------------------------------

#include "APIEnvir.h"
#include "ACAPinc.h"
#include "APIdefs.h"

#include "Panel_Test_Resource.h"
#include "Panels.hpp"

#include "DGModule.hpp"
#include "MDIDs_APICD.h"

#include "ObjectInspector.h"

// -----------------------------------------------------------------------------
//
// Global variables and definitions
//
// -----------------------------------------------------------------------------

using namespace PanelTest;
using namespace Panel_Test;

using namespace System::Runtime::InteropServices;

TestSettingsPanel*	settingsPanel = NULL;

enum {
	SettingsPanelRefCon					= 1,
	AttributePanelRefCon				= 2,
	InfoBoxPanelRefCon					= 3,

	SettingsPanelRegistered				= 1 << SettingsPanelRefCon,
	AttributePanelRegistered			= 1 << AttributePanelRefCon,
	InfoBoxPanelRegistered				= 1 << InfoBoxPanelRefCon
};

int	registrationSuccess = 0;

const API_ElemTypeID elementTypes[] = {API_WallID,API_ColumnID,API_BeamID,API_WindowID,API_DoorID,API_ObjectID,API_LampID,API_SlabID,API_RoofID,API_MeshID,API_ZoneID,API_CurtainWallID};


// -----------------------------------------------------------------------------
// Create tabpage callback function
// -----------------------------------------------------------------------------

static	GSErrCode	__ACENV_CALL	CreatePageCallback (Int32 refCon, const void* tabControl, void* data, void** tabPage)
{
	bool success = false;
	const DG::TabControl*	control = reinterpret_cast<const DG::TabControl*>(tabControl);
	DG::TabPage**			page = reinterpret_cast<DG::TabPage**>(tabPage);

	if (settingsPanel != NULL) {
		settingsPanel->elementType = refCon;
		success = settingsPanel->CreatePage (*control, reinterpret_cast<TBUI::IAPIToolUIData*>(data), page);
	}
									
	if (!success)		
		WriteReport_Alert ("Not Registered12 "+refCon);

	return (success ? NoError : (GSErrCode) APIERR_GENERAL);
}


// -----------------------------------------------------------------------------
// Destroy tabpage callback function
// -----------------------------------------------------------------------------

static	GSErrCode	__ACENV_CALL	DestroyPageCallback (Int32 refCon, void* /*tabPage*/)
{
	refCon =  refCon; //supress warning
										if (settingsPanel != NULL)
											settingsPanel->DestroyPage ();
	return NoError;
}


// -----------------------------------------------------------------------------
//
// Required functions
//
// -----------------------------------------------------------------------------

// -----------------------------------------------------------------------------
// Dependency definitions
// -----------------------------------------------------------------------------

API_AddonType	__ACENV_CALL	CheckEnvironment (API_EnvirParams* envir)
{
	if (envir->serverInfo.serverApplication != APIAppl_ArchiCADID)
		return APIAddon_DontRegister;

	GSResModule saveResModule = ACAPI_UseOwnResModule ();
	ACAPI_Resource_GetLocStr (envir->addOnInfo.name, 32000, 1);
	ACAPI_Resource_GetLocStr (envir->addOnInfo.description, 32000, 2);
	ACAPI_ResetResModule (saveResModule);

	return APIAddon_Preload;
}


// -----------------------------------------------------------------------------
// Interface definitions
// -----------------------------------------------------------------------------

GSErrCode	__ACENV_CALL	RegisterInterface (void)
{
	GSErrCode err = NoError;

	GSResModule saveResModule = ACAPI_UseOwnResModule ();

	// ------ Custom Rolldown Panel into the Wall Settings dialog
	for (int i=0; i<sizeof(elementTypes)/sizeof(API_ElemTypeID); i++)
	{
		err = ACAPI_Register_SettingsPanel (elementTypes[i], elementTypes[i], APIVarId_Generic, IDS_SETTINGSPAGE_ICON, IDS_SETTINGSPAGE_NAME, SettingsPageId, DG_DLG_VGROW, true);
		if (err != NoError) {
			WriteReport_Alert ("Panel_Test add-on: Cannot register element settings panel "+err);
		}
	}	
	err = ACAPI_Register_SettingsPanel (API_Extended_Stair, API_ObjectID, APIVarId_SymbStair, IDS_SETTINGSPAGE_ICON, IDS_SETTINGSPAGE_NAME, SettingsPageId, DG_DLG_VGROW, true);
	if (err != NoError) {
		WriteReport_Alert ("Panel_Test add-on: Cannot register API_Extended_Stairs settings panel "+err);
	}

	ACAPI_ResetResModule (saveResModule);

	return NoError;
}


// -----------------------------------------------------------------------------
// ElementEventHandlerProc
//
//  select the linked elements
// -----------------------------------------------------------------------------
static GSErrCode __ACENV_CALL	SelectionChangeHandlerProc (const API_Neig    *selElemNeig)
{

    if (selElemNeig->neigID != APINeig_None) {
		if (ObjectInspector::objectInspector != nullptr)
		{
			ObjectInspector::objectInspector->updateObjectPropertiesPage();
		}
    }

    return NoError;
}


// ============================================================================
// Install Notification Handlers
//
//
// ============================================================================
void	Do_SelectionMonitor (bool switchOn)
{
	if (switchOn)
		ACAPI_Notify_CatchSelectionChange (SelectionChangeHandlerProc);
	else
		ACAPI_Notify_CatchSelectionChange (NULL);

	return;
}		/* Do_SelectionMonitor */


HHOOK kbdHook; 

LRESULT CALLBACK KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) 
{ 
 
    if (nCode < 0)  // do not process message 
        return CallNextHookEx(kbdHook, nCode, wParam, lParam); 

	if (ObjectInspector::objectInspector == ObjectInspector::objectInspector->ActiveForm || BrowserForm::dlg == ObjectInspector::objectInspector->ActiveForm) {
		int wmKey = lParam & 0x80000000 ? WM_KEYUP : WM_KEYDOWN;
		SendMessage(GetFocus(), wmKey, wParam, lParam);

		if (wmKey == WM_KEYDOWN) {

			BYTE keyState[256];
			WCHAR buffer[16];

			GetKeyboardState((PBYTE)&keyState);
			ToUnicode((UINT) wParam, (((UINT)lParam)  >> 16) & 255 , (PBYTE)&keyState, (LPWSTR)&buffer, sizeof(buffer) / 2, 0);
			for (int i=0; i<sizeof(buffer) / 2; i++) {
				WCHAR ch = buffer[i];
				if (ch==0) break;
				SendMessage(GetFocus(), WM_CHAR, ch, lParam);
			}
		}
		return 1;
	}
    
    return CallNextHookEx(kbdHook, nCode, wParam, lParam); 
}

// -----------------------------------------------------------------------------
// Called after the Add-On has been loaded into memory
// -----------------------------------------------------------------------------

GSErrCode	__ACENV_CALL Initialize	(void)
{
	GSErrCode err = NoError;

	// ------ Custom Rolldown Panel into the Wall Settings dialog
	try {
		settingsPanel = new TestSettingsPanel (SettingsPanelRefCon);
	}
	catch (...) {
		WriteReport_Alert ("Panel_Test add-on: settingsPanel construction failed\n");
		settingsPanel = NULL;
	}

	if (settingsPanel != NULL) 
	for (int i=0; i<sizeof(elementTypes)/sizeof(API_ElemTypeID); i++) 
	{
		err = ACAPI_Install_PanelHandler (elementTypes[i], CreatePageCallback, DestroyPageCallback);
		if (err != NoError) {
			WriteReport_Alert ("Panel_Test add-on: Element settings panel handler initialization failed on "+i);
		}
	}
	err = ACAPI_Install_PanelHandler (API_Extended_Stair, CreatePageCallback, DestroyPageCallback);
	if (err != NoError) {
		WriteReport_Alert ("Panel_Test add-on: Element API_Extended_Stair settings panel handler initialization failed");
	}

	//IO::Location helpLoc;
	//API_SpecFolderID specID = API_HelpFolderID;
	//ACAPI_Environment (APIEnv_GetSpecFolderID, &specID, (void*) &helpLoc);
	//DG::RegisterAdditionalHelpLocation (MDID_APICD, MDID_APICD_PanelTest, helpLoc);

	
	if (ObjectInspector::objectInspector == nullptr || ObjectInspector::objectInspector->IsDisposed)
	{
		ObjectInspector::objectInspector = gcnew ObjectInspector();
		System::Windows::Forms::IWin32Window ^archicad_window = gcnew JtWindowHandle(*gcnew System::IntPtr(ACAPI_GetMainWindow ()));
		ObjectInspector::objectInspector->Show(archicad_window);
		kbdHook = SetWindowsHookEx(WH_KEYBOARD, KeyboardProc, (HINSTANCE) NULL, GetCurrentThreadId());
	}

	Do_SelectionMonitor (true);

	return NoError;
}


// -----------------------------------------------------------------------------
// Called when the Add-On is going to be unloaded
// -----------------------------------------------------------------------------

GSErrCode	__ACENV_CALL FreeData	(void)
{
	Do_SelectionMonitor (false);

	if (settingsPanel != NULL)
		delete settingsPanel;

	//DG::UnregisterAdditionalHelpLocation (MDID_APICD, MDID_APICD_PanelTest);

	return NoError;
}
