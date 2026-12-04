# UARMS: University Academic Record Management System

CS313 Intermediate Computer Programming, semester project.

A C++ (OOP) application with a MySQL backend that replaces Ashesi University's paper-based student record system. It manages students, faculty and admin staff, departments, programmes, courses, enrollments, grades and fees, and generates transcripts and graduating lists.

**Team:** Yaw, Hariel, James
**Team submission target:** Sun 6 Dec 2026 (official deadline: 7 Dec 2026). Presentations: 8-11 Dec 2026.

## Who owns what

| Person | Area | Main deliverables |
|---|---|---|
| Yaw | Architecture, integration, packaging | UML use case and class diagrams, system description, test checklist, project report, final submission folder |
| Hariel | Database and backend | ERD, MySQL schema/seed/backup scripts, C++ database connection wrapper (`DatabaseManager`), integrity rules |
| James | OOP, CRUD, application flow | Class hierarchy (`Person` base class), CRUD mapped to MySQL, login and menus, reports (transcripts, graduating list) |

## Repository layout

```
uml/        UML sources (.puml) and exported diagrams (PNG/PDF)
database/   MySQL scripts: schema, seed data, final backup, ERD image
include/    C++ headers (.h)
src/        C++ implementation (.cpp)
docs/       System description, project report, notes
```

## Design contract

The class diagram in `uml/` is the contract for the whole team. Class names, attributes and relationships in the code and the database must follow it. If something needs to change, tell Yaw so the diagram stays in sync.

Entities: Person (abstract) with Student, Faculty and AdminStaff; UserAccount and Role; Department, Programme, Course, Semester, Enrollment, Grade, Fee; Transcript and GraduatingList (reports); DatabaseManager.

## Setup

1. Install MySQL Server and MySQL Workbench.
2. Create the database by running `database/schema.sql`, then `database/seed.sql` for test data, then `database/app_user.sql` (creates the `uarms_app` account the program uses; change `change_me` to your own password first).
3. Copy `include/db_config.example.h` to `include/db_config.h` and enter your own MySQL host, user and password. `db_config.h` is ignored by Git and must never be committed.
4. Install **MySQL Connector/C++ 8.x** (JDBC API) from dev.mysql.com.
   - Visual Studio: Project > Properties > C++ > General > Additional Include Directories: add the connector `include` folder and this repo's `include/`. Linker > General > Additional Library Directories: add the connector `lib64/vs14` folder. Linker > Input: add `mysqlcppconn.lib`. Language standard: **C++17**. Copy `mysqlcppconn-*.dll` next to the .exe.
   - g++ (Linux/Mac): `g++ -std=c++17 -Iinclude src/*.cpp -lmysqlcppconn`
5. Check the connection: build `tests/db_smoke_test.cpp` together with `src/DatabaseManager.cpp`. It should print `connected` and `login ok, role=ADMIN`.

Demo logins (from seed.sql): admin1/admin123, kmensah/faculty123, s2024001/student123. Table and column names for the team are in `docs/database_notes.md`.

## Git workflow

1. Never push directly to `main`.
2. Work on your own branch: `yaw/arch-logic`, `hariel/db-backend`, `james/oop-crud-reports`.
3. Start each work session with `git switch main`, `git pull`, then switch back to your branch and run `git merge main`.
4. Commit small and often, with clear messages (for example, "Add Student CRUD").
5. Open a pull request into `main` when your piece compiles. Another teammate checks that it builds before it is merged.
6. If you change a table, update the SQL scripts in `database/` in the same branch.
7. Never commit passwords or local config files.

## Timeline

| Date | Milestone |
|---|---|
| Tue 1 Dec | Repo set up, UML and system description on `main` |
| Wed 2 Dec | Schema v1 and `DatabaseManager` interface agreed; `Person` hierarchy started |
| Thu 3 Dec | Wrapper working end to end with seed data; Student CRUD; first integration |
| Fri 4 Dec | All CRUD, login and menus; integrity rules; everything merged and compiling |
| Sat 5 Dec | Reports done, full testing, ERD and SQL backup exported; code freeze at end of day |
| Sun 6 Dec | Project report finished, final folder packaged and submitted |

## Final submission checklist

One folder named by your index number, zipped:

- [ ] UML diagrams (PDF)
- [ ] Database diagram
- [ ] C++ source code (all files)
- [ ] MySQL backup script that recreates the database on another computer
- [ ] Brief project report (challenges faced and solutions)
