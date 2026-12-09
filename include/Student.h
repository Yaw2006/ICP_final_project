#pragma once
#pragma once

#include "Person.h"

using namespace System;
using namespace System::Data;

public ref class Student : public Person {
private:
    String^ studentIndex;
    int programmeId;
    DateTime admissionDate;
    int yearGroup;
    String^ guardianName;
    String^ guardianPhone;
    String^ previousSchool;

public:
    Student();
    Student(
        int personId,
        String^ firstName,
        String^ lastName,
        DateTime dateOfBirth,
        String^ gender,
        String^ email,
        String^ phone,
        String^ address,
        String^ nationality,
        String^ studentIndex,
        int programmeId,
        DateTime admissionDate,
        int yearGroup,
        String^ guardianName,
        String^ guardianPhone,
        String^ previousSchool
    );

    property String^ StudentIndex {
        String^ get() { return studentIndex; }
        void set(String^ value) { studentIndex = value == nullptr ? String::Empty : value; }
    }

    property int ProgrammeId {
        int get() { return programmeId; }
        void set(int value) { programmeId = value; }
    }

    property DateTime AdmissionDate {
        DateTime get() { return admissionDate; }
        void set(DateTime value) { admissionDate = value; }
    }

    property int YearGroup {
        int get() { return yearGroup; }
        void set(int value) { yearGroup = value; }
    }

    property String^ GuardianName {
        String^ get() { return guardianName; }
        void set(String^ value) { guardianName = value; }
    }

    property String^ GuardianPhone {
        String^ get() { return guardianPhone; }
        void set(String^ value) { guardianPhone = value; }
    }

    property String^ PreviousSchool {
        String^ get() { return previousSchool; }
        void set(String^ value) { previousSchool = value; }
    }

    virtual String^ GetRoleName() override;
    virtual String^ GetDisplaySummary() override;

    static Student^ FromRow(DataRow^ row);
};