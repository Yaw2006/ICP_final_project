/**
 * @file    DbSmokeTest.h
 * @brief   One-call check that the database layer works. Not part of the real application.
 * @author  Hariel (Person 2)
 *
 * Usage (e.g. from a temporary button click):
 *     MessageBox::Show(DbSmokeTest::Run());
 * Expected: connected / login ok, role=ADMIN / delete refused with code 1451 /
 *           injection rows=0 / transaction rolled back (0 rows).
 * Needs the demo data from database/seed.sql.
 */
#pragma once
#include "DatabaseManager.h"

public ref class DbSmokeTest {
public:
    static String^ Run() {
        System::Text::StringBuilder^ sb = gcnew System::Text::StringBuilder();
        DatabaseManager^ db = DatabaseManager::Instance;

        if (!db->Connect()) return "CONNECT FAIL: " + db->LastError;
        sb->AppendLine("connected");

        // 1. login with parameters + hashed password
        DbParams^ lp = gcnew DbParams();
        lp->Add("@u", "admin1")->Add("@h", db->HashPassword("admin123"));
        DataTable^ dt = db->Query(
            "SELECT role FROM v_login WHERE username=@u AND password_hash=@h AND is_active=1", lp);
        if (dt != nullptr && dt->Rows->Count == 1)
            sb->AppendLine("login ok, role=" + dt->Rows[0]["role"]->ToString());
        else
            sb->AppendLine("LOGIN FAIL " + db->LastError);

        // 2. integrity: course with enrollments must not be deletable
        DbParams^ cp = gcnew DbParams();
        cp->Add("@c", "CS111");
        int n = db->Execute("DELETE FROM courses WHERE course_code=@c", cp);
        sb->AppendLine("delete course with enrollments -> " + n + ", code=" + db->LastErrorCode);

        // 3. injection text is treated as plain text
        DbParams^ ip = gcnew DbParams();
        ip->Add("@u", "x' OR '1'='1");
        DataTable^ bad = db->Query("SELECT * FROM v_login WHERE username=@u", ip);
        sb->AppendLine("injection rows=" + (bad == nullptr ? -1 : bad->Rows->Count));

        // 4. transaction rollback
        db->BeginTransaction();
        DbParams^ dp = gcnew DbParams();
        dp->Add("@n", "Temp Dept");
        db->Execute("INSERT INTO departments(name) VALUES(@n)", dp);
        sb->AppendLine("inserted id=" + db->LastInsertId);
        db->Rollback();
        Object^ cnt = db->ExecuteScalar("SELECT COUNT(*) FROM departments WHERE name=@n", dp);
        sb->AppendLine("after rollback rows=" + cnt);

        return sb->ToString();
    }
};
