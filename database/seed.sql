-- =====================================================================
-- UARMS sample data for development and the demo.   Run AFTER 01_uarms_schema.sql
-- Passwords are stored as SHA2(password,256). Demo logins (password = username + "123"):
--   sysadmin / sysadmin123   admin1 / admin123   kmensah / faculty123
--   aowusu / faculty123      (students) s2024001.. / student123
-- NOTE: the "BSc Management Information Systems" programme has a small
-- required_credits (6) ONLY so the graduating list has output in the demo.
-- =====================================================================
USE uarms;

INSERT INTO departments (name) VALUES
 ('Computer Science and Information Systems'), ('Business Administration'), ('Engineering');

INSERT INTO persons (first_name,last_name,date_of_birth,gender,email,phone,address,nationality) VALUES
 ('Sam','Boateng','1985-03-12','Male','sysadmin@uarms.edu','0200000001','Berekuso','Ghanaian'),   -- 1 sysadmin
 ('Ama','Darko','1990-07-21','Female','admin1@uarms.edu','0200000002','Accra','Ghanaian'),         -- 2 admin
 ('Kofi','Mensah','1978-01-30','Male','kmensah@uarms.edu','0200000003','Aburi','Ghanaian'),        -- 3 faculty
 ('Abena','Owusu','1982-11-02','Female','aowusu@uarms.edu','0200000004','Kumasi','Ghanaian'),      -- 4 faculty
 ('Kwame','Asante','2005-05-14','Male','kasante@s.uarms.edu','0240000001','Tema','Ghanaian'),      -- 5 student
 ('Efua','Appiah','2005-09-03','Female','eappiah@s.uarms.edu','0240000002','Accra','Ghanaian'),    -- 6
 ('Yaa','Frimpong','2004-12-19','Female','yfrimpong@s.uarms.edu','0240000003','Kumasi','Ghanaian'),-- 7
 ('Nana','Quaye','2005-02-27','Male','nquaye@s.uarms.edu','0240000004','Cape Coast','Ghanaian');   -- 8

INSERT INTO admin_staff (person_id,staff_id,position,hire_date) VALUES
 (2,'AS001','Records Officer','2018-08-01');

INSERT INTO faculty (person_id,staff_id,dept_id,academic_rank,qualification,hire_date) VALUES
 (3,'FA001',1,'Senior Lecturer','PhD Computer Science','2015-09-01'),
 (4,'FA002',1,'Lecturer','MSc Information Systems','2019-01-15');

UPDATE departments SET head_faculty_id = 3 WHERE dept_id = 1;

INSERT INTO programmes (dept_id,name,required_credits,duration_years) VALUES
 (1,'BSc Computer Science',120,4),
 (1,'BSc Management Information Systems',6,4),   -- demo-sized, see note above
 (2,'BSc Business Administration',120,4);

INSERT INTO courses (course_code,title,credit_hours,level,dept_id,faculty_id) VALUES
 ('CS111','Introduction to Computer Science',3,100,1,3),
 ('CS212','Data Structures',3,200,1,3),
 ('CS313','Intermediate Computer Programming',3,300,1,4),
 ('MATH101','Discrete Mathematics',3,100,1,4),
 ('BA101','Principles of Management',3,100,2,NULL);

INSERT INTO programme_courses VALUES
 (1,'CS111'),(1,'CS212'),(1,'CS313'),(1,'MATH101'),
 (2,'CS111'),(2,'CS212'),(2,'CS313'),(2,'MATH101'),
 (3,'BA101');

INSERT INTO course_prerequisites VALUES ('CS212','CS111'),('CS313','CS212');

INSERT INTO semesters (academic_year,term,max_credits,is_registration_open) VALUES
 ('2025/2026',1,18,0), ('2025/2026',2,18,0), ('2026/2027',1,18,1);

INSERT INTO students (person_id,student_index,programme_id,admission_date,year_group,guardian_name,guardian_phone,previous_school) VALUES
 (5,'S2024001',1,'2024-09-01',2028,'Mr Asante','0270000001','Achimota School'),
 (6,'S2024002',1,'2024-09-01',2028,'Mrs Appiah','0270000002','Wesley Girls'),
 (7,'S2023003',2,'2023-09-01',2027,'Mr Frimpong','0270000003','Prempeh College'),
 (8,'S2024004',3,'2024-09-01',2028,'Mrs Quaye','0270000004','Mfantsipim');

-- Accounts (hash = SHA-256 hex)
INSERT INTO user_accounts (person_id,username,password_hash,role) VALUES
 (1,'sysadmin',SHA2('sysadmin123',256),'SYSADMIN'),
 (2,'admin1',  SHA2('admin123',256),'ADMIN'),
 (3,'kmensah', SHA2('faculty123',256),'FACULTY'),
 (4,'aowusu',  SHA2('faculty123',256),'FACULTY'),
 (5,'s2024001',SHA2('student123',256),'STUDENT'),
 (6,'s2024002',SHA2('student123',256),'STUDENT'),
 (7,'s2023003',SHA2('student123',256),'STUDENT'),
 (8,'s2024004',SHA2('student123',256),'STUDENT');

-- Enrollments (semester 1 = 2025/2026 T1, 2 = 2025/2026 T2)
INSERT INTO enrollments (student_id,course_code,semester_id,status) VALUES
 (5,'CS111',1,'COMPLETED'),(5,'MATH101',1,'COMPLETED'),(5,'CS212',2,'COMPLETED'),
 (6,'CS111',1,'COMPLETED'),(6,'MATH101',1,'COMPLETED'),
 (7,'CS111',1,'COMPLETED'),(7,'CS212',2,'COMPLETED'),(7,'CS313',3,'REGISTERED'),
 (8,'BA101',1,'COMPLETED');

INSERT INTO grades (enrollment_id,score,letter,grade_point,graded_by) VALUES
 (1,85,'A',4.00,3),(2,72,'B',3.00,4),(3,68,'C+',2.50,3),
 (4,91,'A',4.00,3),(5,78,'B+',3.50,4),
 (6,88,'A',4.00,3),(7,81,'A',4.00,3),
 (9,64,'C',2.00,NULL);

INSERT INTO fees (student_id,semester_id,amount_due,amount_paid,payment_date) VALUES
 (5,3,5000.00,3000.00,'2026-09-10'),
 (6,3,5000.00,5000.00,'2026-09-05'),
 (7,3,5000.00,0.00,NULL);
