#include "Semester.h"

using namespace System::Globalization;

Semester::Semester() {
    semesterId = 0;
    academicYear = String::Empty;
    term = 0;
    maxCredits = 18;
    isRegistrationOpen = false;
}

Semester::Semester(
    int semesterId,
    String^ academicYear,
    int term,
    int maxCredits,
    bool isRegistrationOpen
) {
    this->semesterId = semesterId;
    this->academicYear = academicYear == nullptr ? String::Empty : academicYear;
    this->term = term;
    this->maxCredits = maxCredits;
    this->isRegistrationOpen = isRegistrationOpen;
}

String^ Semester::GetDisplaySummary() {
    return String::Format(
        "{0} - Term {1} (Max {2} cr)",
        AcademicYear,
        Term,
        MaxCredits
    );
}

bool Semester::HasColumn(DataRow^ row, String^ columnName) {
    return row != nullptr && row->Table != nullptr && row->Table->Columns->Contains(columnName);
}

String^ Semester::ReadString(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return String::Empty;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return String::Empty;
    }
    return Convert::ToString(val);
}

int Semester::ReadInt32(DataRow^ row, String^ columnName, int defaultValue) {
    if (!HasColumn(row, columnName)) {
        return defaultValue;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return defaultValue;
    }
    return Convert::ToInt32(val, CultureInfo::InvariantCulture);
}

bool Semester::ReadBoolean(DataRow^ row, String^ columnName, bool defaultValue) {
    if (!HasColumn(row, columnName)) {
        return defaultValue;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return defaultValue;
    }
    return Convert::ToBoolean(val, CultureInfo::InvariantCulture);
}

Semester^ Semester::FromRow(DataRow^ row) {
    if (row == nullptr) {
        return nullptr;
    }

    Semester^ sem = gcnew Semester();
    sem->SemesterId = ReadInt32(row, "semester_id", 0);
    sem->AcademicYear = ReadString(row, "academic_year");
    sem->Term = ReadInt32(row, "term", 0);
    sem->MaxCredits = ReadInt32(row, "max_credits", 18);
    sem->IsRegistrationOpen = ReadBoolean(row, "is_registration_open", false);
    return sem;
}