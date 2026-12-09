#pragma once

using namespace System;
using namespace System::Data;

public ref class Grade {
private:
    int gradeId;
    int enrollmentId;
    double score;
    String^ letter;
    double gradePoint;
    Nullable<int> gradedBy;
    DateTime gradedAt;

public:
    Grade();
    Grade(
        int gradeId,
        int enrollmentId,
        double score,
        String^ letter,
        double gradePoint,
        Nullable<int> gradedBy,
        DateTime gradedAt
    );

    property int GradeId {
        int get() { return gradeId; }
        void set(int value) { gradeId = value; }
    }

    property int EnrollmentId {
        int get() { return enrollmentId; }
        void set(int value) { enrollmentId = value; }
    }

    property double Score {
        double get() { return score; }
        void set(double value) { score = value; }
    }

    property String^ Letter {
        String^ get() { return letter; }
        void set(String^ value) { letter = value == nullptr ? String::Empty : value; }
    }

    property double GradePoint {
        double get() { return gradePoint; }
        void set(double value) { gradePoint = value; }
    }

    property Nullable<int> GradedBy {
        Nullable<int> get() { return gradedBy; }
        void set(Nullable<int> value) { gradedBy = value; }
    }

    property DateTime GradedAt {
        DateTime get() { return gradedAt; }
        void set(DateTime value) { gradedAt = value; }
    }

    property bool HasGrader {
        bool get() { return gradedBy.HasValue; }
    }

    String^ GetDisplaySummary();

    static Grade^ FromRow(DataRow^ row);

private:
    static bool HasColumn(DataRow^ row, String^ columnName);
    static String^ ReadString(DataRow^ row, String^ columnName);
    static int ReadInt32(DataRow^ row, String^ columnName);
    static Nullable<int> ReadNullableInt32(DataRow^ row, String^ columnName);
    static double ReadDouble(DataRow^ row, String^ columnName);
    static DateTime ReadDateTime(DataRow^ row, String^ columnName, DateTime defaultValue);
};