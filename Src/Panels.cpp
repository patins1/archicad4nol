// *****************************************************************************
// Source code for the Panel Test Add-On
// API Development Kit 14; Mac/Win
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
#include "BrowserForm.h"
#include "NOLUtil.h"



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





using namespace System::Runtime::InteropServices;
using namespace System::Collections::Generic;
using namespace Panel_Test;
//http://archicad-talk.graphisoft.com/viewtopic.php?t=29105&highlight=button

namespace PanelTest {

// --- Class definitions -------------------------------------------------------

// --- TestSettingsPage --------------------------------------------------------

// -----------------------------------------------------------------------------
// Write formatted info into the report window
// Give an alert also (with the same content)
// -----------------------------------------------------------------------------

void __clrcall	WriteReport (const char* format1)
{
	format1=format1;
}		// WriteReport_Alert

void __clrcall	WriteReport (const char* format1,const char* format2)
{
	format1=format1;
	format2=format2;
}		// WriteReport_Alert

void	CopyPairs (char* text, char* to)
{
		strcpy  (to, text);
}

static void	sprintf (char* to, char* text)
{
		strcpy  (to, text);
}

TestSettingsPage::TestSettingsPage (const DG::TabControl& tabControl, TBUI::IAPIToolUIData* puiData):
	DG::TabPage (tabControl, 1, SettingsPageId),
	theList(GetReference (),1),
	btnEdit(GetReference (),2),
	uiData (puiData)
{	
   //DG::IconButton *btCreate = new DG::IconButton( *this, DG::Rect( DG::Point(1,1),30,26) );
   //btCreate->SetIcon( DG::Icon( 32100 ) );
   //btnEdit.Attach( *this ); 
}


TestSettingsPage::~TestSettingsPage (void)
{
	uiData = NULL;
}


// --- TestSettingsPageObserver ------------------------------------------------

TestSettingsPageObserver::TestSettingsPageObserver (TestSettingsPage* testPage):
	tabPage (testPage)
{
	tabPage->Attach (*this);
	AttachToAllItems (*tabPage);
	tabPage->uiData->AttachObserver (this);

	BNZeroMemory (&previousElem, sizeof(API_Element));
	
	if (BrowserForm::dlg != nullptr)
		BrowserForm::dlg->browserCallback = this;  
}

TestSettingsPageObserver::~TestSettingsPageObserver (void)
{
	tabPage->Detach (*this);
	DetachFromAllItems (*tabPage);
	tabPage->uiData->DetachObserver (this);
	tabPage = NULL;

	if (BrowserForm::dlg != nullptr) {
		BrowserForm::dlg->browserCallback = singletonBrowserCallback;  
	}
}

// ... Utilitiy functions ......................................................

void	TestSettingsPageObserver::GetUserDataFromDefault (char* data)
{
	API_ElementUserData userData;
	BNZeroMemory (&userData, sizeof (API_ElementUserData));
	tabPage->uiData->GetUserData (&userData);

	// allocating area if needed
	if (userData.dataHdl == NULL) {
		userData.dataHdl = BMAllocateHandle (sizeof(WallUserData), ALLOCATE_CLEAR, 0);
		if (userData.dataHdl == NULL)
			return;			//!!! error!!!
	}

	// gets pointer
	WallUserData* sdata = reinterpret_cast<WallUserData*>(*userData.dataHdl);

	// copies from the data
	CopyPairs (sdata->name, data);

	// kill
	BMKillHandle (&userData.dataHdl);
}


void	TestSettingsPageObserver::SetUserDataToDefault (char* sdata)
{
	API_ElementUserData userData;
	BNZeroMemory (&userData, sizeof (API_ElementUserData));

	// allocating
	userData.dataHdl = BMAllocateHandle (sizeof(WallUserData), ALLOCATE_CLEAR, 0);
	if (userData.dataHdl == NULL)
		return;			//!!! error!!!

	userData.flags = APIUserDataFlag_FillWith | APIUserDataFlag_Pickup;

	// gets pointer
	WallUserData* data = reinterpret_cast<WallUserData*>(*userData.dataHdl);

	// copies to the data
	CopyPairs (sdata, data->name);

	// sets to the default
	tabPage->uiData->SetUserData (&userData);

	BMKillHandle (&userData.dataHdl);
}

void	TestSettingsPageObserver::ButtonClicked (const DG::ButtonClickEvent& ev) 
{	
	if (ev.GetSource () == &tabPage->btnEdit) {		
		showBrowser();
        BrowserForm::dlg ->browserCallback = this;  
	} else {
		WriteReport_Alert ("Clicked button \n");
	}  	
}
	
System::String^ TestSettingsPageObserver::getCurrentProperties(System::String^ flags) {
	try {
        bool fromAllObjects = flags->Contains("fromAllObjects");

		if (fromAllObjects) {
			return getAllProperties(flags);
		}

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
			objectType = gcnew System::String(previousElem.object.info);
			System::IO::File::WriteAllText(NOLClient + "debug\\Resolved_API_ObjectID.txt", objectType);
		}

		WallUserData data;
		BNZeroMemory (&data, sizeof (WallUserData));
		GetUserDataFromDefault (data.name);
		System::String^ jsonInput= gcnew System::String(data.name);	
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
        System::IO::File::WriteAllText(NOLClient+"debug\\getCurrentProperties.json", result);
		return result;

	}
	catch (System::Exception^ ex) {
        System::String^ message = ex->Message + "\n" + ex->StackTrace;
        System::IO::File::WriteAllText(NOLClient + "debug\\ErrorMessage_getCurrentProperties.txt", message);
        throw ex;
	} 
}

void TestSettingsPageObserver::importPSets(System::String^ json) {
		ObjectLibraryResponse^ fooInput = importJson(json);
		if (fooInput==nullptr) return;
		char* str = (char*)(void*)Marshal::StringToHGlobalAnsi(json);		
		SetUserDataToDefault (str);
		System::Runtime::InteropServices::Marshal::FreeHGlobal(System::IntPtr(str));
}

// ... TabPage notifications ...................................................

void	TestSettingsPageObserver::PanelOpened (const DG::PanelOpenEvent& /*ev*/)
{
	// initial values in the controls
	TBUI::APIElemDefaultFieldMask mask;
	mask.SetAll ();
	APIElementChanged (mask);

	// initial defElem
	tabPage->uiData->GetAPIElement (&previousElem);
}


void	TestSettingsPageObserver::PanelResized (const DG::PanelResizeEvent& /*ev*/)
{
}


// ... Dialog item notifications ...............................................

void	TestSettingsPageObserver::TextEditChanged (const DG::TextEditChangeEvent& ev)
{
	if (ev.GetSource () != NULL) {
		WallUserData data;
		BNZeroMemory (&data, sizeof (WallUserData));
		char buffer[sizeof (WallUserData)];
		GetTexts (buffer, sizeof(buffer));
		CopyPairs (buffer, data.name);

		SetUserDataToDefault (data.name);
	}
}

void	TestSettingsPageObserver::GetTexts (char* text, GS::Int32 size)
{
	text++;
	size++;
	//tabPage->theList.GetText (text, size, CR);
}

void	TestSettingsPageObserver::SetTexts (char* text)
{	
	while (tabPage->theList.GetItemCount()>=1)
		tabPage->theList.DeleteItem(DG::ListBox::BottomItem);
	System::String^ json = gcnew System::String(text);
	if (json=="") return;
    json = json->Replace("@xsi.type", "__type");
	try { 
		ObjectLibraryResponse^ foo = getSerializer()->Deserialize<ObjectLibraryResponse^>(json);
		for (int i=0; i<foo->productLineProperties->Count; i++) {
			System::String^ string = foo->productLineProperties[i]->name+" = "+foo->productLineProperties[i]->value;
			char* str = (char*)(void*)Marshal::StringToHGlobalAnsi(string);
			tabPage->theList.AppendItem ();
			tabPage->theList.SetTabItemText (DG::ListBox::BottomItem, 1, str);
			System::Runtime::InteropServices::Marshal::FreeHGlobal(System::IntPtr(str));			
		}
	}
	catch (System::Exception^ e) {
		tabPage->theList.AppendItem ();
		tabPage->theList.SetTabItemText (DG::ListBox::BottomItem, 1, "Exception occured when parsing the following string");
		tabPage->theList.AppendItem ();
		tabPage->theList.SetTabItemText (DG::ListBox::BottomItem, 1, text);
		tabPage->theList.AppendItem ();
		char* str = (char*)(void*)Marshal::StringToHGlobalAnsi( e->ToString());	
		tabPage->theList.SetTabItemText (DG::ListBox::BottomItem, 1, str);
		Marshal::FreeHGlobal(System::IntPtr(str));	
		WriteReport_Alert(e->ToString());
	} 
}


void	TestSettingsPageObserver::APIElementChanged (const TBUI::APIElemDefaultFieldMask& fieldMask)
{
	if (fieldMask.GetRegDataChanged ()) {
		// the regdata has changed
		WallUserData data;
		BNZeroMemory (&data, sizeof (WallUserData));
		GetUserDataFromDefault (data.name);

		SetTexts (data.name);

	}
}

// --- TestSettingsPanel -------------------------------------------------------

TestSettingsPanel::TestSettingsPanel (GS::Int32 refCon) :
	TBUI::APIToolUIPanel	(refCon),
	observer				(NULL)
{
}


TestSettingsPanel::~TestSettingsPanel	 (void)
{

}


bool	TestSettingsPanel::CreatePage (const DG::TabControl& tabControl, TBUI::IAPIToolUIData* data, DG::TabPage** tabPage)
{
	GSResModule actResModule = ACAPI_UseOwnResModule ();

	this->tabPage = new TestSettingsPage (tabControl, data);
	*tabPage = this->tabPage;

	observer = new TestSettingsPageObserver (dynamic_cast<TestSettingsPage*> (this->tabPage));
	observer->elementType = elementType;

	ACAPI_ResetResModule (actResModule);

	return true;
}


void	TestSettingsPanel::DestroyPage (void)
{
	delete observer;		// this must be first
	observer = NULL;

	delete tabPage;			// this must be after destroying the observers
	tabPage = NULL;
}


}		// namespace PanelTest
