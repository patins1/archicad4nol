// *****************************************************************************
// Header file for the Panel Test Add-On
// API Development Kit 16; Mac/Win
//
// Namespaces:			Contact person:
//	PanelTest
//
// [SG compatible] - Yes
// *****************************************************************************

#if !defined PANELS_HPP
#define PANELS_HPP

#pragma once


// --- Includes ----------------------------------------------------------------

#include "DGModule.hpp"
#include "IAPIAttrUIData.hpp"
#include "APIAttrUIPanel.hpp"
#include "IAPIToolUIData.hpp"
#include "APIToolUIPanel.hpp"
#include "BrowserForm.h"

// --- Class declarations ------------------------------------------------------

namespace PanelTest {

// --- RegData structure -------------------------------------------------------

struct WallUserData {
	char	name[32000];
};

struct NameValuePair {
	char	name[255];
	DG::TextEdit		*nameTextEdit;
};


// --- TestSettingsPage --------------------------------------------------------

class TestSettingsPage: public DG::TabPage {

friend class	TestSettingsPageObserver;

private:
	DG::SingleSelListBox theList;
	DG::Button btnEdit;

	TBUI::IAPIToolUIData* 			uiData;
public:

	 TestSettingsPage (const DG::TabControl& tabControl, TBUI::IAPIToolUIData* puiData);
	~TestSettingsPage (void);
};


// --- TestSettingsPageObserver ------------------------------------------------

class TestSettingsPageObserver:	public  DG::PanelObserver,
								public	DG::TextEditBaseObserver,
								public	DG::RealEditObserver,
								public  DG::CompoundItemObserver,
								public  DG::ButtonItemObserver,
								public  TBUI::IAPIToolUIDataObserver,
								public  IBrowserCallback
{
private:
	TestSettingsPage*	tabPage;

	API_Element			previousElem;

	void			GetUserDataFromDefault (char* data);
	void			SetUserDataToDefault (char* sdata);
protected:

	virtual void	PanelOpened (const DG::PanelOpenEvent& ev);
	virtual void	PanelResized (const DG::PanelResizeEvent& ev);
	virtual void	ButtonClicked (const DG::ButtonClickEvent& ev);

	virtual	void	APIElementChanged	(const TBUI::APIElemDefaultFieldMask& fieldMask);
	virtual void	TextEditChanged		(const DG::TextEditChangeEvent& ev);
	virtual void	GetTexts (char* text, Int32 size);
	virtual void	SetTexts (char* text);

public:
	int	elementType;

	explicit TestSettingsPageObserver (TestSettingsPage* testPage);
	~TestSettingsPageObserver (void);

	virtual GSErrCode importPSets(System::String^ psets);
	virtual System::String^ getCurrentProperties(System::String^ flags);
};

// --- Wrapper class -----------------------------------------------------------

class TestSettingsPanel	:	public TBUI::APIToolUIPanel
{
private:
	TestSettingsPageObserver*	observer;

public:
	
	int	elementType;

				 TestSettingsPanel (Int32 refCon);
	virtual		~TestSettingsPanel ();

	virtual		bool	CreatePage (const DG::TabControl& tabControl, TBUI::IAPIToolUIData* data, DG::TabPage** tabPage);
	virtual		void	DestroyPage (void);
};


} // namespace PanelTest


#endif
