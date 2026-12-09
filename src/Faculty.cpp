#include "Faculty.h"

using namespace System::Globalization;

Faculty::Faculty() {
    personId = 0;
    staffId = String::Empty;
    deptId = 0;
    academicRank = String::Empty;
    qualification = String::Empty;
    hireDate = DateTime::Today;
}

Faculty::Faculty(
    int personId,
    String^ staffId,
    int deptId,
    String^ academicRank,
    String^ qualification,
    DateTime hireDate
) {
    this->personId = personId;
    this->staffId = staffId == nullptr ? String::Empty : staffId;
    this->deptId = deptId;
    this->academicRank = academicRank == nullptr ? String::Empty : academicRank;
    this->qualification = qualification == nullptr ? String::Empty : qualification;
    this->hireDate = hireDate;
}

String^ Faculty::GetDisplaySummary() {
    if (!String::IsNullOrWhiteSpace(AcademicRank)) {
        return String::Format("{0} ({1})", StaffId, AcademicRank);
    }
    return StaffId;
}

bool Faculty::HasColumn(DataRow^ row, String^ columnName) {
    return row != nullptr && row->Table != nullptr && row->Table->Columns->Contains(columnName);
}

String^ Faculty::ReadString(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return String::Empty;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return String::Empty;
    }
    return Convert::ToString(val);
}

int Faculty::ReadInt32(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return 0;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return 0;
    }
    return Convert::ToInt32(val, CultureInfo::InvariantCulture);
}

DateTime Faculty::ReadDateTime(DataRow^ row, String^ columnName, DateTime defaultValue) {
    if (!HasColumn(row, columnName)) {
        return defaultValue;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return defaultValue;
    }
    return Convert::ToDateTime(val, CultureInfo::InvariantCulture);
}

Faculty^ Faculty::FromRow(DataRow^ row) {
    if (row == nullptr) {
        return nullptr;
    }

    Faculty^ fac = gcnew Faculty();
    fac->PersonId = ReadInt32(row, "person_id");
    fac->StaffId = ReadString(row, "staff_id");
    fac->DeptId = ReadInt32(row, "dept_id");
    fac->AcademicRank = ReadString(row, "academic_rank");
    fac->Qualification = ReadString(row, "qualification");
    fac->HireDate = ReadDateTime(row, "hire_date", DateTime::Today);
    return fac;
}