#include "AuthService.h"

AuthService::AuthService(DatabaseManager^ db) {
    db_ = db;
}

UserAccount^ AuthService::Login(String^ username, String^ plainPassword) {
    if (db_ == nullptr || String::IsNullOrWhiteSpace(username) || plainPassword == nullptr) {
        return nullptr;
    }

    String^ hash = db_->HashPassword(plainPassword);
    if (String::IsNullOrEmpty(hash)) {
        return nullptr;
    }

    DbParams^ p = (gcnew DbParams())
        ->Add("@username", username->Trim())
        ->Add("@password_hash", hash);

    DataTable^ dt = db_->Query(
        "SELECT account_id, person_id, username, password_hash, role, is_active "
        "FROM v_login "
        "WHERE username = @username AND password_hash = @password_hash AND is_active = 1 "
        "LIMIT 1",
        p
    );

    if (dt == nullptr || dt->Rows->Count == 0) {
        return nullptr;
    }

    return UserAccount::FromRow(dt->Rows[0]);
}

UserAccount^ AuthService::GetAccountByUsername(String^ username) {
    if (db_ == nullptr || String::IsNullOrWhiteSpace(username)) {
        return nullptr;
    }

    DbParams^ p = (gcnew DbParams())->Add("@username", username->Trim());
    DataTable^ dt = db_->Query(
        "SELECT account_id, person_id, username, password_hash, role, is_active, created_at "
        "FROM user_accounts WHERE username = @username LIMIT 1",
        p
    );

    if (dt == nullptr || dt->Rows->Count == 0) {
        return nullptr;
    }

    return UserAccount::FromRow(dt->Rows[0]);
}

bool AuthService::SetAccountActive(int accountId, bool isActive) {
    if (db_ == nullptr) return false;

    DbParams^ p = (gcnew DbParams())
        ->Add("@account_id", accountId)
        ->Add("@is_active", isActive ? 1 : 0);

    return db_->Execute(
        "UPDATE user_accounts SET is_active = @is_active WHERE account_id = @account_id",
        p
    ) >= 0;
}

bool AuthService::ChangePassword(int accountId, String^ newPlainPassword) {
    if (db_ == nullptr || newPlainPassword == nullptr) return false;

    String^ hash = db_->HashPassword(newPlainPassword);
    if (String::IsNullOrEmpty(hash)) return false;

    DbParams^ p = (gcnew DbParams())
        ->Add("@account_id", accountId)
        ->Add("@password_hash", hash);

    return db_->Execute(
        "UPDATE user_accounts SET password_hash = @password_hash WHERE account_id = @account_id",
        p
    ) >= 0;
}

bool AuthService::RegisterStudentAccount(
    Person^ person,
    Student^ student,
    String^ username,
    String^ plainPassword
) {
    if (db_ == nullptr || person == nullptr || student == nullptr ||
        String::IsNullOrWhiteSpace(username) || plainPassword == nullptr) {
        return false;
    }

    String^ hash = db_->HashPassword(plainPassword);
    if (String::IsNullOrEmpty(hash)) return false;

    if (!db_->BeginTransaction()) return false;

    DbParams^ personParams = (gcnew DbParams())
        ->Add("@first_name", person->FirstName)
        ->Add("@last_name", person->LastName)
        ->Add("@date_of_birth", person->DateOfBirth)
        ->Add("@gender", person->Gender)
        ->Add("@email", person->Email)
        ->Add("@phone", person->Phone)
        ->Add("@address", person->Address)
        ->Add("@nationality", person->Nationality);

    if (db_->Execute(
        "INSERT INTO persons (first_name, last_name, date_of_birth, gender, email, phone, address, nationality) "
        "VALUES (@first_name, @last_name, @date_of_birth, @gender, @email, @phone, @address, @nationality)",
        personParams
    ) <= 0) {
        db_->Rollback();
        return false;
    }

    int newPersonId = (int)db_->LastInsertId;
    person->PersonId = newPersonId;
    student->PersonId = newPersonId;

    DbParams^ studentParams = (gcnew DbParams())
        ->Add("@person_id", newPersonId)
        ->Add("@student_index", student->StudentIndex)
        ->Add("@programme_id", student->ProgrammeId)
        ->Add("@admission_date", student->AdmissionDate)
        ->Add("@year_group", student->YearGroup)
        ->Add("@guardian_name", student->GuardianName)
        ->Add("@guardian_phone", student->GuardianPhone)
        ->Add("@previous_school", student->PreviousSchool);

    if (db_->Execute(
        "INSERT INTO students (person_id, student_index, programme_id, admission_date, year_group, guardian_name, guardian_phone, previous_school) "
        "VALUES (@person_id, @student_index, @programme_id, @admission_date, @year_group, @guardian_name, @guardian_phone, @previous_school)",
        studentParams
    ) <= 0) {
        db_->Rollback();
        return false;
    }

    DbParams^ acctParams = (gcnew DbParams())
        ->Add("@person_id", newPersonId)
        ->Add("@username", username->Trim())
        ->Add("@password_hash", hash)
        ->Add("@role", "STUDENT")
        ->Add("@is_active", 1);

    if (db_->Execute(
        "INSERT INTO user_accounts (person_id, username, password_hash, role, is_active) "
        "VALUES (@person_id, @username, @password_hash, @role, @is_active)",
        acctParams
    ) <= 0) {
        db_->Rollback();
        return false;
    }

    if (!db_->Commit()) {
        db_->Rollback();
        return false;
    }

    return true;
}

bool AuthService::RegisterFacultyAccount(
    Person^ person,
    Faculty^ faculty,
    String^ username,
    String^ plainPassword
) {
    if (db_ == nullptr || person == nullptr || faculty == nullptr ||
        String::IsNullOrWhiteSpace(username) || plainPassword == nullptr) {
        return false;
    }

    String^ hash = db_->HashPassword(plainPassword);
    if (String::IsNullOrEmpty(hash)) return false;

    if (!db_->BeginTransaction()) return false;

    DbParams^ personParams = (gcnew DbParams())
        ->Add("@first_name", person->FirstName)
        ->Add("@last_name", person->LastName)
        ->Add("@date_of_birth", person->DateOfBirth)
        ->Add("@gender", person->Gender)
        ->Add("@email", person->Email)
        ->Add("@phone", person->Phone)
        ->Add("@address", person->Address)
        ->Add("@nationality", person->Nationality);

    if (db_->Execute(
        "INSERT INTO persons (first_name, last_name, date_of_birth, gender, email, phone, address, nationality) "
        "VALUES (@first_name, @last_name, @date_of_birth, @gender, @email, @phone, @address, @nationality)",
        personParams
    ) <= 0) {
        db_->Rollback();
        return false;
    }

    int newPersonId = (int)db_->LastInsertId;
    person->PersonId = newPersonId;
    faculty->PersonId = newPersonId;

    DbParams^ facParams = (gcnew DbParams())
        ->Add("@person_id", newPersonId)
        ->Add("@staff_id", faculty->StaffId)
        ->Add("@dept_id", faculty->DeptId)
        ->Add("@academic_rank", faculty->AcademicRank)
        ->Add("@qualification", faculty->Qualification)
        ->Add("@hire_date", faculty->HireDate);

    if (db_->Execute(
        "INSERT INTO faculty (person_id, staff_id, dept_id, academic_rank, qualification, hire_date) "
        "VALUES (@person_id, @staff_id, @dept_id, @academic_rank, @qualification, @hire_date)",
        facParams
    ) <= 0) {
        db_->Rollback();
        return false;
    }

    DbParams^ acctParams = (gcnew DbParams())
        ->Add("@person_id", newPersonId)
        ->Add("@username", username->Trim())
        ->Add("@password_hash", hash)
        ->Add("@role", "FACULTY")
        ->Add("@is_active", 1);

    if (db_->Execute(
        "INSERT INTO user_accounts (person_id, username, password_hash, role, is_active) "
        "VALUES (@person_id, @username, @password_hash, @role, @is_active)",
        acctParams
    ) <= 0) {
        db_->Rollback();
        return false;
    }

    if (!db_->Commit()) {
        db_->Rollback();
        return false;
    }

    return true;
}

bool AuthService::RegisterAdminStaffAccount(
    Person^ person,
    AdminStaff^ staff,
    String^ username,
    String^ plainPassword,
    String^ role
) {
    if (db_ == nullptr || person == nullptr || staff == nullptr ||
        String::IsNullOrWhiteSpace(username) || plainPassword == nullptr) {
        return false;
    }

    String^ normalizedRole = String::IsNullOrWhiteSpace(role)
        ? "ADMIN"
        : role->Trim()->ToUpperInvariant();
    if (normalizedRole != "ADMIN" && normalizedRole != "SYSADMIN") {
        return false;
    }

    String^ hash = db_->HashPassword(plainPassword);
    if (String::IsNullOrEmpty(hash)) return false;

    if (!db_->BeginTransaction()) return false;

    DbParams^ personParams = (gcnew DbParams())
        ->Add("@first_name", person->FirstName)
        ->Add("@last_name", person->LastName)
        ->Add("@date_of_birth", person->DateOfBirth)
        ->Add("@gender", person->Gender)
        ->Add("@email", person->Email)
        ->Add("@phone", person->Phone)
        ->Add("@address", person->Address)
        ->Add("@nationality", person->Nationality);

    if (db_->Execute(
        "INSERT INTO persons (first_name, last_name, date_of_birth, gender, email, phone, address, nationality) "
        "VALUES (@first_name, @last_name, @date_of_birth, @gender, @email, @phone, @address, @nationality)",
        personParams
    ) <= 0) {
        db_->Rollback();
        return false;
    }

    int newPersonId = (int)db_->LastInsertId;
    person->PersonId = newPersonId;
    staff->PersonId = newPersonId;

    DbParams^ staffParams = (gcnew DbParams())
        ->Add("@person_id", newPersonId)
        ->Add("@staff_id", staff->StaffId)
        ->Add("@position", staff->Position)
        ->Add("@hire_date", staff->HireDate);

    if (db_->Execute(
        "INSERT INTO admin_staff (person_id, staff_id, position, hire_date) "
        "VALUES (@person_id, @staff_id, @position, @hire_date)",
        staffParams
    ) <= 0) {
        db_->Rollback();
        return false;
    }

    DbParams^ acctParams = (gcnew DbParams())
        ->Add("@person_id", newPersonId)
        ->Add("@username", username->Trim())
        ->Add("@password_hash", hash)
        ->Add("@role", normalizedRole)
        ->Add("@is_active", 1);

    if (db_->Execute(
        "INSERT INTO user_accounts (person_id, username, password_hash, role, is_active) "
        "VALUES (@person_id, @username, @password_hash, @role, @is_active)",
        acctParams
    ) <= 0) {
        db_->Rollback();
        return false;
    }

    if (!db_->Commit()) {
        db_->Rollback();
        return false;
    }

    return true;
}