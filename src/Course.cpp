#include "Course.h"

using namespace System::Globalization;

Course::Course() {
    courseCode = String::Empty;
    title = String::Empty;
    creditHours = 0;
    level = 0;
    deptId = 0;
    facultyId = Nullable<int>();
    isActive = true;
}

Course::Course(
    String^ courseCode,
    String^ title,
    int creditHours,
    int level,
    int deptId,
    Nullable<int> facultyId,
    bool isActive
) {
    this->courseCode = courseCode == nullptr ? String::Empty : courseCode;
    this->title = title == nullptr ? String::Empty : title;
    this->creditHours = creditHours;
    this->level = level;
    this->deptId = deptId;
    this->facultyId = facultyId;
    this->isActive = isActive;
}

String^ Course::GetDisplaySummary() {
    return String::Format(
        "{0} - {1} (Lvl {2}, {3} cr)",
        CourseCode,
        Title,
        Level,
        CreditHours
    );
}

bool Course::HasColumn(DataRow^ row, String^ columnName) {
    return row != nullptr && row->Table != nullptr && row->Table->Columns->Contains(columnName);
}

String^ Course::ReadString(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return String::Empty;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return String::Empty;
    }
    return Convert::ToString(val);
}

int Course::ReadInt32(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return 0;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return 0;
    }
    return Convert::ToInt32(val, CultureInfo::InvariantCulture);
}

Nullable<int> Course::ReadNullableInt32(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return Nullable<int>();
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return Nullable<int>();
    }
    return Nullable<int>(Convert::ToInt32(val, CultureInfo::InvariantCulture));
}

bool Course::ReadBoolean(DataRow^ row, String^ columnName, bool defaultValue) {
    if (!HasColumn(row, columnName)) {
        return defaultValue;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return defaultValue;
    }
    return Convert::ToBoolean(val, CultureInfo::InvariantCulture);
}

Course^ Course::FromRow(DataRow^ row) {
    if (row == nullptr) {
        return nullptr;
    }

    Course^ course = gcnew Course();
    course->CourseCode = ReadString(row, "course_code");
    course->Title = ReadString(row, "title");
    course->CreditHours = ReadInt32(row, "credit_hours");
    course->Level = ReadInt32(row, "level");
    course->DeptId = ReadInt32(row, "dept_id");
    course->FacultyId = ReadNullableInt32(row, "faculty_id");
    course->IsActive = ReadBoolean(row, "is_active", true);
    return course;
}