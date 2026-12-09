#pragma once

using namespace System;
using namespace System::Data;

public ref class Programme {
private:
    int programmeId;
    int deptId;
    String^ name;
    int requiredCredits;
    int durationYears;

public:
    Programme();
    Programme(
        int programmeId,
        int deptId,
        String^ name,
        int requiredCredits,
        int durationYears
    );

    property int ProgrammeId {
        int get() { return programmeId; }
        void set(int value) { programmeId = value; }
    }

    property int DeptId {
        int get() { return deptId; }
        void set(int value) { deptId = value; }
    }

    property String^ Name {
        String^ get() { return name; }
        void set(String^ value) { name = value == nullptr ? String::Empty : value; }
    }

    property int RequiredCredits {
        int get() { return requiredCredits; }
        void set(int value) { requiredCredits = value; }
    }

    property int DurationYears {
        int get() { return durationYears; }
        void set(int value) { durationYears = value; }
    }

    String^ GetDisplaySummary();

    static Programme^ FromRow(DataRow^ row);

private:
    static bool HasColumn(DataRow^ row, String^ columnName);
    static String^ ReadString(DataRow^ row, String^ columnName);
    static int ReadInt32(DataRow^ row, String^ columnName);
};