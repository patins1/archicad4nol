#pragma once

#include "APIEnvir.h"
#include "ACAPinc.h"
#include "APIdefs.h"

#include "Panel_Test_Resource.h"
#include "definitions.hpp"

using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Runtime::InteropServices;
using namespace System::Collections::Generic;


#define NOLClient "C:\\bim\\NOLClient\\"
#define NOLServer "C:\\bim\\NOLServer\\"

const int API_Extended_Stair = 100;

namespace BIMTools {

class IBrowserCallback
{
public:
	virtual void importPSets(System::String^ psets) = 0;
	virtual System::String^ getCurrentProperties(System::String^ flags) = 0;
};

public ref class ProductLine
{
public:
	ProductLine() {
	}
	ProductLine(System::String^ aName,System::String^ aValue) {
		name = aName;
		value = aValue;
	}
	System::String^ name;
    System::String^ value;
};

public ref class LibraryPart
{
public:
	LibraryPart() { 
    }
	System::String^ script_3d;
	System::String^ A;
	System::String^ B;
	System::String^ ZZYZX;
};

public ref class ObjectLibraryResponse
{
public:
	ObjectLibraryResponse() { 
        productLineProperties = gcnew List<ProductLine^>();
    }
	System::String^ accept;
	System::String^ productLineType;
    System::String^ productLineName;
    List<ProductLine^> ^productLineProperties;
	LibraryPart^ libraryPart;
    System::String^ ifcContent;
    System::String^ proprietaryContent;
};


public ref class ManualResolver : System::Web::Script::Serialization::SimpleTypeResolver
{
public:
	ManualResolver() { }
	 
	virtual System::Type^ ResolveType(System::String^ id) override
    {
		return System::Type::GetType(id);
    }

	virtual System::String^ ResolveTypeId(System::Type^ type) override
    {
		type = type;
		return nullptr; //dont write the __type attribute
    }
};

/// <summary>
/// Wrapper class for converting 
/// IntPtr to IWin32Window.
/// </summary>
public ref class JtWindowHandle : System::Windows::Forms::IWin32Window
{
private:
	System::IntPtr _hwnd;

public:
	JtWindowHandle(System::IntPtr h)
	{
		//Debug.Assert(IntPtr.Zero != h, "expected non-null window handle");
		_hwnd = h;
	}


	property System::IntPtr Handle
	{
		virtual System::IntPtr get() 
		{
			return _hwnd;
		}
	}
};

System::Web::Script::Serialization::JavaScriptSerializer^ getSerializer();

void __clrcall WriteReport_Alert (System::String^ format);

void ErrorBeep (System::String^ format, int errCode);

API_ElemTypeID	Neig_To_ElemID (API_NeigID neigID);

void	CHCopyC (char* text, char* to);

void CHTruncate ( char * destination, char * source, size_t num );

void setUserData(API_Element &element, System::String ^json);

}

namespace Ini
{
	using namespace System;
	using namespace System::Text;
    /// <summary>
    /// Create a New INI file to store or load data
    /// </summary>
    public ref class IniFile
    {
	private:
		
		/*
		[DllImport("KERNEL32.DLL", CharSet=CharSet::Auto, EntryPoint="GetPrivateProfileString")]
		static System::UInt32 GetPrivateProfileString(
		   String^ lpAppName,
		   String^ lpKeyName,
		   String^ lpDefault,
		   StringBuilder^ lpReturnedString,
		   System::UInt32 nSize,
		   String^ lpFileName);
*/
		String^ path;
	public:

        /// <summary>
        /// INIFile Constructor.
        /// </summary>
        /// <PARAM name="INIPath"></PARAM>
        IniFile(String^ INIPath)
        {
            path = INIPath;
        }

        /// <summary>
        /// Read Data Value From the Ini File
        /// </summary>
        /// <PARAM name="Section"></PARAM>
        /// <PARAM name="Key"></PARAM>
        /// <PARAM name="Path"></PARAM>
        /// <returns></returns>
        String^ IniReadValue(String^ Section, String^ Key);
       
    };
}