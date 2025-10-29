#pragma once

// --- Includes ----------------------------------------------------------------

#include "APIEnvir.h"
#include "ACAPinc.h"
#include "APIdefs.h"

#include "CustomClass.h"
#include "NOLUtil.h"
#include "BrowserForm.h"

using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;
using namespace BIMTools;

namespace Panel_Test {	
	
	/// <summary>
	/// Summary for ObjectInspector
	///
	/// WARNING: If you change the name of this class, you will need to change the
	///          'Resource File Name' property for the managed resource compiler tool
	///          associated with all .resx files this class depends on.  Otherwise,
	///          the designers will not be able to interact properly with localized
	///          resources associated with this form.
	/// </summary>
	public ref class ObjectInspector : public System::Windows::Forms::Form
	{
	public:
		static ObjectInspector^ objectInspector;

	private: System::Windows::Forms::Button^  button1;
	public: 

		property System::Windows::Forms::PropertyGrid ^PropertyGrid
		{
			System::Windows::Forms::PropertyGrid ^get()
			{
				return propertyGrid1;
			}
		}
		CustomClass ^myProperties;


		ObjectInspector(void)
		{
			InitializeComponent();
			myProperties = gcnew CustomClass();
			PropertyGrid->SelectedObject = myProperties;
			//myProperties->Add(gcnew NOLProperty("LOD", "200", String::typeid, true, "AU", nullptr));
			//
			//TODO: Add the constructor code here
			//
		}
		
		
	public:
		
		void updateObjectPropertiesPage();
		void updateProperty(String ^name, String ^value);

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~ObjectInspector()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::PropertyGrid^  propertyGrid1;
	private: System::ComponentModel::IContainer^  components;
	protected: 

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>


#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->propertyGrid1 = (gcnew System::Windows::Forms::PropertyGrid());
			this->button1 = (gcnew System::Windows::Forms::Button());
			this->SuspendLayout();
			// 
			// propertyGrid1
			// 
			this->propertyGrid1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->propertyGrid1->Location = System::Drawing::Point(0, 0);
			this->propertyGrid1->Name = L"propertyGrid1";
            this->propertyGrid1->PropertySort = System::Windows::Forms::PropertySort::Categorized;
			this->propertyGrid1->Size = System::Drawing::Size(413, 494);
			this->propertyGrid1->TabIndex = 0;
			// 
			// button1
			// 
			this->button1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->button1->Location = System::Drawing::Point(0, 466);
			this->button1->Name = L"button1";
			this->button1->Size = System::Drawing::Size(413, 28);
			this->button1->TabIndex = 1;
			this->button1->Text = L"Consult National Object Library";
			this->button1->UseVisualStyleBackColor = true;
			this->button1->Click += gcnew System::EventHandler(this, &ObjectInspector::button1_Click);
			// 
			// ObjectInspector
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(413, 494);
			this->Controls->Add(this->button1);
			this->Controls->Add(this->propertyGrid1);
			this->Name = L"ObjectInspector";
			this->ShowInTaskbar = false;
			this->Text = L"NOL Object Inspector";
			this->WindowState = System::Windows::Forms::FormWindowState::Minimized;
			this->FormClosing += gcnew System::Windows::Forms::FormClosingEventHandler(this, &ObjectInspector::ObjectInspector_FormClosing);
			this->ResumeLayout(false);

		}
#pragma endregion
	private: System::Void button1_Click(System::Object^  sender, System::EventArgs^  e) {
				sender = sender;
				e = e;	
				showBrowser();
				BrowserForm::dlg->browserCallback = singletonBrowserCallback;  
			 }
	private: System::Void ObjectInspector_FormClosing(System::Object^  sender, System::Windows::Forms::FormClosingEventArgs^  e) {	
				sender = sender;			 
				e->Cancel = true;
			 }
	};

	public ref class NOLProperty : BIMTools::CustomProperty
	{
	public:
		NOLProperty(System::String ^sName, System::Object ^value, System::Type ^type, bool bVisible, System::String ^sCategory, System::String ^sDescription);

		property Object ^Value
		{
			virtual Object ^get() override;
			virtual void set(Object ^value) override;
		}
	};
	
}
