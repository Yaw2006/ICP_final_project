#include "Enrollment.h"

using namespace System::Globalization;

Enrollment::Enrollment() {
    enrollmentId = 0;
    studentId = 0;
    courseCode = String::Empty;
    semesterId = 0;
    status = "REGISTERED";
    registeredOn = DateTime::Today;
}

Enrollment::Enrollment(
    int enrollmentId,
    int studentId,
    String^ courseCode,
    int semesterId,
    String^ status,
    DateTime registeredOn
) {
    this->enrollmentId = enrollmentId;
    this->studentId = studentId;
    this->courseCode = courseCode == nullptr ? String::Empty : courseCode;
    this->semesterId = semesterId;
    this->status = String::IsNullOrWhiteSpace(status) ? "REGISTERED" : status;
    this->registeredOn = registeredOn;
}

String^ Enrollment::GetDisplaySummary() {
    return String::Format(
        "{0} - Student #{1} [{2}]",
        CourseCode,
        StudentId,
        Status
    );
}

bool Enrollment::HasColumn(DataRow^ row, String^ columnName) {
    return row != nullptr && row->Table != nullptr && row->Table->Columns->Contains(columnName);
}

String^ Enrollment::ReadString(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return String::Empty;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return String::Empty;
    }
    return Convert::ToString(val);
}

int Enrollment::ReadInt32(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return 0;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return 0;
    }
    return Convert::ToInt32(val, CultureInfo::InvariantCulture);
}

DateTime Enrollment::ReadDateTime(DataRow^ row, String^ columnName, DateTime defaultValue) {
    if (!HasColumn(row, columnName)) {
        return defaultValue;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return defaultValue;
    }
    return Convert::ToDateTime(val, CultureInfo::InvariantCulture);
}

Enrollment^ Enrollment::FromRow(DataRow^ row) {
    if (row == nullptr) {
        return nullptr;
    }

    Enrollment^ enr = gcnew Enrollment();
    enr->EnrollmentId = ReadInt32(row, "enrollment_id");
    enr->StudentId = ReadInt32(row, "student_id");
    enr->CourseCode = ReadString(row, "course_code");
    enr->SemesterId = ReadInt32(row, "semester_id");

    String^ rowStatus = ReadString(row, "status");
    enr->Status = String::IsNullOrWhiteSpace(rowStatus) ? "REGISTERED" : rowStatus;

    enr->RegisteredOn = ReadDateTime(row, "registered_on", DateTime::Today);
    return enr;
}