
//.cpp file code:

#include "CustomClass.h"

namespace BIMTools
{

#pragma warning ( disable : 4100 )
	
	void CustomClass::Add(CustomProperty ^Value)
	{
		CollectionBase::List->Add(Value);
	}

	void CustomClass::Remove(String ^Name)
	{
		for each (CustomProperty ^prop in CollectionBase::List)
		{
			if (prop->Name == Name)
			{
				CollectionBase::List->Remove(prop);
				return;
			}
		}
	}

	CustomProperty ^CustomClass::default::get(int index)
	{
		return safe_cast<CustomProperty^>(CollectionBase::List[index]);
	}

	void CustomClass::default::set(int index, CustomProperty ^value)
	{
		CollectionBase::List[index] = safe_cast<CustomProperty^>(value);
	}

	String ^CustomClass::GetClassName()
	{
		return TypeDescriptor::GetClassName(this,true);
	}

	AttributeCollection ^CustomClass::GetAttributes()
	{
		return TypeDescriptor::GetAttributes(this,true);
	}

	String ^CustomClass::GetComponentName()
	{
		return TypeDescriptor::GetComponentName(this, true);
	}

	TypeConverter ^CustomClass::GetConverter()
	{
		return TypeDescriptor::GetConverter(this, true);
	}

	EventDescriptor ^CustomClass::GetDefaultEvent()
	{
		return TypeDescriptor::GetDefaultEvent(this, true);
	}

	PropertyDescriptor ^CustomClass::GetDefaultProperty()
	{
		return TypeDescriptor::GetDefaultProperty(this, true);
	}

	Object ^CustomClass::GetEditor(Type ^editorBaseType)
	{
		return TypeDescriptor::GetEditor(this, editorBaseType, true);
	}

	EventDescriptorCollection ^CustomClass::GetEvents(array<Attribute^> ^attributes)
	{
		return TypeDescriptor::GetEvents(this, attributes, true);
	}

	EventDescriptorCollection ^CustomClass::GetEvents()
	{
		return TypeDescriptor::GetEvents(this, true);
	}

	PropertyDescriptorCollection ^CustomClass::GetProperties(array<Attribute^> ^attributes)
	{
		System::Collections::Generic::List<PropertyDescriptor^> ^newProps = gcnew System::Collections::Generic::List<PropertyDescriptor^>();
		for (int i = 0; i < this->Count; i++)
		{
			CustomProperty ^prop = safe_cast<CustomProperty^>(this[i]);
			if (prop->Visible)
				newProps->Add(gcnew CustomPropertyDescriptor(prop, attributes));
		}

		return gcnew PropertyDescriptorCollection(newProps->ToArray());
	}

	PropertyDescriptorCollection ^CustomClass::GetProperties()
	{
		return TypeDescriptor::GetProperties(this, true);
	}

	Object ^CustomClass::GetPropertyOwner(PropertyDescriptor ^pd)
	{
		return this;
	}
	
	CustomProperty::CustomProperty(String ^sName, Object ^value, System::Type ^type, bool bReadOnly, bool bVisible, String ^sCategory, String ^sDescription)
	{
		InitializeInstanceFields();
		this->sName = sName;
		this->objValue = value;
		this->type = type;
		this->bReadOnly = bReadOnly;
		this->bVisible = bVisible;
		this->sCategory = sCategory;
		if (sDescription != nullptr)
			this->sDescription = sDescription;
		else
			this->sDescription = sName;
	}

	System::Type ^CustomProperty::Type::get()
	{
		return type;
	}

	bool CustomProperty::ReadOnly::get()
	{
		return bReadOnly;
	}

	String ^CustomProperty::Name::get()
	{
		return sName;
	}

	bool CustomProperty::Visible::get()
	{
		return bVisible;
	}

	void CustomProperty::Visible::set(bool value)
	{
		bVisible = value;
	}

	Object ^CustomProperty::Value::get()
	{
		return objValue;
	}

	void CustomProperty::Value::set(Object ^value)
	{
		objValue = value;
	}

	String ^CustomProperty::Category::get()
	{
		return sCategory;
	}

	String ^CustomProperty::Description::get()
	{
		return sDescription;
	}

	System::ComponentModel::TypeConverter ^CustomProperty::TypeConverter::get()
	{
		return sTypeConverter;
	}

	void CustomProperty::InitializeInstanceFields()
	{
		sName = String::Empty;
		bVisible = true;
		sCategory = String::Empty;
		sDescription = String::Empty;
	}

	CustomPropertyDescriptor::CustomPropertyDescriptor(CustomProperty ^%myProperty, array<Attribute^> ^attrs) : PropertyDescriptor(myProperty->Name, attrs)
	{
		m_Property = myProperty;
	}

	bool CustomPropertyDescriptor::CanResetValue(Object ^component)
	{
		return false;
	}

	Type ^CustomPropertyDescriptor::ComponentType::get()
	{
		return m_Property->Type;
	}

	TypeConverter ^CustomPropertyDescriptor::Converter::get()
	{
		if (m_Property->TypeConverter != nullptr)
			return m_Property->TypeConverter;
		return PropertyDescriptor::Converter;
	}

	Object ^CustomPropertyDescriptor::GetValue(Object ^component)
	{
		return m_Property->Value;
	}

	String ^CustomPropertyDescriptor::Description::get()
	{
		return m_Property->Description;
	}

	String ^CustomPropertyDescriptor::Category::get()
	{
		return m_Property->Category;
	}

	String ^CustomPropertyDescriptor::DisplayName::get()
	{
		return m_Property->Name;
	}

	bool CustomPropertyDescriptor::IsReadOnly::get()
	{
		return m_Property->ReadOnly;
	}

	bool CustomPropertyDescriptor::IsBrowsable::get()
	{
		return m_Property->Visible;
	}

	void CustomPropertyDescriptor::ResetValue(Object ^component)
	{
		//Have to implement
	}

	bool CustomPropertyDescriptor::ShouldSerializeValue(Object ^component)
	{
		return false;
	}

	void CustomPropertyDescriptor::SetValue(Object ^component, Object ^value)
	{
		m_Property->Value = value;
	}

	Type ^CustomPropertyDescriptor::PropertyType::get()
	{
		return m_Property->Type;
	}
	

	ComboConverter::ComboConverter(array<String^> ^items)
	{
		this->items = items;
	}

	bool ComboConverter::GetStandardValuesSupported(ITypeDescriptorContext ^context)
	{
		return true;
	}

	TypeConverter::StandardValuesCollection ^ComboConverter::GetStandardValues(ITypeDescriptorContext ^context)
	{
		return gcnew StandardValuesCollection(items);
	}

	bool ComboConverter::GetStandardValuesExclusive(ITypeDescriptorContext ^context)
	{
		return true; // True will limit to list. false will show the list, but allow free-formentry
	}


}