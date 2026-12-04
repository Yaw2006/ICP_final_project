# UARMS: University Academic Record Management System

CS313 Intermediate Computer Programming, semester project.

A C++ (OOP) application with a MySQL backend that replaces Ashesi University's paper-based student record system. It manages students, faculty, admin staff, departments, programmes, courses, enrollments, grades and fees, and generates transcripts and the graduating list.

**Team:** Yaw (architecture, UML, documentation, integration, packaging), Hariel (database and backend), James (OOP classes, CRUD, menus, reports)

**Deadline:** submission 7 Dec 2026 (team target: 6 Dec). Presentations 8 to 11 Dec 2026.

## Repository layout

| Folder | Contents |
|---|---|
| `uml/` | Use case and class diagrams (PlantUML source, PNG images, combined PDF) |
| `docs/` | System description, database notes, test checklist, project report |
| `database/` | `schema.sql`, `seed.sql`, `app_user.sql`, `uarms_backup.sql`, ERD (PNG, PDF, source) |
| `include/` | C++ header files (`.h`) and `db_config.example.h` |
| `src/` | C++ source files (`.cpp`) |
| `tests/` | Test programs, for example `db_smoke_test.cpp` |

## Design contract

The class diagram in `uml/` is the contract for the whole team. Class names, attributes and relationships in the code and the database tables follow it. If something has to change, tell Yaw so the diagram is updated.

Core classes: `Person` (abstract base) with `Student`, `Faculty` and `AdminStaff` inheriting from it; `UserAccount`, `Department`, `Programme`, `Course`, `Semester`, `Enrollment`, `Grade`, `Fee`, `Transcript`, `GraduatingList`, `DatabaseManager`.

Table and column names for the C++ code are in `docs/database_notes.md`.

## Setup

1. Install MySQL Server (8.x) and MySQL Workbench.
2. Create the database by running these from the `database/` folder:
   ```
   mysql -u root -p < schema.sql
   mysql -u root -p < seed.sql
   mysql -u root -p < app_user.sql
   ```
   `app_user.sql` creates the `uarms_app` account the program uses. Change `change_me` to your own password first. To restore everything in one step instead: `mysql -u root -p < uarms_backup.sql`.
3. Copy `include/db_config.example.h` to `include/db_config.h` and enter your MySQL host, user and password. `db_config.h` is ignored by Git and must never be committed.
4. Install **MySQL Connector/C++ 8.x** (JDBC API) from dev.mysql.com.
   - **Visual Studio:** Project > Properties > C++ > General > Additional Include Directories: add the connector `include` folder and this repo's `include/`. Linker > General > Additional Library Directories: add the connector `lib64/vs14` folder. Linker > Input: add `mysqlcppconn.lib`. Language standard: **C++17**. Copy `mysqlcppconn-*.dll` next to the .exe.
   - **g++ (Linux/Mac):** `g++ -std=c++17 -Iinclude src/*.cpp -lmysqlcppconn`
5. Check the connection: build `tests/db_smoke_test.cpp` together with `src/DatabaseManager.cpp`. It should print `connected` and `login ok, role=ADMIN`.

Demo logins (from `seed.sql`): `admin1`/`admin123`, `kmensah`/`faculty123`, `s2024001`/`student123`.

## Team workflow

1. Never push straight to `main`. Work on your own branch:
   - `yaw/arch-logic`
   - `hariel/db-backend`
   - `james/oop-crud-reports`
2. Start each work session with `git switch main`, `git pull`, then `git switch your-branch` and `git merge main`.
3. Commit small and often with clear messages, for example `Add student CRUD` or `Add transcript GPA calculation`.
4. Open a pull request into `main` when your piece compiles. Check that it builds and connects to MySQL before merging.
5. Never commit passwords. Only `db_config.example.h` with dummy values is committed.
6. If you change a table, column, foreign key or cascade rule, update the `.sql` scripts and `uarms_backup.sql` in the same pull request.

## Schedule

| Date | Milestone |
|---|---|
| Tue 1 Dec | UML, system description and database on `main`. Everyone clones the repo. |
| Wed 2 Dec | `Person` hierarchy in code. Database tested on MySQL 8 + Connector 8.x on Windows. |
| Thu 3 Dec | First integration: CRUD talking to the real database. |
| Fri 4 Dec | All CRUD done and merged. Login and role menus working. |
| Sat 5 Dec | Reports done, full test run (`docs/test_checklist.md`). Code freeze at end of day. |
| Sun 6 Dec | Package the folder named by index number, zip and submit. |

## Final submission checklist

- [ ] UML diagrams (PDF)
- [ ] Database diagram
- [ ] C++ application source code (all files)
- [ ] Backup SQL script that recreates the database on another computer
- [ ] Project report (challenges faced and solutions)
- [ ] Everything in one folder named by index number, zipped, uploaded to Canvas (or a document with a Google Drive link to the zip)
