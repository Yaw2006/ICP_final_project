# UARMS Test Checklist

Run on a freshly cloned copy of `main`, with the database rebuilt from `database/uarms_backup.sql`. Mark each row Pass or Fail and note the tester and date. Any Fail goes to the owner listed.

## A. Setup (Hariel)

| # | Test | Expected | Result |
|---|---|---|---|
| A1 | Run `uarms_backup.sql` on a clean MySQL | 14 tables, 5 views created, sample data present | |
| A2 | Copy `db_config.example.h` to `db_config.h`, build `tests/db_smoke_test.cpp` | Prints `connected` and `login ok, role=ADMIN` | |
| A3 | Smoke test delete of CS111 | Refused with error code 1451 | |
| A4 | Smoke test injection string as username | 0 rows returned, no error | |
| A5 | Smoke test transaction rollback | `after rollback rows=0` | |

## B. Login and roles (James)

| # | Test | Expected | Result |
|---|---|---|---|
| B1 | Log in as `admin1` / `admin123` | Admin menu appears | |
| B2 | Log in as `kmensah` / `faculty123` | Faculty menu appears | |
| B3 | Log in as `s2024001` / `student123` | Student menu appears | |
| B4 | Log in with a wrong password | Rejected, no menu | |
| B5 | Student tries to open another student's grades | Not possible or refused | |
| B6 | Faculty tries to grade a course they do not teach | Refused | |

## C. CRUD (James)

| # | Test | Expected | Result |
|---|---|---|---|
| C1 | Admin adds a new student with all admission fields | Saved in `persons` and `students`, login account created | |
| C2 | Add a student with a duplicate index number | Refused with a clear message | |
| C3 | Update a student's phone number | Change visible when read back | |
| C4 | Delete a student | Their enrollments, grades, fees and login are removed too | |
| C5 | Add, read, update a faculty member and an admin staff member | Works for each | |
| C6 | Add, update a department, programme, course | Works for each | |
| C7 | Delete a course that has enrollments | Refused; offers to mark inactive | |
| C8 | Delete a course with no enrollments | Deleted | |

## D. Registration and grading (James)

| # | Test | Expected | Result |
|---|---|---|---|
| D1 | Student registers for a course with prerequisites passed | Enrollment created, status REGISTERED | |
| D2 | Student registers for a course without the prerequisite | Refused with reason | |
| D3 | Student registers beyond the semester credit cap | Refused with reason | |
| D4 | Student registers for the same course twice | Refused | |
| D5 | Student drops a course | Status changes to DROPPED | |
| D6 | Faculty enters a score for an enrolled student | Letter and grade point calculated and saved | |
| D7 | Faculty enters a score of 101 or -5 | Refused | |
| D8 | Faculty corrects a grade | New value saved | |

## E. Reports (James / Yaw)

| # | Test | Expected | Result |
|---|---|---|---|
| E1 | Transcript for `S2024001` | Courses grouped by semester, semester GPA and cumulative GPA correct (check by hand) | |
| E2 | Transcript for a student with no grades | Shows no courses, no crash | |
| E3 | Graduating list for the programme with the demo credit requirement | Qualified students listed with name, GPA and class | |
| E4 | GPA at a class boundary (for example exactly 3.00) | Placed in the right class | |

## F. Fees (James)

| # | Test | Expected | Result |
|---|---|---|---|
| F1 | Admin records a payment | Amount paid and date updated | |
| F2 | Student views their fee balance | Correct balance shown | |

## G. Final package (Yaw)

| # | Check | Result |
|---|---|---|
| G1 | UML diagrams as PDF match the current code and database | |
| G2 | Database diagram included | |
| G3 | All C++ source files included, builds from a fresh clone | |
| G4 | SQL backup script recreates the database on another computer | |
| G5 | Project report included | |
| G6 | Folder named by index number, zipped, uploaded | |
