#pragma once

using namespace System;
using namespace System::Data;

public ref class Enrollment {
private:
    int enrollmentId;
    int studentId;
    String^ courseCode;
    int semesterId;
    String^ status;
    DateTime registeredOn;

public:
    Enrollment();
    Enrollment(
        int enrollmentId,
        int studentId,
        String^ courseCode,
        int semesterId,
        String^ status,
        DateTime registeredOn
    );

    property int EnrollmentId {
        int get() { return enrollmentId; }
        void set(int value) { enrollmentId = value; }
    }

    property int StudentId {
        int get() { return studentId; }
        void set(int value) { studentId = value; }
    }

    property String^ CourseCode {
        String^ get() { return courseCode; }
        void set(String^ value) { courseCode = value == nullptr ? String::Empty : value; }
    }

    property int SemesterId {
        int get() { return semesterId; }
        void set(int value) { semesterId = value; }
    }

    property String^ Status {
        String^ get() { return status; }
        void set(String^ value) { status = value == nullptr ? String::Empty : value; }
    }

    property DateTime RegisteredOn {
        DateTime get() { return registeredOn; }
        void set(DateTime value) { registeredOn = value; }
    }

    String^ GetDisplaySummary();

    static Enrollment^ FromRow(DataRow^ row);

private:
    static bool HasColumn(DataRow^ row, String^ columnName);
    static String^ ReadString(DataRow^ row, String^ columnName);
    static int ReadInt32(DataRow^ row, String^ columnName);
    static DateTime ReadDateTime(DataRow^ row, String^ columnName, DateTime defaultValue);
};