#pragma once

#include "DatabaseManager.h"
#include "Department.h"
#include "Programme.h"
#include "Course.h"
#include "Semester.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;

public ref class AcademicService {
private:
    DatabaseManager^ db_;

public:
    AcademicService(DatabaseManager^ db);

    property DatabaseManager^ Db {
        DatabaseManager^ get() { return db_; }
    }

    // Departments
    List<Department^>^ GetAllDepartments();
    Department^ GetDepartmentById(int deptId);
    bool InsertDepartment(Department^ dept);
    bool UpdateDepartment(Department^ dept);
    bool DeleteDepartment(int deptId);

    // Programmes
    List<Programme^>^ GetAllProgrammes();
    Programme^ GetProgrammeById(int programmeId);
    bool InsertProgramme(Programme^ prog);
    bool UpdateProgramme(Programme^ prog);
    bool DeleteProgramme(int programmeId);

    // Courses
    List<Course^>^ GetAllCourses();
    Course^ GetCourseByCode(String^ courseCode);
    bool InsertCourse(Course^ course);
    bool UpdateCourse(Course^ course);
    bool DeactivateCourse(String^ courseCode);
    bool DeleteCourse(String^ courseCode);

    // Semesters
    List<Semester^>^ GetAllSemesters();
    Semester^ GetSemesterById(int semesterId);
    bool InsertSemester(Semester^ semester);
    bool UpdateSemester(Semester^ semester);

    // Junction tables (for grids, prerequisite checks & curriculum views)
    DataTable^ GetCoursePrerequisites(String^ courseCode);
    DataTable^ GetProgrammeCourses(int programmeId);
};