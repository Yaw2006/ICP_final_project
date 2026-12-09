#include "Grade.h"

using namespace System::Globalization;

Grade::Grade() {
    gradeId = 0;
    enrollmentId = 0;
    score = 0.0;
    letter = String::Empty;
    gradePoint = 0.0;
    gradedBy = Nullable<int>();
    gradedAt = DateTime::Now;
}

Grade::Grade(
    int gradeId,
    int enrollmentId,
    double score,
    String^ letter,
    double gradePoint,
    Nullable<int> gradedBy,
    DateTime gradedAt
) {
    this->gradeId = gradeId;
    this->enrollmentId = enrollmentId;
    this->score = score;
    this->letter = letter == nullptr ? String::Empty : letter;
    this->gradePoint = gradePoint;
    this->gradedBy = gradedBy;
    this->gradedAt = gradedAt;
}

String^ Grade::GetDisplaySummary() {
    return String::Format(
        "Enrollment #{0}: {1} ({2:0.00}%, GP {3:0.00})",
        EnrollmentId,
        Letter,
        Score,
        GradePoint
    );
}

bool Grade::HasColumn(DataRow^ row, String^ columnName) {
    return row != nullptr && row->Table != nullptr && row->Table->Columns->Contains(columnName);
}

String^ Grade::ReadString(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return String::Empty;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return String::Empty;
    }
    return Convert::ToString(val);
}

int Grade::ReadInt32(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return 0;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return 0;
    }
    return Convert::ToInt32(val, CultureInfo::InvariantCulture);
}

Nullable<int> Grade::ReadNullableInt32(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return Nullable<int>();
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return Nullable<int>();
    }
    return Nullable<int>(Convert::ToInt32(val, CultureInfo::InvariantCulture));
}

double Grade::ReadDouble(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return 0.0;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return 0.0;
    }
    return Convert::ToDouble(val, CultureInfo::InvariantCulture);
}

DateTime Grade::ReadDateTime(DataRow^ row, String^ columnName, DateTime defaultValue) {
    if (!HasColumn(row, columnName)) {
        return defaultValue;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return defaultValue;
    }
    return Convert::ToDateTime(val, CultureInfo::InvariantCulture);
}

Grade^ Grade::FromRow(DataRow^ row) {
    if (row == nullptr) {
        return nullptr;
    }

    Grade^ g = gcnew Grade();
    g->GradeId = ReadInt32(row, "grade_id");
    g->EnrollmentId = ReadInt32(row, "enrollment_id");
    g->Score = ReadDouble(row, "score");
    g->Letter = ReadString(row, "letter");
    g->GradePoint = ReadDouble(row, "grade_point");
    g->GradedBy = ReadNullableInt32(row, "graded_by");
    g->GradedAt = ReadDateTime(row, "graded_at", DateTime::Now);
    return g;
}