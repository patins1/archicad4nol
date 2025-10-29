#include "ObjectInspector.h"

using namespace BIMTools;
using namespace Panel_Test;

NOLProperty::NOLProperty(System::String ^sName, System::Object ^value, System::Type ^type, bool bVisible, System::String ^sCategory, System::String ^sDescription) : CustomProperty(sName, value, type, sCategory == "NOL", bVisible, sCategory, sDescription)
{
	if (Name == "LOD")
	{
		this->sDescription = "Level of Detail";
		this->sTypeConverter = gcnew BIMTools::ComboConverter(gcnew array<String^> {"100", "200", "300", "400", "500"});
	}
}

System::Object ^NOLProperty::Value::get()
{
	return objValue;
}

void NOLProperty::Value::set(System::Object ^value)
{
	objValue = value;
	if (Name == "LOD")
	{
		for each (BIMTools::CustomProperty ^prop in ObjectInspector::objectInspector->myProperties)
		{
			System::String ^sVisibilityFlags = nullptr;
			if (prop->Category == "Manufacturer")
			{
				sVisibilityFlags = "400,500";
			}
			if (prop->Category->StartsWith("Pset_") && prop->Category != "Pset_Revit")
			{
				sVisibilityFlags = "500";
			}
			prop->Visible = sVisibilityFlags == nullptr || sVisibilityFlags->Contains("" + objValue);
		}
		ObjectInspector::objectInspector->PropertyGrid->Refresh();
	}
	CallUndo(
		"Import Psets",
		gcnew System::Func<GSErrCode>(this, &NOLProperty::updateProperty)
	);
}

GSErrCode NOLProperty::updateProperty()
{
	return ObjectInspector::objectInspector->updateProperty(sCategory + "." + Name, "" + objValue);
}

void ObjectInspector::updateObjectPropertiesPage()
{
	API_ElementUserData	userData;
	char				dataStr [32000];	
	API_SelectionInfo 	selectionInfo;
	GS::Array<API_Neig> selNeigs;
	API_Element			element;  
	API_ElemTypeID		typeID;
	GSErrCode			err;

	// ------- Check selection -------
	err = ACAPI_Selection_Get (&selectionInfo, &selNeigs, false);
	if (err != NoError) {
		return;
	}

	try
	{
		System::Collections::Generic::IList<System::String^> ^intersectedProps = nullptr;
		ObjectLibraryResponse ^luckyOne = nullptr;

		for (Int32 i = 0; i < selectionInfo.sel_nElem; i++) {
			typeID = Neig_To_ElemID (selNeigs[i].neigID);
			if (typeID != API_ZombieElemID) {			
				BNZeroMemory (&element, sizeof (API_Element));
				element.header.guid  = selNeigs[i].guid;
				err = ACAPI_Element_Get (&element);   
				if (err == NoError) {
					
					char guidStr [100];
					APIGuid2GSGuid(element.header.guid).ConvertToString(guidStr);
					System::String^ guidString= gcnew System::String(guidStr);
					System::IO::File::WriteAllText(NOLClient + "debug\\SelectedGUID.txt", guidString);
						
					BNZeroMemory (&userData, sizeof (API_ElementUserData));
					err = ACAPI_Element_GetUserData (&element.header, &userData);
					if (userData.dataHdl!=0) {							
						BIMTools::CHTruncate (*userData.dataHdl, dataStr, BMGetHandleSize (userData.dataHdl));
						BMKillHandle (&userData.dataHdl);

						System::String^ jsonInput= gcnew System::String(dataStr);	
						if (jsonInput!="")
						try {
							System::Web::Script::Serialization::JavaScriptSerializer^ ser=getSerializer();
							ObjectLibraryResponse^ foo = ser->Deserialize<ObjectLibraryResponse^>(jsonInput);
							System::Collections::Generic::IList<System::String^> ^propNames = gcnew System::Collections::Generic::List<System::String^>(0);
							for each (ProductLine ^line in foo->productLineProperties)
							{
								propNames->Add(line->name);
							}
							if (intersectedProps == nullptr)
							{
								intersectedProps = propNames;
							}
							else
							{
								for each (System::String^ name in propNames)
									if (!intersectedProps->Contains(name))
										intersectedProps->Remove(name);
							}
							luckyOne = foo;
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

		myProperties->Clear();
		if (luckyOne != nullptr)
		{
			int addedParams = 0;
			for each (ProductLine ^line in luckyOne->productLineProperties)
			{
				String ^name = line->name;
				int i = name->IndexOf(".");
				if (i != -1 && intersectedProps->Contains(name))
				{
					String ^psetName = name->Substring(0, i);
					String ^propName = name->Substring(i + 1);
					myProperties->Add(gcnew NOLProperty(propName, line->value, String::typeid, true, psetName, nullptr));
					addedParams++;
				}
			}
		}
		propertyGrid1->Refresh();
	}
	catch (System::Exception ^ex)
	{
		System::String ^message = ex->Message + "\n" + ex->StackTrace;
		System::IO::File::WriteAllText(NOLClient + "debug\\ErrorMessage.txt", message);
	}
}


GSErrCode ObjectInspector::updateProperty(String ^name, String ^value)
{

	API_ElementUserData	userData;
	char				dataStr [32000];
	
	API_SelectionInfo 	selectionInfo;
	GS::Array<API_Neig> selNeigs;
	API_Element			element;  
	API_ElemTypeID		typeID;
	GSErrCode			err;

	// ------- Check selection -------
	err = ACAPI_Selection_Get (&selectionInfo, &selNeigs, false);
	if (err != NoError) {
		return err;
	}

	try
	{

		for (Int32 i = 0; i < selectionInfo.sel_nElem; i++) {
			typeID = Neig_To_ElemID (selNeigs[i].neigID);
			if (typeID != API_ZombieElemID) {
				BNZeroMemory (&element, sizeof (API_Element));;
				element.header.guid  = selNeigs[i].guid;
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
							System::Web::Script::Serialization::JavaScriptSerializer^ ser=getSerializer();
							ObjectLibraryResponse^ foo = ser->Deserialize<ObjectLibraryResponse^>(jsonInput);
							for each (ProductLine ^line in foo->productLineProperties)
							{
								if (name == line->name)
								{
									line->value = value;
									break;
								}
							}
							String ^string_data = ser->Serialize(foo);	
							err = setUserData(element, string_data);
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
	}
	catch (System::Exception ^ex)
	{
		System::String ^message = ex->Message + "\n" + ex->StackTrace;
		System::IO::File::WriteAllText(NOLClient + "debug\\ErrorMessage.txt", message);
	}
	return err;
}
