#include "Programme.h"

using namespace System::Globalization;

Programme::Programme() {
    programmeId = 0;
    deptId = 0;
    name = String::Empty;
    requiredCredits = 0;
    durationYears = 0;
}

Programme::Programme(
    int programmeId,
    int deptId,
    String^ name,
    int requiredCredits,
    int durationYears
) {
    this->programmeId = programmeId;
    this->deptId = deptId;
    this->name = name == nullptr ? String::Empty : name;
    this->requiredCredits = requiredCredits;
    this->durationYears = durationYears;
}

String^ Programme::GetDisplaySummary() {
    return String::Format(
        "{0} ({1} yrs, {2} credits)",
        Name,
        DurationYears,
        RequiredCredits
    );
}

bool Programme::HasColumn(DataRow^ row, String^ columnName) {
    return row != nullptr && row->Table != nullptr && row->Table->Columns->Contains(columnName);
}

String^ Programme::ReadString(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return String::Empty;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return String::Empty;
    }
    return Convert::ToString(val);
}

int Programme::ReadInt32(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return 0;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return 0;
    }
    return Convert::ToInt32(val, CultureInfo::InvariantCulture);
}

Programme^ Programme::FromRow(DataRow^ row) {
    if (row == nullptr) {
        return nullptr;
    }

    Programme^ prog = gcnew Programme();
    prog->ProgrammeId = ReadInt32(row, "programme_id");
    prog->DeptId = ReadInt32(row, "dept_id");
    prog->Name = ReadString(row, "name");
    prog->RequiredCredits = ReadInt32(row, "required_credits");
    prog->DurationYears = ReadInt32(row, "duration_years");
    return prog;
}