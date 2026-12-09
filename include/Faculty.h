#pragma once

using namespace System;
using namespace System::Data;

public ref class Faculty {
private:
    int personId;
    String^ staffId;
    int deptId;
    String^ academicRank;
    String^ qualification;
    DateTime hireDate;

public:
    Faculty();
    Faculty(
        int personId,
        String^ staffId,
        int deptId,
        String^ academicRank,
        String^ qualification,
        DateTime hireDate
    );

    property int PersonId {
        int get() { return personId; }
        void set(int value) { personId = value; }
    }

    property String^ StaffId {
        String^ get() { return staffId; }
        void set(String^ value) { staffId = value == nullptr ? String::Empty : value; }
    }

    property int DeptId {
        int get() { return deptId; }
        void set(int value) { deptId = value; }
    }

    property String^ AcademicRank {
        String^ get() { return academicRank; }
        void set(String^ value) { academicRank = value == nullptr ? String::Empty : value; }
    }

    property String^ Qualification {
        String^ get() { return qualification; }
        void set(String^ value) { qualification = value == nullptr ? String::Empty : value; }
    }

    property DateTime HireDate {
        DateTime get() { return hireDate; }
        void set(DateTime value) { hireDate = value; }
    }

    String^ GetDisplaySummary();

    static Faculty^ FromRow(DataRow^ row);

private:
    static bool HasColumn(DataRow^ row, String^ columnName);
    static String^ ReadString(DataRow^ row, String^ columnName);
    static int ReadInt32(DataRow^ row, String^ columnName);
    static DateTime ReadDateTime(DataRow^ row, String^ columnName, DateTime defaultValue);
};