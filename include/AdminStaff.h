#pragma once

using namespace System;
using namespace System::Data;

public ref class AdminStaff {
private:
    int personId;
    String^ staffId;
    String^ position;
    DateTime hireDate;

public:
    AdminStaff();
    AdminStaff(
        int personId,
        String^ staffId,
        String^ position,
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

    property String^ Position {
        String^ get() { return position; }
        void set(String^ value) { position = value == nullptr ? String::Empty : value; }
    }

    property DateTime HireDate {
        DateTime get() { return hireDate; }
        void set(DateTime value) { hireDate = value; }
    }

    String^ GetDisplaySummary();

    static AdminStaff^ FromRow(DataRow^ row);

private:
    static bool HasColumn(DataRow^ row, String^ columnName);
    static String^ ReadString(DataRow^ row, String^ columnName);
    static int ReadInt32(DataRow^ row, String^ columnName);
    static DateTime ReadDateTime(DataRow^ row, String^ columnName, DateTime defaultValue);
};