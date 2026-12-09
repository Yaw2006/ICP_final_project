#pragma once

using namespace System;
using namespace System::Data;

public ref class Department {
private:
    int deptId;
    String^ name;
    Nullable<int> headFacultyId;

public:
    Department();
    Department(
        int deptId,
        String^ name,
        Nullable<int> headFacultyId
    );

    property int DeptId {
        int get() { return deptId; }
        void set(int value) { deptId = value; }
    }

    property String^ Name {
        String^ get() { return name; }
        void set(String^ value) { name = value == nullptr ? String::Empty : value; }
    }

    property Nullable<int> HeadFacultyId {
        Nullable<int> get() { return headFacultyId; }
        void set(Nullable<int> value) { headFacultyId = value; }
    }

    property bool HasHeadFaculty {
        bool get() { return headFacultyId.HasValue; }
    }

    String^ GetDisplaySummary();

    static Department^ FromRow(DataRow^ row);

private:
    static bool HasColumn(DataRow^ row, String^ columnName);
    static String^ ReadString(DataRow^ row, String^ columnName);
    static int ReadInt32(DataRow^ row, String^ columnName);
    static Nullable<int> ReadNullableInt32(DataRow^ row, String^ columnName);
};