-- =====================================================================
-- UARMS : University Academic Record Management System
-- File   : 01_uarms_schema.sql   (schema, constraints, indexes, views)
-- Author : Hariel (Person 2, Database Engineer)
-- Target : MySQL 8.x (also runs on MariaDB 10.5+)
-- Run    : mysql -u root -p < 01_uarms_schema.sql
--
-- Mapping from the UML class diagram:
--   Person (abstract) -> persons   (shared attributes)
--   Student / Faculty / AdminStaff -> one table each, PK = persons.person_id
--     ("class table inheritance": a subclass row cannot exist without its
--      Person row, and deleting the Person deletes the subclass row)
--   UserAccount + Role enum -> user_accounts (role ENUM)
--   Many-to-many links (Programme<->Course, Course<->Course prerequisite)
--     -> junction tables programme_courses, course_prerequisites
-- =====================================================================

DROP DATABASE IF EXISTS uarms;
CREATE DATABASE uarms CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
USE uarms;

-- ---------------------------------------------------------------------
-- 1. PERSON HIERARCHY
-- ---------------------------------------------------------------------
CREATE TABLE persons (
    person_id     INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    first_name    VARCHAR(60)  NOT NULL,
    last_name     VARCHAR(60)  NOT NULL,
    date_of_birth DATE         NOT NULL,
    gender        VARCHAR(20)  NOT NULL,
    email         VARCHAR(120) NOT NULL UNIQUE,
    phone         VARCHAR(25)  NULL,
    address       VARCHAR(200) NULL,
    nationality   VARCHAR(60)  NULL,
    INDEX idx_persons_name (last_name, first_name)
) ENGINE=InnoDB;

CREATE TABLE user_accounts (
    account_id    INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    person_id     INT UNSIGNED NOT NULL UNIQUE,            -- Person 1 --- 0..1 UserAccount
    username      VARCHAR(50)  NOT NULL UNIQUE,
    password_hash VARCHAR(255) NOT NULL,                   -- never plain text
    role          ENUM('STUDENT','FACULTY','ADMIN','SYSADMIN') NOT NULL,
    is_active     TINYINT(1)   NOT NULL DEFAULT 1,         -- deactivate instead of delete
    created_at    TIMESTAMP    NOT NULL DEFAULT CURRENT_TIMESTAMP,
    CONSTRAINT fk_account_person FOREIGN KEY (person_id)
        REFERENCES persons(person_id) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB;

-- ---------------------------------------------------------------------
-- 2. ACADEMIC STRUCTURE
-- head_faculty_id FK is added after faculty exists (circular reference)
-- ---------------------------------------------------------------------
CREATE TABLE departments (
    dept_id         INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    name            VARCHAR(100) NOT NULL UNIQUE,
    head_faculty_id INT UNSIGNED NULL
) ENGINE=InnoDB;

CREATE TABLE faculty (
    person_id     INT UNSIGNED PRIMARY KEY,
    staff_id      VARCHAR(20)  NOT NULL UNIQUE,
    dept_id       INT UNSIGNED NOT NULL,                   -- Department employs Faculty
    academic_rank VARCHAR(60)  NOT NULL,                   -- "rank" is reserved in MySQL 8
    qualification VARCHAR(120) NULL,
    hire_date     DATE         NOT NULL,
    CONSTRAINT fk_faculty_person FOREIGN KEY (person_id)
        REFERENCES persons(person_id) ON DELETE CASCADE ON UPDATE CASCADE,
    CONSTRAINT fk_faculty_dept FOREIGN KEY (dept_id)
        REFERENCES departments(dept_id) ON DELETE RESTRICT ON UPDATE CASCADE,
    INDEX idx_faculty_dept (dept_id)
) ENGINE=InnoDB;

ALTER TABLE departments
    ADD CONSTRAINT fk_dept_head FOREIGN KEY (head_faculty_id)
        REFERENCES faculty(person_id) ON DELETE SET NULL ON UPDATE CASCADE;

CREATE TABLE admin_staff (
    person_id INT UNSIGNED PRIMARY KEY,
    staff_id  VARCHAR(20)  NOT NULL UNIQUE,
    position  VARCHAR(80)  NOT NULL,
    hire_date DATE         NOT NULL,
    CONSTRAINT fk_admin_person FOREIGN KEY (person_id)
        REFERENCES persons(person_id) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB;

CREATE TABLE programmes (
    programme_id     INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    dept_id          INT UNSIGNED NOT NULL,                -- Department offers Programme
    name             VARCHAR(120) NOT NULL UNIQUE,
    required_credits INT          NOT NULL,
    duration_years   INT          NOT NULL,
    CONSTRAINT chk_prog_credits CHECK (required_credits > 0),
    CONSTRAINT chk_prog_years   CHECK (duration_years BETWEEN 1 AND 8),
    CONSTRAINT fk_prog_dept FOREIGN KEY (dept_id)
        REFERENCES departments(dept_id) ON DELETE RESTRICT ON UPDATE CASCADE,
    INDEX idx_prog_dept (dept_id)
) ENGINE=InnoDB;

CREATE TABLE courses (
    course_code  VARCHAR(12)  PRIMARY KEY,
    title        VARCHAR(150) NOT NULL,
    credit_hours INT          NOT NULL,
    level        INT          NOT NULL,                    -- 100, 200, 300, 400
    dept_id      INT UNSIGNED NOT NULL,                    -- Department owns Course
    faculty_id   INT UNSIGNED NULL,                        -- Faculty teaches Course
    is_active    TINYINT(1)   NOT NULL DEFAULT 1,          -- "mark inactive" instead of delete
    CONSTRAINT chk_course_credits CHECK (credit_hours BETWEEN 1 AND 6),
    CONSTRAINT fk_course_dept FOREIGN KEY (dept_id)
        REFERENCES departments(dept_id) ON DELETE RESTRICT ON UPDATE CASCADE,
    CONSTRAINT fk_course_faculty FOREIGN KEY (faculty_id)
        REFERENCES faculty(person_id) ON DELETE SET NULL ON UPDATE CASCADE,
    INDEX idx_course_dept (dept_id),
    INDEX idx_course_faculty (faculty_id)
) ENGINE=InnoDB;

-- Programme <-> Course (many-to-many "requires")
CREATE TABLE programme_courses (
    programme_id INT UNSIGNED NOT NULL,
    course_code  VARCHAR(12)  NOT NULL,
    PRIMARY KEY (programme_id, course_code),
    CONSTRAINT fk_pc_prog FOREIGN KEY (programme_id)
        REFERENCES programmes(programme_id) ON DELETE CASCADE ON UPDATE CASCADE,
    CONSTRAINT fk_pc_course FOREIGN KEY (course_code)
        REFERENCES courses(course_code) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB;

-- Course <-> Course (self many-to-many "prerequisite")
CREATE TABLE course_prerequisites (
    course_code  VARCHAR(12) NOT NULL,
    prereq_code  VARCHAR(12) NOT NULL,
    PRIMARY KEY (course_code, prereq_code),
    CONSTRAINT fk_pre_course FOREIGN KEY (course_code)
        REFERENCES courses(course_code) ON DELETE CASCADE ON UPDATE CASCADE,
    CONSTRAINT fk_pre_prereq FOREIGN KEY (prereq_code)
        REFERENCES courses(course_code) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB;

CREATE TABLE semesters (
    semester_id          INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    academic_year        VARCHAR(9) NOT NULL,              -- e.g. 2026/2027
    term                 TINYINT    NOT NULL,              -- 1 or 2
    max_credits          INT        NOT NULL DEFAULT 18,
    is_registration_open TINYINT(1) NOT NULL DEFAULT 0,
    CONSTRAINT chk_term CHECK (term IN (1,2)),
    CONSTRAINT chk_maxcredits CHECK (max_credits > 0),
    UNIQUE KEY uq_semester (academic_year, term)
) ENGINE=InnoDB;

-- ---------------------------------------------------------------------
-- 3. STUDENTS, ENROLLMENTS, GRADES, FEES
-- ---------------------------------------------------------------------
CREATE TABLE students (
    person_id       INT UNSIGNED PRIMARY KEY,
    student_index   VARCHAR(20)  NOT NULL UNIQUE,          -- unique index number
    programme_id    INT UNSIGNED NOT NULL,                 -- Programme enrols Student
    admission_date  DATE         NOT NULL,
    year_group      INT          NOT NULL,
    guardian_name   VARCHAR(120) NULL,
    guardian_phone  VARCHAR(25)  NULL,
    previous_school VARCHAR(150) NULL,
    CONSTRAINT fk_student_person FOREIGN KEY (person_id)
        REFERENCES persons(person_id) ON DELETE CASCADE ON UPDATE CASCADE,
    CONSTRAINT fk_student_prog FOREIGN KEY (programme_id)
        REFERENCES programmes(programme_id) ON DELETE RESTRICT ON UPDATE CASCADE,
    INDEX idx_student_prog (programme_id, year_group)
) ENGINE=InnoDB;

CREATE TABLE enrollments (
    enrollment_id INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    student_id    INT UNSIGNED NOT NULL,
    course_code   VARCHAR(12)  NOT NULL,
    semester_id   INT UNSIGNED NOT NULL,
    status        ENUM('REGISTERED','DROPPED','COMPLETED') NOT NULL DEFAULT 'REGISTERED',
    registered_on DATE NOT NULL DEFAULT (CURRENT_DATE),
    -- a student cannot take the same course twice in the same semester
    UNIQUE KEY uq_enrol (student_id, course_code, semester_id),
    -- deleting a STUDENT removes their enrollments (and grades via grades FK)
    CONSTRAINT fk_enrol_student FOREIGN KEY (student_id)
        REFERENCES students(person_id) ON DELETE CASCADE ON UPDATE CASCADE,
    -- deleting a COURSE or SEMESTER that has enrollments is REFUSED
    CONSTRAINT fk_enrol_course FOREIGN KEY (course_code)
        REFERENCES courses(course_code) ON DELETE RESTRICT ON UPDATE CASCADE,
    CONSTRAINT fk_enrol_sem FOREIGN KEY (semester_id)
        REFERENCES semesters(semester_id) ON DELETE RESTRICT ON UPDATE CASCADE,
    INDEX idx_enrol_course_sem (course_code, semester_id),  -- class lists
    INDEX idx_enrol_sem (semester_id)
) ENGINE=InnoDB;

CREATE TABLE grades (
    grade_id      INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    enrollment_id INT UNSIGNED NOT NULL UNIQUE,            -- Enrollment 1 --- 0..1 Grade
    score         DECIMAL(5,2) NOT NULL,
    letter        VARCHAR(2)   NOT NULL,
    grade_point   DECIMAL(3,2) NOT NULL,
    graded_by     INT UNSIGNED NULL,                       -- audit: which faculty entered it
    graded_at     TIMESTAMP    NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    CONSTRAINT chk_score CHECK (score BETWEEN 0 AND 100),
    CONSTRAINT chk_gp    CHECK (grade_point BETWEEN 0 AND 4),
    CONSTRAINT fk_grade_enrol FOREIGN KEY (enrollment_id)
        REFERENCES enrollments(enrollment_id) ON DELETE CASCADE ON UPDATE CASCADE,
    CONSTRAINT fk_grade_by FOREIGN KEY (graded_by)
        REFERENCES faculty(person_id) ON DELETE SET NULL ON UPDATE CASCADE
) ENGINE=InnoDB;

CREATE TABLE fees (
    fee_id       INT UNSIGNED AUTO_INCREMENT PRIMARY KEY,
    student_id   INT UNSIGNED NOT NULL,
    semester_id  INT UNSIGNED NOT NULL,
    amount_due   DECIMAL(10,2) NOT NULL,
    amount_paid  DECIMAL(10,2) NOT NULL DEFAULT 0,
    payment_date DATE NULL,
    CONSTRAINT chk_fee_due  CHECK (amount_due >= 0),
    CONSTRAINT chk_fee_paid CHECK (amount_paid >= 0),
    UNIQUE KEY uq_fee (student_id, semester_id),
    CONSTRAINT fk_fee_student FOREIGN KEY (student_id)
        REFERENCES students(person_id) ON DELETE CASCADE ON UPDATE CASCADE,
    CONSTRAINT fk_fee_sem FOREIGN KEY (semester_id)
        REFERENCES semesters(semester_id) ON DELETE RESTRICT ON UPDATE CASCADE,
    INDEX idx_fee_sem (semester_id)
) ENGINE=InnoDB;

-- ---------------------------------------------------------------------
-- 4. VIEWS (read helpers for Transcript / GraduatingList / login)
-- ---------------------------------------------------------------------

-- One row per graded enrollment: everything a transcript line needs
CREATE VIEW v_transcript AS
SELECT s.person_id AS student_id, s.student_index,
       CONCAT(p.first_name,' ',p.last_name) AS student_name,
       sem.semester_id, sem.academic_year, sem.term,
       c.course_code, c.title, c.credit_hours,
       g.score, g.letter, g.grade_point
FROM enrollments e
JOIN students  s   ON s.person_id = e.student_id
JOIN persons   p   ON p.person_id = s.person_id
JOIN courses   c   ON c.course_code = e.course_code
JOIN semesters sem ON sem.semester_id = e.semester_id
JOIN grades    g   ON g.enrollment_id = e.enrollment_id
WHERE e.status <> 'DROPPED';

-- Semester GPA = SUM(grade_point*credit_hours)/SUM(credit_hours)
CREATE VIEW v_semester_gpa AS
SELECT student_id, semester_id, academic_year, term,
       SUM(credit_hours) AS credits,
       ROUND(SUM(grade_point*credit_hours)/SUM(credit_hours),2) AS semester_gpa
FROM v_transcript
GROUP BY student_id, semester_id, academic_year, term;

-- Cumulative GPA and credits earned (a pass = grade_point > 0)
CREATE VIEW v_student_cgpa AS
SELECT t.student_id, t.student_index, t.student_name,
       SUM(t.credit_hours) AS credits_attempted,
       SUM(CASE WHEN t.grade_point > 0 THEN t.credit_hours ELSE 0 END) AS credits_earned,
       ROUND(SUM(t.grade_point*t.credit_hours)/SUM(t.credit_hours),2) AS cgpa
FROM v_transcript t
GROUP BY t.student_id, t.student_index, t.student_name;

-- Students who have met their programme's credit requirement, with class
CREATE VIEW v_graduating AS
SELECT st.programme_id, pr.name AS programme, g.student_id, g.student_index,
       g.student_name, g.credits_earned, g.cgpa,
       CASE WHEN g.cgpa >= 3.60 THEN 'First Class'
            WHEN g.cgpa >= 3.00 THEN 'Second Class Upper'
            WHEN g.cgpa >= 2.50 THEN 'Second Class Lower'
            WHEN g.cgpa >= 2.00 THEN 'Third Class'
            ELSE 'Pass' END AS graduating_class   -- adjust to university policy
FROM v_student_cgpa g
JOIN students   st ON st.person_id = g.student_id
JOIN programmes pr ON pr.programme_id = st.programme_id
WHERE g.credits_earned >= pr.required_credits;

-- Login lookup (hash + role + active flag in one query)
CREATE VIEW v_login AS
SELECT a.account_id, a.person_id, a.username, a.password_hash, a.role, a.is_active,
       CONCAT(p.first_name,' ',p.last_name) AS full_name
FROM user_accounts a JOIN persons p ON p.person_id = a.person_id;

-- ---------------------------------------------------------------------
-- 5. TRIGGERS
-- A CHECK constraint cannot reference a column that has a CASCADE foreign key
-- (MySQL rule), so "a course cannot be its own prerequisite" is a trigger.
-- ---------------------------------------------------------------------
DELIMITER $$
CREATE TRIGGER trg_prereq_not_self_ins BEFORE INSERT ON course_prerequisites
FOR EACH ROW
BEGIN
    IF NEW.course_code = NEW.prereq_code THEN
        SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT = 'A course cannot be its own prerequisite';
    END IF;
END$$

CREATE TRIGGER trg_prereq_not_self_upd BEFORE UPDATE ON course_prerequisites
FOR EACH ROW
BEGIN
    IF NEW.course_code = NEW.prereq_code THEN
        SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT = 'A course cannot be its own prerequisite';
    END IF;
END$$
DELIMITER ;

-- Done. Next: 02_uarms_seed.sql (sample data)
