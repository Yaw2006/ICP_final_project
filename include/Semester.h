#pragma once

using namespace System;
using namespace System::Data;

public ref class Semester {
private:
    int semesterId;
    String^ academicYear;
    int term;
    int maxCredits;
    bool isRegistrationOpen;

public:
    Semester();
    Semester(
        int semesterId,
        String^ academicYear,
        int term,
        int maxCredits,
        bool isRegistrationOpen
    );

    property int SemesterId {
        int get() { return semesterId; }
        void set(int value) { semesterId = value; }
    }

    property String^ AcademicYear {
        String^ get() { return academicYear; }
        void set(String^ value) { academicYear = value == nullptr ? String::Empty : value; }
    }

    property int Term {
        int get() { return term; }
        void set(int value) { term = value; }
    }

    property int MaxCredits {
        int get() { return maxCredits; }
        void set(int value) { maxCredits = value; }
    }

    property bool IsRegistrationOpen {
        bool get() { return isRegistrationOpen; }
        void set(bool value) { isRegistrationOpen = value; }
    }

    String^ GetDisplaySummary();

    static Semester^ FromRow(DataRow^ row);

private:
    static bool HasColumn(DataRow^ row, String^ columnName);
    static String^ ReadString(DataRow^ row, String^ columnName);
    static int ReadInt32(DataRow^ row, String^ columnName, int defaultValue);
    static bool ReadBoolean(DataRow^ row, String^ columnName, bool defaultValue);
};