
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using System::String;
using System::Type;
using System::Attribute;
using System::Object;

namespace BIMTools
{
	

	/// <summary>
	/// Custom property class 
	/// </summary>
	public ref class CustomProperty
	{
	private:
		String ^sName;
		bool bReadOnly;
		bool bVisible;
	protected:
		Object ^objValue;
		String ^sCategory;
		String ^sDescription;
		System::ComponentModel::TypeConverter ^sTypeConverter;

	public:
		CustomProperty(String ^sName, Object ^value, System::Type ^type, bool bReadOnly, bool bVisible, String ^sCategory, String ^sDescription);

	private:
		System::Type ^type;
	public:
		property System::Type ^Type
		{
			System::Type ^get();
		}

		property bool ReadOnly
		{
			bool get();
		}

		property String ^Name
		{
			String ^get();
		}

		property bool Visible
		{
			bool get();
			void set(bool value);
		}

		property Object ^Value
		{
			virtual Object ^get();
			virtual void set(Object ^value);
		}

		property String ^Category
		{
			String ^get();
		}

		property String ^Description
		{
			String ^get();
		}

		property System::ComponentModel::TypeConverter ^TypeConverter
		{
			System::ComponentModel::TypeConverter ^get();
		}


	private:
		void InitializeInstanceFields();
	};

	/// <summary>
	/// CustomClass (Which is binding to property grid)
	/// </summary>
	public ref class CustomClass : CollectionBase, ICustomTypeDescriptor
	{
		/// <summary>
		/// Add CustomProperty to Collectionbase List
		/// </summary>
		/// <param name="Value"></param>
	public:
		void Add(CustomProperty ^Value);

		/// <summary>
		/// Remove item from List
		/// </summary>
		/// <param name="Name"></param>
		void Remove(String ^Name);

		/// <summary>
		/// Indexer
		/// </summary>
		property CustomProperty ^default[int]
		{
			CustomProperty ^get(int index);
			void set(int index, CustomProperty ^value);
		}


		#pragma region "TypeDescriptor Implementation"
		/// <summary>
		/// Get Class Name
		/// </summary>
		/// <returns>String</returns>
		virtual String ^GetClassName() sealed;

		/// <summary>
		/// GetAttributes
		/// </summary>
		/// <returns>AttributeCollection</returns>
		virtual AttributeCollection ^GetAttributes() sealed;

		/// <summary>
		/// GetComponentName
		/// </summary>
		/// <returns>String</returns>
		virtual String ^GetComponentName() sealed;

		/// <summary>
		/// GetConverter
		/// </summary>
		/// <returns>TypeConverter</returns>
		virtual TypeConverter ^GetConverter() sealed;

		/// <summary>
		/// GetDefaultEvent
		/// </summary>
		/// <returns>EventDescriptor</returns>
		virtual EventDescriptor ^GetDefaultEvent() sealed;

		/// <summary>
		/// GetDefaultProperty
		/// </summary>
		/// <returns>PropertyDescriptor</returns>
		virtual PropertyDescriptor ^GetDefaultProperty() sealed;

		/// <summary>
		/// GetEditor
		/// </summary>
		/// <param name="editorBaseType">editorBaseType</param>
		/// <returns>object</returns>
		virtual Object ^GetEditor(Type ^editorBaseType) sealed;

		virtual EventDescriptorCollection ^GetEvents(array<Attribute^> ^attributes) sealed;

		virtual EventDescriptorCollection ^GetEvents() sealed;

		virtual PropertyDescriptorCollection ^GetProperties(array<Attribute^> ^attributes) sealed;

		virtual PropertyDescriptorCollection ^GetProperties() sealed;

		virtual Object ^GetPropertyOwner(PropertyDescriptor ^pd) sealed;
		#pragma endregion

	};

	/// <summary>
	/// Custom PropertyDescriptor
	/// </summary>
	public ref class CustomPropertyDescriptor : PropertyDescriptor
	{
	private:
		CustomProperty ^m_Property;
	public:
		CustomPropertyDescriptor(CustomProperty ^%myProperty, array<Attribute^> ^attrs);

		#pragma region PropertyDescriptor specific

		virtual bool CanResetValue(Object ^component) override;

		property Type ^ComponentType
		{
			virtual Type ^get() override;
		}


		property TypeConverter ^Converter
		{
			virtual TypeConverter ^get() override;
		}

		virtual Object ^GetValue(Object ^component) override;

		property String ^Description
		{
			virtual String ^get() override;
		}

		property String ^Category
		{
			virtual String ^get() override;
		}

		property String ^DisplayName
		{
			virtual String ^get() override;
		}

		property bool IsReadOnly
		{
			virtual bool get() override;
		}

		property bool IsBrowsable
		{
			virtual bool get() override;
		}

		virtual void ResetValue(Object ^component) override;

		virtual bool ShouldSerializeValue(Object ^component) override;

		virtual void SetValue(Object ^component, Object ^value) override;

		property Type ^PropertyType
		{
			virtual Type ^get() override;
		}

		#pragma endregion


	};


	public ref class ComboConverter : StringConverter
	{
	private:
		array<String^> ^items;

	public:
		ComboConverter(array<String^> ^items);

		virtual bool GetStandardValuesSupported(ITypeDescriptorContext ^context) override;

		virtual StandardValuesCollection ^GetStandardValues(ITypeDescriptorContext ^context) override;
		virtual bool GetStandardValuesExclusive(ITypeDescriptorContext ^context) override;
	};



}

