#include "Person.h"

using namespace System::Globalization;

Person::Person() {
    personId = 0;
    firstName = String::Empty;
    lastName = String::Empty;
    dateOfBirth = DateTime::MinValue;
    gender = String::Empty;
    email = String::Empty;
    phone = nullptr;
    address = nullptr;
    nationality = nullptr;
}

Person::Person(
    int personId,
    String^ firstName,
    String^ lastName,
    DateTime dateOfBirth,
    String^ gender,
    String^ email,
    String^ phone,
    String^ address,
    String^ nationality
) {
    this->personId = personId;
    this->firstName = firstName == nullptr ? String::Empty : firstName;
    this->lastName = lastName == nullptr ? String::Empty : lastName;
    this->dateOfBirth = dateOfBirth;
    this->gender = gender == nullptr ? String::Empty : gender;
    this->email = email == nullptr ? String::Empty : email;
    this->phone = phone;
    this->address = address;
    this->nationality = nationality;
}

String^ Person::GetRoleName() {
    return "PERSON";
}

String^ Person::GetDisplaySummary() {
    return String::Format("{0} ({1})", FullName, Email);
}

bool Person::HasColumn(DataRow^ row, String^ columnName) {
    return row != nullptr && row->Table != nullptr && row->Table->Columns->Contains(columnName);
}

String^ Person::ReadStringOrNull(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return nullptr;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return nullptr;
    }
    return Convert::ToString(val);
}

String^ Person::ReadRequiredString(DataRow^ row, String^ columnName) {
    String^ val = ReadStringOrNull(row, columnName);
    return val == nullptr ? String::Empty : val;
}

int Person::ReadInt32(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return 0;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return 0;
    }
    return Convert::ToInt32(val, CultureInfo::InvariantCulture);
}

DateTime Person::ReadDateTime(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return DateTime::MinValue;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return DateTime::MinValue;
    }
    if (DateTime::typeid->IsInstanceOfType(val)) {
        return safe_cast<DateTime>(val);
    }
    DateTime parsed;
    if (DateTime::TryParse(Convert::ToString(val), CultureInfo::InvariantCulture, DateTimeStyles::None, parsed)) {
        return parsed;
    }
    return Convert::ToDateTime(val, CultureInfo::InvariantCulture);
}

Person^ Person::FromRow(DataRow^ row) {
    if (row == nullptr) {
        return nullptr;
    }

    Person^ p = gcnew Person();
    p->PersonId = ReadInt32(row, "person_id");
    p->FirstName = ReadRequiredString(row, "first_name");
    p->LastName = ReadRequiredString(row, "last_name");
    p->DateOfBirth = ReadDateTime(row, "date_of_birth");
    p->Gender = ReadRequiredString(row, "gender");
    p->Email = ReadRequiredString(row, "email");
    p->Phone = ReadStringOrNull(row, "phone");
    p->Address = ReadStringOrNull(row, "address");
    p->Nationality = ReadStringOrNull(row, "nationality");
    return p;
}