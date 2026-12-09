#pragma once

using namespace System;
using namespace System::Data;

public ref class Course {
private:
    String^ courseCode;
    String^ title;
    int creditHours;
    int level;
    int deptId;
    Nullable<int> facultyId;
    bool isActive;

public:
    Course();
    Course(
        String^ courseCode,
        String^ title,
        int creditHours,
        int level,
        int deptId,
        Nullable<int> facultyId,
        bool isActive
    );

    property String^ CourseCode {
        String^ get() { return courseCode; }
        void set(String^ value) { courseCode = value == nullptr ? String::Empty : value; }
    }

    property String^ Title {
        String^ get() { return title; }
        void set(String^ value) { title = value == nullptr ? String::Empty : value; }
    }

    property int CreditHours {
        int get() { return creditHours; }
        void set(int value) { creditHours = value; }
    }

    property int Level {
        int get() { return level; }
        void set(int value) { level = value; }
    }

    property int DeptId {
        int get() { return deptId; }
        void set(int value) { deptId = value; }
    }

    property Nullable<int> FacultyId {
        Nullable<int> get() { return facultyId; }
        void set(Nullable<int> value) { facultyId = value; }
    }

    property bool IsActive {
        bool get() { return isActive; }
        void set(bool value) { isActive = value; }
    }

    property bool HasAssignedFaculty {
        bool get() { return facultyId.HasValue; }
    }

    String^ GetDisplaySummary();

    static Course^ FromRow(DataRow^ row);

private:
    static bool HasColumn(DataRow^ row, String^ columnName);
    static String^ ReadString(DataRow^ row, String^ columnName);
    static int ReadInt32(DataRow^ row, String^ columnName);
    static Nullable<int> ReadNullableInt32(DataRow^ row, String^ columnName);
    static bool ReadBoolean(DataRow^ row, String^ columnName, bool defaultValue);
};