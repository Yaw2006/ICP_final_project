#include "Department.h"

using namespace System::Globalization;

Department::Department() {
    deptId = 0;
    name = String::Empty;
    headFacultyId = Nullable<int>();
}

Department::Department(
    int deptId,
    String^ name,
    Nullable<int> headFacultyId
) {
    this->deptId = deptId;
    this->name = name == nullptr ? String::Empty : name;
    this->headFacultyId = headFacultyId;
}

String^ Department::GetDisplaySummary() {
    if (headFacultyId.HasValue) {
        return String::Format("{0} (Head ID: {1})", Name, headFacultyId.Value);
    }
    return String::Format("{0} (No Head Assigned)", Name);
}

bool Department::HasColumn(DataRow^ row, String^ columnName) {
    return row != nullptr && row->Table != nullptr && row->Table->Columns->Contains(columnName);
}

String^ Department::ReadString(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return String::Empty;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return String::Empty;
    }
    return Convert::ToString(val);
}

int Department::ReadInt32(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return 0;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return 0;
    }
    return Convert::ToInt32(val, CultureInfo::InvariantCulture);
}

Nullable<int> Department::ReadNullableInt32(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return Nullable<int>();
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return Nullable<int>();
    }
    return Nullable<int>(Convert::ToInt32(val, CultureInfo::InvariantCulture));
}

Department^ Department::FromRow(DataRow^ row) {
    if (row == nullptr) {
        return nullptr;
    }

    Department^ dept = gcnew Department();
    dept->DeptId = ReadInt32(row, "dept_id");
    dept->Name = ReadString(row, "name");
    dept->HeadFacultyId = ReadNullableInt32(row, "head_faculty_id");
    return dept;
}