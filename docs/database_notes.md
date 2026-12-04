# UARMS Database: Person 2 handoff (Hariel)

## 1. Recreate the database on any machine
Install MySQL 8 (or MariaDB 10.5+), then from the `database/` folder:

    mysql -u root -p < schema.sql      # tables, constraints, indexes, views, triggers
    mysql -u root -p < seed.sql        # demo data (optional)
    mysql -u root -p < app_user.sql    # account the C++ app uses (uarms_app, password set in app_user.sql)

Or restore everything in one step: `mysql -u root -p < uarms_backup.sql`

Demo logins: sysadmin/sysadmin123, admin1/admin123, kmensah/faculty123, aowusu/faculty123, s2024001/student123 (also s2024002, s2023003, s2024004).

## 2. Connect from C++ (Visual Studio)
1. Install **MySQL Connector/C++ 8.x** (legacy JDBC API) from dev.mysql.com.
2. Project > Properties: add the connector `include` folder to *Additional Include Directories* and its `lib64/vs14` folder to *Additional Library Directories*; add `mysqlcppconn.lib` to *Linker > Input*. Copy `mysqlcppconn-*.dll` next to the .exe.
3. Language standard C++17 (uses `std::variant`).
4. Add `DatabaseManager.h/.cpp`; call `DatabaseManager::instance().connect();` once at start-up.
(Linux/Mac: `g++ -std=c++17 *.cpp -lmysqlcppconn`.)

## 3. DatabaseManager quick reference
| Call | Purpose |
|---|---|
| `connect(cfg)` / `disconnect()` / `isConnected()` | connection lifecycle |
| `query(sql, {Param...})` | SELECT, returns `unique_ptr<ResultSet>` (nullptr on error) |
| `execute(sql, {Param...})` | INSERT/UPDATE/DELETE, returns rows affected or -1 |
| `lastInsertId()` | new auto-increment id |
| `beginTransaction() / commit() / rollback()` | multi-step saves |
| `hashPassword(plain)` | SHA-256 hex, same as the seed accounts |
| `lastError()` / `lastErrorCode()` | 1451 = blocked by foreign key, 1062 = duplicate |

`Param` accepts `nullptr`, an `int64_t`/`int`, a `double` or a string. **Always use `?` placeholders, never string concatenation.**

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
- Tested on MariaDB 10.11 with Connector/C++ 1.1; not yet run on MySQL 8 + Connector 8.x on Windows.
