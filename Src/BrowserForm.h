#pragma once

#include "NOLUtil.h"

using namespace System::Runtime::InteropServices;
using namespace BIMTools;


namespace Panel_Test {
	
	ref class MyObj;

	/// <summary>
	/// Summary for BrowserForm
	///
	/// WARNING: If you change the name of this class, you will need to change the
	///          'Resource File Name' property for the managed resource compiler tool
	///          associated with all .resx files this class depends on.  Otherwise,
	///          the designers will not be able to interact properly with localized
	///          resources associated with this form.
	/// </summary>
	public ref class BrowserForm : public System::Windows::Forms::Form
	{
	public:
		static BrowserForm^ dlg;

		BrowserForm(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~BrowserForm()
		{
			BrowserForm::dlg = nullptr;
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::WebBrowser^  webBrowser1;
	protected: 

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->webBrowser1 = (gcnew System::Windows::Forms::WebBrowser());
			this->SuspendLayout();
			// 
			// webBrowser1
			// 
			this->webBrowser1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->webBrowser1->Location = System::Drawing::Point(0, 0);
			this->webBrowser1->MinimumSize = System::Drawing::Size(20, 20);
			this->webBrowser1->Name = L"webBrowser1";
			this->webBrowser1->Size = System::Drawing::Size(292, 273);
			this->webBrowser1->TabIndex = 0;
			// 
			// BrowserForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(292, 273);
			this->KeyPreview = true;
			this->Controls->Add(this->webBrowser1);
			this->Name = L"BrowserForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"National Object Library";
			this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
			this->Activated += gcnew System::EventHandler(this, &BrowserForm::BrowserForm_Activated);
			this->KeyDown += gcnew System::Windows::Forms::KeyEventHandler(this, &BrowserForm::BrowserForm_KeyDown);
			this->ResumeLayout(false);
			
			zoomFactor = 100;
		}

#pragma endregion



	private: System::Void BrowserForm_KeyDown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e);

	private: System::Void BrowserForm_Activated(System::Object^ sender, System::EventArgs^ e);
			 
	private: int zoomFactor;


	public:
		
		void Navigate(System::String ^urlString)
        {
			this->webBrowser1->Navigate(urlString);
        }
		
        System::Windows::Forms::WebBrowser^ getWebBrowser()
        {
            return webBrowser1;
        }
		
		IBrowserCallback* browserCallback;
		
        MyObj^ myObj ;
            
		
	};

    [ComVisible(true)]
	public ref class MyObj
    {
	public:
		MyObj(void)
		{
		}

		BrowserForm^ wb;
		System::String^ _psets;

        void importPSets(System::String^ psets)
        {
            if (wb->browserCallback != nullptr)
            {
				_psets = psets;
				CallUndo(
					"Import Psets",
					gcnew System::Func<GSErrCode>(this, &MyObj::DoImportPSets)
				);
            }
        }

		GSErrCode DoImportPSets()
		{
			return wb->browserCallback->importPSets(_psets);
		}

        System::String^ getCurrentProperties(System::String^ flags)
        {
            if (wb->browserCallback != nullptr)
            {
                return wb->browserCallback->getCurrentProperties(flags);
            }
            return "TYPE_NOT_SET";
        }
		
        void closeWindow()
        {
			wb->DialogResult = System::Windows::Forms::DialogResult::Cancel;
            wb->Close();
        }

    };
	
	void showBrowser();
	
	System::String^ getAllProperties(System::String^ flags);
	
	ObjectLibraryResponse^ importJson(System::String^ json);

	class SingletonBrowserCallback: public  IBrowserCallback
	{
	public:
		SingletonBrowserCallback();
		virtual GSErrCode importPSets(System::String^ json);
		virtual System::String^ getCurrentProperties(System::String^ flags);
	};

	static IBrowserCallback* singletonBrowserCallback = new SingletonBrowserCallback();
	
}


