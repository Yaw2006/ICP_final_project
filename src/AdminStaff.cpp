#include "AdminStaff.h"

using namespace System::Globalization;

AdminStaff::AdminStaff() {
    personId = 0;
    staffId = String::Empty;
    position = String::Empty;
    hireDate = DateTime::Today;
}

AdminStaff::AdminStaff(
    int personId,
    String^ staffId,
    String^ position,
    DateTime hireDate
) {
    this->personId = personId;
    this->staffId = staffId == nullptr ? String::Empty : staffId;
    this->position = position == nullptr ? String::Empty : position;
    this->hireDate = hireDate;
}

String^ AdminStaff::GetDisplaySummary() {
    if (!String::IsNullOrWhiteSpace(Position)) {
        return String::Format("{0} - {1}", StaffId, Position);
    }
    return StaffId;
}

bool AdminStaff::HasColumn(DataRow^ row, String^ columnName) {
    return row != nullptr && row->Table != nullptr && row->Table->Columns->Contains(columnName);
}

String^ AdminStaff::ReadString(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return String::Empty;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return String::Empty;
    }
    return Convert::ToString(val);
}

int AdminStaff::ReadInt32(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return 0;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return 0;
    }
    return Convert::ToInt32(val, CultureInfo::InvariantCulture);
}

DateTime AdminStaff::ReadDateTime(DataRow^ row, String^ columnName, DateTime defaultValue) {
    if (!HasColumn(row, columnName)) {
        return defaultValue;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return defaultValue;
    }
    return Convert::ToDateTime(val, CultureInfo::InvariantCulture);
}

AdminStaff^ AdminStaff::FromRow(DataRow^ row) {
    if (row == nullptr) {
        return nullptr;
    }

    AdminStaff^ staff = gcnew AdminStaff();
    staff->PersonId = ReadInt32(row, "person_id");
    staff->StaffId = ReadString(row, "staff_id");
    staff->Position = ReadString(row, "position");
    staff->HireDate = ReadDateTime(row, "hire_date", DateTime::Today);
    return staff;
}