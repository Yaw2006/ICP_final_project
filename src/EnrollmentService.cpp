#include "EnrollmentService.h"

using namespace System::Globalization;

EnrollmentService::EnrollmentService(DatabaseManager^ db) {
    db_ = db;
}

String^ EnrollmentService::ComputeLetterGrade(double score) {
    if (score >= 80.0) return "A";
    if (score >= 75.0) return "B+";
    if (score >= 70.0) return "B";
    if (score >= 65.0) return "C+";
    if (score >= 60.0) return "C";
    if (score >= 55.0) return "D+";
    if (score >= 50.0) return "D";
    return "F";
}

double EnrollmentService::ComputeGradePoint(double score) {
    if (score >= 80.0) return 4.0;
    if (score >= 75.0) return 3.5;
    if (score >= 70.0) return 3.0;
    if (score >= 65.0) return 2.5;
    if (score >= 60.0) return 2.0;
    if (score >= 55.0) return 1.5;
    if (score >= 50.0) return 1.0;
    return 0.0;
}

int EnrollmentService::GetCourseCredits(String^ courseCode) {
    if (db_ == nullptr || String::IsNullOrWhiteSpace(courseCode)) return 0;

    DbParams^ p = (gcnew DbParams())->Add("@course_code", courseCode->Trim());
    Object^ val = db_->ExecuteScalar(
        "SELECT credit_hours FROM courses WHERE course_code = @course_code AND is_active = 1 LIMIT 1",
        p
    );
    if (val == nullptr || Convert::IsDBNull(val)) return 0;
    return Convert::ToInt32(val, CultureInfo::InvariantCulture);
}

int EnrollmentService::GetSemesterMaxCredits(int semesterId) {
    if (db_ == nullptr || semesterId <= 0) return 18;

    DbParams^ p = (gcnew DbParams())->Add("@semester_id", semesterId);
    Object^ val = db_->ExecuteScalar(
        "SELECT max_credits FROM semesters WHERE semester_id = @semester_id LIMIT 1",
        p
    );
    if (val == nullptr || Convert::IsDBNull(val)) return 18;
    return Convert::ToInt32(val, CultureInfo::InvariantCulture);
}

int EnrollmentService::GetRegisteredCredits(int studentId, int semesterId) {
    if (db_ == nullptr || studentId <= 0 || semesterId <= 0) return 0;

    DbParams^ p = (gcnew DbParams())
        ->Add("@student_id", studentId)
        ->Add("@semester_id", semesterId);

    Object^ val = db_->ExecuteScalar(
        "SELECT COALESCE(SUM(c.credit_hours), 0) "
        "FROM enrollments e "
        "JOIN courses c ON e.course_code = c.course_code "
        "WHERE e.student_id = @student_id AND e.semester_id = @semester_id "
        "AND e.status IN ('REGISTERED', 'ENROLLED', 'COMPLETED')",
        p
    );
    if (val == nullptr || Convert::IsDBNull(val)) return 0;
    return Convert::ToInt32(val, CultureInfo::InvariantCulture);
}

bool EnrollmentService::HasPassedPrerequisites(int studentId, String^ courseCode) {
    if (db_ == nullptr || studentId <= 0 || String::IsNullOrWhiteSpace(courseCode)) return false;

    DbParams^ p = (gcnew DbParams())
        ->Add("@student_id", studentId)
        ->Add("@course_code", courseCode->Trim());

    DataTable^ prereqs = db_->Query(
        "SELECT prereq_course_code FROM course_prerequisites WHERE course_code = @course_code",
        p
    );
    if (prereqs == nullptr) return false;
    if (prereqs->Rows->Count == 0) return true;

    for each (DataRow ^ row in prereqs->Rows) {
        String^ reqCode = Convert::ToString(row["prereq_course_code"])->Trim();
        if (String::IsNullOrEmpty(reqCode)) continue;

        DbParams^ checkParams = (gcnew DbParams())
            ->Add("@student_id", studentId)
            ->Add("@prereq_code", reqCode);

        Object^ passed = db_->ExecuteScalar(
            "SELECT COUNT(*) "
            "FROM enrollments e "
            "JOIN grades g ON e.enrollment_id = g.enrollment_id "
            "WHERE e.student_id = @student_id AND e.course_code = @prereq_code "
            "AND g.grade_point > 0.0",
            checkParams
        );

        int count = (passed == nullptr || Convert::IsDBNull(passed))
            ? 0
            : Convert::ToInt32(passed, CultureInfo::InvariantCulture);
        if (count <= 0) {
            return false;
        }
    }

    return true;
}

bool EnrollmentService::IsFacultyAssignedToCourse(int facultyPersonId, String^ courseCode) {
    if (db_ == nullptr || facultyPersonId <= 0 || String::IsNullOrWhiteSpace(courseCode)) return false;

    DbParams^ p = (gcnew DbParams())
        ->Add("@course_code", courseCode->Trim())
        ->Add("@person_id", facultyPersonId);

    Object^ val = db_->ExecuteScalar(
        "SELECT COUNT(*) FROM courses WHERE course_code = @course_code AND faculty_id = @person_id",
        p
    );
    if (val == nullptr || Convert::IsDBNull(val)) return false;
    return Convert::ToInt32(val, CultureInfo::InvariantCulture) > 0;
}

bool EnrollmentService::EnrollStudent(
    int studentId,
    String^ courseCode,
    int semesterId,
    String^% errorMessage
) {
    errorMessage = String::Empty;
    if (db_ == nullptr || studentId <= 0 || String::IsNullOrWhiteSpace(courseCode) || semesterId <= 0) {
        errorMessage = "Invalid student, course, or semester selection.";
        return false;
    }

    String^ normalizedCode = courseCode->Trim();
    int courseCredits = GetCourseCredits(normalizedCode);
    if (courseCredits <= 0) {
        errorMessage = "Course is inactive or does not exist.";
        return false;
    }

    // Check duplicate active enrollment in the same semester
    DbParams^ dupParams = (gcnew DbParams())
        ->Add("@student_id", studentId)
        ->Add("@course_code", normalizedCode)
        ->Add("@semester_id", semesterId);

    Object^ dupVal = db_->ExecuteScalar(
        "SELECT COUNT(*) FROM enrollments "
        "WHERE student_id = @student_id AND course_code = @course_code AND semester_id = @semester_id "
        "AND status <> 'DROPPED'",
        dupParams
    );
    int dupCount = (dupVal == nullptr || Convert::IsDBNull(dupVal))
        ? 0
        : Convert::ToInt32(dupVal, CultureInfo::InvariantCulture);
    if (dupCount > 0) {
        errorMessage = "Student is already enrolled in this course for the selected semester.";
        return false;
    }

    // Check prerequisite completion
    if (!HasPassedPrerequisites(studentId, normalizedCode)) {
        errorMessage = "Prerequisite course(s) not yet completed.";
        return false;
    }

    // Check semester max credit cap
    int currentCredits = GetRegisteredCredits(studentId, semesterId);
    int maxCredits = GetSemesterMaxCredits(semesterId);
    if (currentCredits + courseCredits > maxCredits) {
        errorMessage = String::Format(
            "Credit limit exceeded ({0}/{1} credits registered; course requires {2}).",
            currentCredits,
            maxCredits,
            courseCredits
        );
        return false;
    }

    DbParams^ insertParams = (gcnew DbParams())
        ->Add("@student_id", studentId)
        ->Add("@course_code", normalizedCode)
        ->Add("@semester_id", semesterId)
        ->Add("@status", "REGISTERED")
        ->Add("@registered_on", DateTime::Today);

    int affected = db_->Execute(
        "INSERT INTO enrollments (student_id, course_code, semester_id, status, registered_on) "
        "VALUES (@student_id, @course_code, @semester_id, @status, @registered_on)",
        insertParams
    );

    if (affected <= 0) {
        errorMessage = db_->LastError;
        return false;
    }

    return true;
}

bool EnrollmentService::DropEnrollment(int enrollmentId, String^% errorMessage) {
    errorMessage = String::Empty;
    if (db_ == nullptr || enrollmentId <= 0) {
        errorMessage = "Invalid enrollment ID.";
        return false;
    }

    DbParams^ p = (gcnew DbParams())->Add("@enrollment_id", enrollmentId);
    int affected = db_->Execute(
        "UPDATE enrollments SET status = 'DROPPED' WHERE enrollment_id = @enrollment_id",
        p
    );

    if (affected <= 0) {
        errorMessage = String::IsNullOrWhiteSpace(db_->LastError)
            ? "Enrollment could not be dropped."
            : db_->LastError;
        return false;
    }

    return true;
}

List<Enrollment^>^ EnrollmentService::GetEnrollmentsByStudent(int studentId) {
    List<Enrollment^>^ list = gcnew List<Enrollment^>();
    if (db_ == nullptr || studentId <= 0) return list;

    DbParams^ p = (gcnew DbParams())->Add("@student_id", studentId);
    DataTable^ dt = db_->Query(
        "SELECT enrollment_id, student_id, course_code, semester_id, status, registered_on "
        "FROM enrollments WHERE student_id = @student_id ORDER BY enrollment_id DESC",
        p
    );

    if (dt == nullptr) return list;
    for each (DataRow ^ row in dt->Rows) {
        Enrollment^ item = Enrollment::FromRow(row);
        if (item != nullptr) list->Add(item);
    }
    return list;
}

List<Enrollment^>^ EnrollmentService::GetEnrollmentsBySemester(int semesterId) {
    List<Enrollment^>^ list = gcnew List<Enrollment^>();
    if (db_ == nullptr || semesterId <= 0) return list;

    DbParams^ p = (gcnew DbParams())->Add("@semester_id", semesterId);
    DataTable^ dt = db_->Query(
        "SELECT enrollment_id, student_id, course_code, semester_id, status, registered_on "
        "FROM enrollments WHERE semester_id = @semester_id ORDER BY course_code, student_id",
        p
    );

    if (dt == nullptr) return list;
    for each (DataRow ^ row in dt->Rows) {
        Enrollment^ item = Enrollment::FromRow(row);
        if (item != nullptr) list->Add(item);
    }
    return list;
}

DataTable^ EnrollmentService::GetCourseRoster(String^ courseCode, int semesterId) {
    if (db_ == nullptr || String::IsNullOrWhiteSpace(courseCode) || semesterId <= 0) return nullptr;

    DbParams^ p = (gcnew DbParams())
        ->Add("@course_code", courseCode->Trim())
        ->Add("@semester_id", semesterId);

    return db_->Query(
        "SELECT e.enrollment_id, e.student_id, s.student_index, "
        "CONCAT(p.first_name, ' ', p.last_name) AS student_name, "
        "e.course_code, e.semester_id, e.status, g.score, g.letter, g.grade_point "
        "FROM enrollments e "
        "JOIN students s ON e.student_id = s.person_id "
        "JOIN persons p ON s.person_id = p.person_id "
        "LEFT JOIN grades g ON e.enrollment_id = g.enrollment_id "
        "WHERE e.course_code = @course_code AND e.semester_id = @semester_id AND e.status <> 'DROPPED' "
        "ORDER BY s.student_index",
        p
    );
}

bool EnrollmentService::RecordGrade(
    int enrollmentId,
    double score,
    int graderPersonId,
    String^% errorMessage
) {
    errorMessage = String::Empty;
    if (db_ == nullptr || enrollmentId <= 0) {
        errorMessage = "Invalid enrollment record.";
        return false;
    }

    if (score < 0.0 || score > 100.0) {
        errorMessage = "Score must be between 0 and 100.";
        return false;
    }

    // Verify enrollment exists and check teaching-faculty assignment when graderPersonId > 0
    DbParams^ enrParams = (gcnew DbParams())->Add("@enrollment_id", enrollmentId);
    DataTable^ enrDt = db_->Query(
        "SELECT course_code FROM enrollments WHERE enrollment_id = @enrollment_id LIMIT 1",
        enrParams
    );
    if (enrDt == nullptr || enrDt->Rows->Count == 0) {
        errorMessage = "Enrollment record not found.";
        return false;
    }

    DataRow^ enrRow = enrDt->Rows[0];
    String^ courseCode = Convert::ToString(enrRow["course_code"]);
    if (graderPersonId > 0 && !IsFacultyAssignedToCourse(graderPersonId, courseCode)) {
        errorMessage = "Faculty member is not assigned to teach this course.";
        return false;
    }

    String^ letter = ComputeLetterGrade(score);
    double gradePoint = ComputeGradePoint(score);

    DbParams^ existsParams = (gcnew DbParams())->Add("@enrollment_id", enrollmentId);
    Object^ existingCountObj = db_->ExecuteScalar(
        "SELECT COUNT(*) FROM grades WHERE enrollment_id = @enrollment_id",
        existsParams
    );
    int existingCount = (existingCountObj == nullptr || Convert::IsDBNull(existingCountObj))
        ? 0
        : Convert::ToInt32(existingCountObj, CultureInfo::InvariantCulture);

    if (!db_->BeginTransaction()) {
        errorMessage = db_->LastError;
        return false;
    }

    DbParams^ gradeParams = (gcnew DbParams())
        ->Add("@enrollment_id", enrollmentId)
        ->Add("@score", score)
        ->Add("@letter", letter)
        ->Add("@grade_point", gradePoint)
        ->Add("@graded_by", graderPersonId > 0 ? (Object^)graderPersonId : nullptr)
        ->Add("@graded_at", DateTime::Now);

    int affected = 0;
    if (existingCount > 0) {
        affected = db_->Execute(
            "UPDATE grades SET score = @score, letter = @letter, grade_point = @grade_point, "
            "graded_by = @graded_by, graded_at = @graded_at "
            "WHERE enrollment_id = @enrollment_id",
            gradeParams
        );
    }
    else {
        affected = db_->Execute(
            "INSERT INTO grades (enrollment_id, score, letter, grade_point, graded_by, graded_at) "
            "VALUES (@enrollment_id, @score, @letter, @grade_point, @graded_by, @graded_at)",
            gradeParams
        );
    }

    if (affected <= 0) {
        db_->Rollback();
        errorMessage = db_->LastError;
        return false;
    }

    if (!db_->Commit()) {
        db_->Rollback();
        errorMessage = db_->LastError;
        return false;
    }

    return true;
}

Grade^ EnrollmentService::GetGradeByEnrollment(int enrollmentId) {
    if (db_ == nullptr || enrollmentId <= 0) return nullptr;

    DbParams^ p = (gcnew DbParams())->Add("@enrollment_id", enrollmentId);
    DataTable^ dt = db_->Query(
        "SELECT grade_id, enrollment_id, score, letter, grade_point, graded_by, graded_at "
        "FROM grades WHERE enrollment_id = @enrollment_id LIMIT 1",
        p
    );
    if (dt == nullptr || dt->Rows->Count == 0) return nullptr;
    return Grade::FromRow(dt->Rows[0]);
}

DataTable^ EnrollmentService::GetStudentTranscript(int studentId) {
    if (db_ == nullptr || studentId <= 0) return nullptr;

    DbParams^ p = (gcnew DbParams())->Add("@student_id", studentId);
    return db_->Query(
        "SELECT * FROM v_transcript WHERE student_id = @student_id ORDER BY semester_id, course_code",
        p
    );
}

DataTable^ EnrollmentService::GetStudentSemesterGpa(int studentId) {
    if (db_ == nullptr || studentId <= 0) return nullptr;

    DbParams^ p = (gcnew DbParams())->Add("@student_id", studentId);
    return db_->Query(
        "SELECT * FROM v_semester_gpa WHERE student_id = @student_id ORDER BY semester_id",
        p
    );
}

DataTable^ EnrollmentService::GetStudentCgpa(int studentId) {
    if (db_ == nullptr || studentId <= 0) return nullptr;

    DbParams^ p = (gcnew DbParams())->Add("@student_id", studentId);
    return db_->Query(
        "SELECT * FROM v_student_cgpa WHERE student_id = @student_id",
        p
    );
}

DataTable^ EnrollmentService::GetGraduatingCandidates(int programmeId, int minCredits) {
    if (db_ == nullptr) return nullptr;

    DbParams^ p = (gcnew DbParams())
        ->Add("@programme_id", programmeId)
        ->Add("@min_credits", minCredits);

    return db_->Query(
        "SELECT * FROM v_graduating "
        "WHERE (@programme_id <= 0 OR programme_id = @programme_id)",
        p
    );
}