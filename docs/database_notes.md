# UARMS Database: Person 2 handoff (Hariel)

## 1. Recreate the database on any machine
Start MySQL in XAMPP (or any MySQL 8 / MariaDB 10.4+), then from the `database/` folder:

    mysql -u root -p < schema.sql      # tables, constraints, indexes, views, triggers
    mysql -u root -p < seed.sql        # demo data (optional)
    mysql -u root -p < app_user.sql    # account the C++ app uses (uarms_app, password set in app_user.sql)

| A2 | Copy `db_config.example.h` to `db_config.h`, add `tests/DbSmokeTest.h` to a test project and run `DbSmokeTest::Run()` | Prints `connected` and `login ok, role=ADMIN` | |

Demo logins: sysadmin/sysadmin123, admin1/admin123, kmensah/faculty123, aowusu/faculty123, s2024001/student123 (also s2024002, s2023003, s2024004).

## 2. Connect from the Visual C++ project (as in the Week 11 lecture)
The project is a **CLR Empty Project (.NET Framework)** with Windows Forms. The database layer uses `MySql.Data.dll` (Connector/NET).
1. Reference `MySql.Data.dll` (Solution Explorer > References > Add Reference > Browse).
2. Add the repo's `include/` folder to Project > Properties > C/C++ > General > Additional Include Directories.
3. Copy `include/db_config.example.h` to `include/db_config.h` and set your MySQL details (git-ignored).
4. Add `src/DatabaseManager.cpp` to the project; `#include "DatabaseManager.h"` where needed.
5. Call `DatabaseManager::Instance->Connect()` once at start-up (for example in the login form's Load event).
6. Optional check: `MessageBox::Show(DbSmokeTest::Run());` (include `tests/DbSmokeTest.h`).

## 3. DatabaseManager quick reference (C++/CLI: `^` handles and `gcnew`)
| Call | Purpose |
|---|---|
| `DatabaseManager::Instance` | the shared object (`DatabaseManager^ db = DatabaseManager::Instance;`) |
| `Connect()` / `Disconnect()` / `IsConnected()` | connection lifecycle |
| `Query(sql, params)` | SELECT, returns a `DataTable^` (nullptr on error); `dgv->DataSource = dt;` |
| `Execute(sql, params)` | INSERT/UPDATE/DELETE, returns rows affected or -1 |
| `ExecuteScalar(sql, params)` | one value, e.g. `COUNT(*)` |
| `LastInsertId` | new auto-increment id after an INSERT |
| `BeginTransaction() / Commit() / Rollback()` | multi-step saves |
| `HashPassword(plain)` | SHA-256 hex, same as the seed accounts |
| `LastError` / `LastErrorCode` | 1451 = blocked by foreign key, 1062 = duplicate |

Parameters: `DbParams^ p = gcnew DbParams(); p->Add("@name", value)->Add("@id", 5);` (`nullptr` = SQL NULL).
**Always use `@parameters`, never string concatenation.**

Example: add a student (two tables, one transaction)

    DatabaseManager^ db = DatabaseManager::Instance;
    db->BeginTransaction();
    DbParams^ a = gcnew DbParams();
    a->Add("@fn", first)->Add("@ln", last)->Add("@dob", dob)->Add("@g", gender)->Add("@em", email);
    if (db->Execute("INSERT INTO persons(first_name,last_name,date_of_birth,gender,email) "
                    "VALUES(@fn,@ln,@dob,@g,@em)", a) < 0) { db->Rollback(); MessageBox::Show(db->LastError); return; }
    long long id = db->LastInsertId;
    DbParams^ b = gcnew DbParams();
    b->Add("@id", id)->Add("@idx", index)->Add("@pg", programmeId)->Add("@ad", admission)->Add("@yg", yearGroup);
    if (db->Execute("INSERT INTO students(person_id,student_index,programme_id,admission_date,year_group) "
                    "VALUES(@id,@idx,@pg,@ad,@yg)", b) < 0) { db->Rollback(); MessageBox::Show(db->LastError); return; }
    db->Commit();

## 4. Table and column names (for Persons 1, 3, 4)
- Inheritance: `persons` holds the Person attributes. `students`, `faculty`, `admin_staff` use `person_id` as PK and FK to `persons`. Insert the person first, then the subclass row (use a transaction + `lastInsertId()`).
- `faculty.academic_rank` (not `rank`, a reserved word). `courses.course_code` is the PK and a string.
- `user_accounts.role`: STUDENT / FACULTY / ADMIN / SYSADMIN. Login: `SELECT ... FROM v_login WHERE username=?`, compare `password_hash` with `hashPassword(input)`, check `is_active`.
- Class list for a course: `enrollments` joined to `students`/`persons` filtered by `(course_code, semester_id)`.
- Views ready for reports: `v_transcript` (one line per graded course), `v_semester_gpa`, `v_student_cgpa`, `v_graduating` (qualified students, CGPA, class).
- Classification bands in `v_graduating`: First >= 3.60, Second Upper >= 3.00, Second Lower >= 2.50, Third >= 2.00, else Pass. Confirm against Ashesi policy and edit the CASE if needed.

## 5. Data integrity rules (for the project report)
| Action | Result | Rule |
|---|---|---|
| Delete a course that has enrollments | **Refused** (error 1451) | `enrollments.course_code` ON DELETE RESTRICT; app offers `is_active = 0` |
| Delete a semester / department / programme in use | Refused | RESTRICT |
| Delete a student | Their enrollments, grades, fees and login account are deleted | CASCADE chain |
| Delete a faculty member | Courses and department head become NULL; grades keep the score | SET NULL |
| Duplicate enrollment, duplicate index number | Refused | UNIQUE keys |
| Score outside 0-100, negative fees | Refused | CHECK constraints |
| Course as its own prerequisite | Refused | trigger |

## 6. Scalability notes
Every FK column is indexed; composite indexes serve class lists `(course_code, semester_id)` and programme filters `(programme_id, year_group)`; `student_index` and `email` are UNIQUE-indexed; lookups use keys, not table scans.

## 7. Known limits (be honest in the demo)
- Passwords use unsalted SHA-256. Fine for the course; real systems should use bcrypt/argon2 with a salt.
- Prerequisite, credit-cap and "only the teaching faculty may grade" checks are enforced in C++ (Person 3), not by the database.
- The SQL scripts were tested on MariaDB 10.11 (the database XAMPP ships). The C++/CLI `DatabaseManager` has NOT yet been compiled in Visual Studio: build it and run `DbSmokeTest::Run()` first.
