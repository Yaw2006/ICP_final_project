#include "AcademicService.h"

AcademicService::AcademicService(DatabaseManager^ db) {
    db_ = db;
}

// ---------------------------------------------------------------- Departments
List<Department^>^ AcademicService::GetAllDepartments() {
    List<Department^>^ list = gcnew List<Department^>();
    if (db_ == nullptr) return list;

    DataTable^ dt = db_->Query(
        "SELECT dept_id, name, head_faculty_id "
        "FROM departments ORDER BY name"
    );
    if (dt == nullptr) return list;

    for each (DataRow ^ row in dt->Rows) {
        Department^ d = Department::FromRow(row);
        if (d != nullptr) list->Add(d);
    }
    return list;
}

Department^ AcademicService::GetDepartmentById(int deptId) {
    if (db_ == nullptr) return nullptr;

    DbParams^ p = (gcnew DbParams())->Add("@dept_id", deptId);
    DataTable^ dt = db_->Query(
        "SELECT dept_id, name, head_faculty_id "
        "FROM departments WHERE dept_id = @dept_id",
        p
    );
    if (dt == nullptr || dt->Rows->Count == 0) return nullptr;

    return Department::FromRow(dt->Rows[0]);
}

bool AcademicService::InsertDepartment(Department^ dept) {
    if (db_ == nullptr || dept == nullptr) return false;

    Object^ headParam = dept->HeadFacultyId.HasValue
        ? (Object^)dept->HeadFacultyId.Value
        : nullptr;

    DbParams^ p = (gcnew DbParams())
        ->Add("@name", dept->Name)
        ->Add("@head_faculty_id", headParam);

    int affected = db_->Execute(
        "INSERT INTO departments (name, head_faculty_id) "
        "VALUES (@name, @head_faculty_id)",
        p
    );
    if (affected > 0) {
        dept->DeptId = (int)db_->LastInsertId;
        return true;
    }
    return false;
}

bool AcademicService::UpdateDepartment(Department^ dept) {
    if (db_ == nullptr || dept == nullptr) return false;

    Object^ headParam = dept->HeadFacultyId.HasValue
        ? (Object^)dept->HeadFacultyId.Value
        : nullptr;

    DbParams^ p = (gcnew DbParams())
        ->Add("@dept_id", dept->DeptId)
        ->Add("@name", dept->Name)
        ->Add("@head_faculty_id", headParam);

    return db_->Execute(
        "UPDATE departments SET name = @name, head_faculty_id = @head_faculty_id "
        "WHERE dept_id = @dept_id",
        p
    ) >= 0;
}

bool AcademicService::DeleteDepartment(int deptId) {
    if (db_ == nullptr) return false;
    DbParams^ p = (gcnew DbParams())->Add("@dept_id", deptId);
    return db_->Execute("DELETE FROM departments WHERE dept_id = @dept_id", p) > 0;
}

// ---------------------------------------------------------------- Programmes
List<Programme^>^ AcademicService::GetAllProgrammes() {
    List<Programme^>^ list = gcnew List<Programme^>();
    if (db_ == nullptr) return list;

    DataTable^ dt = db_->Query(
        "SELECT programme_id, dept_id, name, required_credits, duration_years "
        "FROM programmes ORDER BY name"
    );
    if (dt == nullptr) return list;

    for each (DataRow ^ row in dt->Rows) {
        Programme^ p = Programme::FromRow(row);
        if (p != nullptr) list->Add(p);
    }
    return list;
}

Programme^ AcademicService::GetProgrammeById(int programmeId) {
    if (db_ == nullptr) return nullptr;

    DbParams^ p = (gcnew DbParams())->Add("@programme_id", programmeId);
    DataTable^ dt = db_->Query(
        "SELECT programme_id, dept_id, name, required_credits, duration_years "
        "FROM programmes WHERE programme_id = @programme_id",
        p
    );
    if (dt == nullptr || dt->Rows->Count == 0) return nullptr;

    return Programme::FromRow(dt->Rows[0]);
}

bool AcademicService::InsertProgramme(Programme^ prog) {
    if (db_ == nullptr || prog == nullptr) return false;

    DbParams^ p = (gcnew DbParams())
        ->Add("@dept_id", prog->DeptId)
        ->Add("@name", prog->Name)
        ->Add("@required_credits", prog->RequiredCredits)
        ->Add("@duration_years", prog->DurationYears);

    int affected = db_->Execute(
        "INSERT INTO programmes (dept_id, name, required_credits, duration_years) "
        "VALUES (@dept_id, @name, @required_credits, @duration_years)",
        p
    );
    if (affected > 0) {
        prog->ProgrammeId = (int)db_->LastInsertId;
        return true;
    }
    return false;
}

bool AcademicService::UpdateProgramme(Programme^ prog) {
    if (db_ == nullptr || prog == nullptr) return false;

    DbParams^ p = (gcnew DbParams())
        ->Add("@programme_id", prog->ProgrammeId)
        ->Add("@dept_id", prog->DeptId)
        ->Add("@name", prog->Name)
        ->Add("@required_credits", prog->RequiredCredits)
        ->Add("@duration_years", prog->DurationYears);

    return db_->Execute(
        "UPDATE programmes SET dept_id = @dept_id, name = @name, "
        "required_credits = @required_credits, duration_years = @duration_years "
        "WHERE programme_id = @programme_id",
        p
    ) >= 0;
}

bool AcademicService::DeleteProgramme(int programmeId) {
    if (db_ == nullptr) return false;
    DbParams^ p = (gcnew DbParams())->Add("@programme_id", programmeId);
    return db_->Execute("DELETE FROM programmes WHERE programme_id = @programme_id", p) > 0;
}

// ---------------------------------------------------------------- Courses
List<Course^>^ AcademicService::GetAllCourses() {
    List<Course^>^ list = gcnew List<Course^>();
    if (db_ == nullptr) return list;

    DataTable^ dt = db_->Query(
        "SELECT course_code, title, credit_hours, level, dept_id, faculty_id, is_active "
        "FROM courses ORDER BY course_code"
    );
    if (dt == nullptr) return list;

    for each (DataRow ^ row in dt->Rows) {
        Course^ c = Course::FromRow(row);
        if (c != nullptr) list->Add(c);
    }
    return list;
}

Course^ AcademicService::GetCourseByCode(String^ courseCode) {
    if (db_ == nullptr || String::IsNullOrWhiteSpace(courseCode)) return nullptr;

    DbParams^ p = (gcnew DbParams())->Add("@course_code", courseCode);
    DataTable^ dt = db_->Query(
        "SELECT course_code, title, credit_hours, level, dept_id, faculty_id, is_active "
        "FROM courses WHERE course_code = @course_code",
        p
    );
    if (dt == nullptr || dt->Rows->Count == 0) return nullptr;

    return Course::FromRow(dt->Rows[0]);
}

bool AcademicService::InsertCourse(Course^ course) {
    if (db_ == nullptr || course == nullptr) return false;

    Object^ facultyParam = course->FacultyId.HasValue
        ? (Object^)course->FacultyId.Value
        : nullptr;

    DbParams^ p = (gcnew DbParams())
        ->Add("@course_code", course->CourseCode)
        ->Add("@title", course->Title)
        ->Add("@credit_hours", course->CreditHours)
        ->Add("@level", course->Level)
        ->Add("@dept_id", course->DeptId)
        ->Add("@faculty_id", facultyParam)
        ->Add("@is_active", course->IsActive ? 1 : 0);

    return db_->Execute(
        "INSERT INTO courses (course_code, title, credit_hours, level, dept_id, faculty_id, is_active) "
        "VALUES (@course_code, @title, @credit_hours, @level, @dept_id, @faculty_id, @is_active)",
        p
    ) > 0;
}

bool AcademicService::UpdateCourse(Course^ course) {
    if (db_ == nullptr || course == nullptr) return false;

    Object^ facultyParam = course->FacultyId.HasValue
        ? (Object^)course->FacultyId.Value
        : nullptr;

    DbParams^ p = (gcnew DbParams())
        ->Add("@course_code", course->CourseCode)
        ->Add("@title", course->Title)
        ->Add("@credit_hours", course->CreditHours)
        ->Add("@level", course->Level)
        ->Add("@dept_id", course->DeptId)
        ->Add("@faculty_id", facultyParam)
        ->Add("@is_active", course->IsActive ? 1 : 0);

    return db_->Execute(
        "UPDATE courses SET title = @title, credit_hours = @credit_hours, level = @level, "
        "dept_id = @dept_id, faculty_id = @faculty_id, is_active = @is_active "
        "WHERE course_code = @course_code",
        p
    ) >= 0;
}

bool AcademicService::DeactivateCourse(String^ courseCode) {
    if (db_ == nullptr || String::IsNullOrWhiteSpace(courseCode)) return false;

    DbParams^ p = (gcnew DbParams())->Add("@course_code", courseCode);
    return db_->Execute(
        "UPDATE courses SET is_active = 0 WHERE course_code = @course_code",
        p
    ) > 0;
}

bool AcademicService::DeleteCourse(String^ courseCode) {
    if (db_ == nullptr || String::IsNullOrWhiteSpace(courseCode)) return false;

    DbParams^ p = (gcnew DbParams())->Add("@course_code", courseCode);
    return db_->Execute(
        "DELETE FROM courses WHERE course_code = @course_code",
        p
    ) > 0;
}

// ---------------------------------------------------------------- Semesters
List<Semester^>^ AcademicService::GetAllSemesters() {
    List<Semester^>^ list = gcnew List<Semester^>();
    if (db_ == nullptr) return list;

    DataTable^ dt = db_->Query(
        "SELECT semester_id, academic_year, term, max_credits, is_registration_open "
        "FROM semesters ORDER BY semester_id DESC"
    );
    if (dt == nullptr) return list;

    for each (DataRow ^ row in dt->Rows) {
        Semester^ s = Semester::FromRow(row);
        if (s != nullptr) list->Add(s);
    }
    return list;
}

Semester^ AcademicService::GetSemesterById(int semesterId) {
    if (db_ == nullptr) return nullptr;

    DbParams^ p = (gcnew DbParams())->Add("@semester_id", semesterId);
    DataTable^ dt = db_->Query(
        "SELECT semester_id, academic_year, term, max_credits, is_registration_open "
        "FROM semesters WHERE semester_id = @semester_id",
        p
    );
    if (dt == nullptr || dt->Rows->Count == 0) return nullptr;

    return Semester::FromRow(dt->Rows[0]);
}

bool AcademicService::InsertSemester(Semester^ semester) {
    if (db_ == nullptr || semester == nullptr) return false;

    DbParams^ p = (gcnew DbParams())
        ->Add("@academic_year", semester->AcademicYear)
        ->Add("@term", semester->Term)
        ->Add("@max_credits", semester->MaxCredits)
        ->Add("@is_registration_open", semester->IsRegistrationOpen ? 1 : 0);

    int affected = db_->Execute(
        "INSERT INTO semesters (academic_year, term, max_credits, is_registration_open) "
        "VALUES (@academic_year, @term, @max_credits, @is_registration_open)",
        p
    );
    if (affected > 0) {
        semester->SemesterId = (int)db_->LastInsertId;
        return true;
    }
    return false;
}

bool AcademicService::UpdateSemester(Semester^ semester) {
    if (db_ == nullptr || semester == nullptr) return false;

    DbParams^ p = (gcnew DbParams())
        ->Add("@semester_id", semester->SemesterId)
        ->Add("@academic_year", semester->AcademicYear)
        ->Add("@term", semester->Term)
        ->Add("@max_credits", semester->MaxCredits)
        ->Add("@is_registration_open", semester->IsRegistrationOpen ? 1 : 0);

    return db_->Execute(
        "UPDATE semesters SET academic_year = @academic_year, term = @term, "
        "max_credits = @max_credits, is_registration_open = @is_registration_open "
        "WHERE semester_id = @semester_id",
        p
    ) >= 0;
}

// ---------------------------------------------------------------- Junctions
DataTable^ AcademicService::GetCoursePrerequisites(String^ courseCode) {
    if (db_ == nullptr || String::IsNullOrWhiteSpace(courseCode)) return nullptr;

    DbParams^ p = (gcnew DbParams())->Add("@course_code", courseCode);
    return db_->Query(
        "SELECT course_code, prereq_code FROM course_prerequisites WHERE course_code = @course_code",
        p
    );
}

DataTable^ AcademicService::GetProgrammeCourses(int programmeId) {
    if (db_ == nullptr) return nullptr;

    DbParams^ p = (gcnew DbParams())->Add("@programme_id", programmeId);
    return db_->Query(
        "SELECT programme_id, course_code, is_core, recommended_year, recommended_sem "
        "FROM programme_courses WHERE programme_id = @programme_id",
        p
    );
}