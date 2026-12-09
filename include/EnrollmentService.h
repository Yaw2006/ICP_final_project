#pragma once

#include "DatabaseManager.h"
#include "Enrollment.h"
#include "Grade.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;

public ref class EnrollmentService {
private:
    DatabaseManager^ db_;

    bool HasPassedPrerequisites(int studentId, String^ courseCode);
    int GetRegisteredCredits(int studentId, int semesterId);
    int GetCourseCredits(String^ courseCode);
    int GetSemesterMaxCredits(int semesterId);
    bool IsFacultyAssignedToCourse(int facultyPersonId, String^ courseCode);

public:
    EnrollmentService(DatabaseManager^ db);

    property DatabaseManager^ Db {
        DatabaseManager^ get() { return db_; }
    }

    // Enrollment & Drop workflows
    bool EnrollStudent(int studentId, String^ courseCode, int semesterId, String^% errorMessage);
    bool DropEnrollment(int enrollmentId, String^% errorMessage);
    List<Enrollment^>^ GetEnrollmentsByStudent(int studentId);
    List<Enrollment^>^ GetEnrollmentsBySemester(int semesterId);
    DataTable^ GetCourseRoster(String^ courseCode, int semesterId);

    // Grading workflow
    static String^ ComputeLetterGrade(double score);
    static double ComputeGradePoint(double score);
    bool RecordGrade(int enrollmentId, double score, int graderPersonId, String^% errorMessage);
    Grade^ GetGradeByEnrollment(int enrollmentId);

    // Transcript & GPA reporting
    DataTable^ GetStudentTranscript(int studentId);
    DataTable^ GetStudentSemesterGpa(int studentId);
    DataTable^ GetStudentCgpa(int studentId);
    DataTable^ GetGraduatingCandidates(int programmeId, int minCredits);
};