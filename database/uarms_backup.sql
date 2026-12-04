/*M!999999\- enable the sandbox mode */ 
-- MariaDB dump 10.19  Distrib 10.11.14-MariaDB, for debian-linux-gnu (x86_64)
--
-- Host: localhost    Database: uarms
-- ------------------------------------------------------
-- Server version	10.11.14-MariaDB-0ubuntu0.24.04.1

/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8mb4 */;
/*!40103 SET @OLD_TIME_ZONE=@@TIME_ZONE */;
/*!40103 SET TIME_ZONE='+00:00' */;
/*!40014 SET @OLD_UNIQUE_CHECKS=@@UNIQUE_CHECKS, UNIQUE_CHECKS=0 */;
/*!40014 SET @OLD_FOREIGN_KEY_CHECKS=@@FOREIGN_KEY_CHECKS, FOREIGN_KEY_CHECKS=0 */;
/*!40101 SET @OLD_SQL_MODE=@@SQL_MODE, SQL_MODE='NO_AUTO_VALUE_ON_ZERO' */;
/*!40111 SET @OLD_SQL_NOTES=@@SQL_NOTES, SQL_NOTES=0 */;

--
-- Current Database: `uarms`
--

CREATE DATABASE /*!32312 IF NOT EXISTS*/ `uarms` /*!40100 DEFAULT CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci */;

USE `uarms`;

--
-- Table structure for table `admin_staff`
--

DROP TABLE IF EXISTS `admin_staff`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8mb4 */;
CREATE TABLE `admin_staff` (
  `person_id` int(10) unsigned NOT NULL,
  `staff_id` varchar(20) NOT NULL,
  `position` varchar(80) NOT NULL,
  `hire_date` date NOT NULL,
  PRIMARY KEY (`person_id`),
  UNIQUE KEY `staff_id` (`staff_id`),
  CONSTRAINT `fk_admin_person` FOREIGN KEY (`person_id`) REFERENCES `persons` (`person_id`) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `admin_staff`
--

LOCK TABLES `admin_staff` WRITE;
/*!40000 ALTER TABLE `admin_staff` DISABLE KEYS */;
INSERT INTO `admin_staff` VALUES
(2,'AS001','Records Officer','2018-08-01');
/*!40000 ALTER TABLE `admin_staff` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `course_prerequisites`
--

DROP TABLE IF EXISTS `course_prerequisites`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8mb4 */;
CREATE TABLE `course_prerequisites` (
  `course_code` varchar(12) NOT NULL,
  `prereq_code` varchar(12) NOT NULL,
  PRIMARY KEY (`course_code`,`prereq_code`),
  KEY `fk_pre_prereq` (`prereq_code`),
  CONSTRAINT `fk_pre_course` FOREIGN KEY (`course_code`) REFERENCES `courses` (`course_code`) ON DELETE CASCADE ON UPDATE CASCADE,
  CONSTRAINT `fk_pre_prereq` FOREIGN KEY (`prereq_code`) REFERENCES `courses` (`course_code`) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `course_prerequisites`
--

LOCK TABLES `course_prerequisites` WRITE;
/*!40000 ALTER TABLE `course_prerequisites` DISABLE KEYS */;
INSERT INTO `course_prerequisites` VALUES
('CS212','CS111'),
('CS313','CS212');
/*!40000 ALTER TABLE `course_prerequisites` ENABLE KEYS */;
UNLOCK TABLES;
/*!50003 SET @saved_cs_client      = @@character_set_client */ ;
/*!50003 SET @saved_cs_results     = @@character_set_results */ ;
/*!50003 SET @saved_col_connection = @@collation_connection */ ;
/*!50003 SET character_set_client  = latin1 */ ;
/*!50003 SET character_set_results = latin1 */ ;
/*!50003 SET collation_connection  = latin1_swedish_ci */ ;
/*!50003 SET @saved_sql_mode       = @@sql_mode */ ;
/*!50003 SET sql_mode              = 'STRICT_TRANS_TABLES,ERROR_FOR_DIVISION_BY_ZERO,NO_AUTO_CREATE_USER,NO_ENGINE_SUBSTITUTION' */ ;
DELIMITER ;;
/*!50003 CREATE*/ /*!50017 DEFINER=`root`@`localhost`*/ /*!50003 TRIGGER trg_prereq_not_self_ins BEFORE INSERT ON course_prerequisites
FOR EACH ROW
BEGIN
    IF NEW.course_code = NEW.prereq_code THEN
        SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT = 'A course cannot be its own prerequisite';
    END IF;
END */;;
DELIMITER ;
/*!50003 SET sql_mode              = @saved_sql_mode */ ;
/*!50003 SET character_set_client  = @saved_cs_client */ ;
/*!50003 SET character_set_results = @saved_cs_results */ ;
/*!50003 SET collation_connection  = @saved_col_connection */ ;
/*!50003 SET @saved_cs_client      = @@character_set_client */ ;
/*!50003 SET @saved_cs_results     = @@character_set_results */ ;
/*!50003 SET @saved_col_connection = @@collation_connection */ ;
/*!50003 SET character_set_client  = latin1 */ ;
/*!50003 SET character_set_results = latin1 */ ;
/*!50003 SET collation_connection  = latin1_swedish_ci */ ;
/*!50003 SET @saved_sql_mode       = @@sql_mode */ ;
/*!50003 SET sql_mode              = 'STRICT_TRANS_TABLES,ERROR_FOR_DIVISION_BY_ZERO,NO_AUTO_CREATE_USER,NO_ENGINE_SUBSTITUTION' */ ;
DELIMITER ;;
/*!50003 CREATE*/ /*!50017 DEFINER=`root`@`localhost`*/ /*!50003 TRIGGER trg_prereq_not_self_upd BEFORE UPDATE ON course_prerequisites
FOR EACH ROW
BEGIN
    IF NEW.course_code = NEW.prereq_code THEN
        SIGNAL SQLSTATE '45000' SET MESSAGE_TEXT = 'A course cannot be its own prerequisite';
    END IF;
END */;;
DELIMITER ;
/*!50003 SET sql_mode              = @saved_sql_mode */ ;
/*!50003 SET character_set_client  = @saved_cs_client */ ;
/*!50003 SET character_set_results = @saved_cs_results */ ;
/*!50003 SET collation_connection  = @saved_col_connection */ ;

--
-- Table structure for table `courses`
--

DROP TABLE IF EXISTS `courses`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8mb4 */;
CREATE TABLE `courses` (
  `course_code` varchar(12) NOT NULL,
  `title` varchar(150) NOT NULL,
  `credit_hours` int(11) NOT NULL,
  `level` int(11) NOT NULL,
  `dept_id` int(10) unsigned NOT NULL,
  `faculty_id` int(10) unsigned DEFAULT NULL,
  `is_active` tinyint(1) NOT NULL DEFAULT 1,
  PRIMARY KEY (`course_code`),
  KEY `idx_course_dept` (`dept_id`),
  KEY `idx_course_faculty` (`faculty_id`),
  CONSTRAINT `fk_course_dept` FOREIGN KEY (`dept_id`) REFERENCES `departments` (`dept_id`) ON UPDATE CASCADE,
  CONSTRAINT `fk_course_faculty` FOREIGN KEY (`faculty_id`) REFERENCES `faculty` (`person_id`) ON DELETE SET NULL ON UPDATE CASCADE,
  CONSTRAINT `chk_course_credits` CHECK (`credit_hours` between 1 and 6)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `courses`
--

LOCK TABLES `courses` WRITE;
/*!40000 ALTER TABLE `courses` DISABLE KEYS */;
INSERT INTO `courses` VALUES
('BA101','Principles of Management',3,100,2,NULL,1),
('CS111','Introduction to Computer Science',3,100,1,3,1),
('CS212','Data Structures',3,200,1,3,1),
('CS313','Intermediate Computer Programming',3,300,1,4,1),
('MATH101','Discrete Mathematics',3,100,1,4,1);
/*!40000 ALTER TABLE `courses` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `departments`
--

DROP TABLE IF EXISTS `departments`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8mb4 */;
CREATE TABLE `departments` (
  `dept_id` int(10) unsigned NOT NULL AUTO_INCREMENT,
  `name` varchar(100) NOT NULL,
  `head_faculty_id` int(10) unsigned DEFAULT NULL,
  PRIMARY KEY (`dept_id`),
  UNIQUE KEY `name` (`name`),
  KEY `fk_dept_head` (`head_faculty_id`),
  CONSTRAINT `fk_dept_head` FOREIGN KEY (`head_faculty_id`) REFERENCES `faculty` (`person_id`) ON DELETE SET NULL ON UPDATE CASCADE
) ENGINE=InnoDB AUTO_INCREMENT=5 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `departments`
--

LOCK TABLES `departments` WRITE;
/*!40000 ALTER TABLE `departments` DISABLE KEYS */;
INSERT INTO `departments` VALUES
(1,'Computer Science and Information Systems',3),
(2,'Business Administration',NULL),
(3,'Engineering',NULL);
/*!40000 ALTER TABLE `departments` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `enrollments`
--

DROP TABLE IF EXISTS `enrollments`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8mb4 */;
CREATE TABLE `enrollments` (
  `enrollment_id` int(10) unsigned NOT NULL AUTO_INCREMENT,
  `student_id` int(10) unsigned NOT NULL,
  `course_code` varchar(12) NOT NULL,
  `semester_id` int(10) unsigned NOT NULL,
  `status` enum('REGISTERED','DROPPED','COMPLETED') NOT NULL DEFAULT 'REGISTERED',
  `registered_on` date NOT NULL DEFAULT curdate(),
  PRIMARY KEY (`enrollment_id`),
  UNIQUE KEY `uq_enrol` (`student_id`,`course_code`,`semester_id`),
  KEY `idx_enrol_course_sem` (`course_code`,`semester_id`),
  KEY `idx_enrol_sem` (`semester_id`),
  CONSTRAINT `fk_enrol_course` FOREIGN KEY (`course_code`) REFERENCES `courses` (`course_code`) ON UPDATE CASCADE,
  CONSTRAINT `fk_enrol_sem` FOREIGN KEY (`semester_id`) REFERENCES `semesters` (`semester_id`) ON UPDATE CASCADE,
  CONSTRAINT `fk_enrol_student` FOREIGN KEY (`student_id`) REFERENCES `students` (`person_id`) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB AUTO_INCREMENT=10 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `enrollments`
--

LOCK TABLES `enrollments` WRITE;
/*!40000 ALTER TABLE `enrollments` DISABLE KEYS */;
INSERT INTO `enrollments` VALUES
(1,5,'CS111',1,'COMPLETED','2026-12-01'),
(2,5,'MATH101',1,'COMPLETED','2026-12-01'),
(3,5,'CS212',2,'COMPLETED','2026-12-01'),
(4,6,'CS111',1,'COMPLETED','2026-12-01'),
(5,6,'MATH101',1,'COMPLETED','2026-12-01'),
(6,7,'CS111',1,'COMPLETED','2026-12-01'),
(7,7,'CS212',2,'COMPLETED','2026-12-01'),
(8,7,'CS313',3,'REGISTERED','2026-12-01'),
(9,8,'BA101',1,'COMPLETED','2026-12-01');
/*!40000 ALTER TABLE `enrollments` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `faculty`
--

DROP TABLE IF EXISTS `faculty`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8mb4 */;
CREATE TABLE `faculty` (
  `person_id` int(10) unsigned NOT NULL,
  `staff_id` varchar(20) NOT NULL,
  `dept_id` int(10) unsigned NOT NULL,
  `academic_rank` varchar(60) NOT NULL,
  `qualification` varchar(120) DEFAULT NULL,
  `hire_date` date NOT NULL,
  PRIMARY KEY (`person_id`),
  UNIQUE KEY `staff_id` (`staff_id`),
  KEY `idx_faculty_dept` (`dept_id`),
  CONSTRAINT `fk_faculty_dept` FOREIGN KEY (`dept_id`) REFERENCES `departments` (`dept_id`) ON UPDATE CASCADE,
  CONSTRAINT `fk_faculty_person` FOREIGN KEY (`person_id`) REFERENCES `persons` (`person_id`) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `faculty`
--

LOCK TABLES `faculty` WRITE;
/*!40000 ALTER TABLE `faculty` DISABLE KEYS */;
INSERT INTO `faculty` VALUES
(3,'FA001',1,'Senior Lecturer','PhD Computer Science','2015-09-01'),
(4,'FA002',1,'Lecturer','MSc Information Systems','2019-01-15');
/*!40000 ALTER TABLE `faculty` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `fees`
--

DROP TABLE IF EXISTS `fees`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8mb4 */;
CREATE TABLE `fees` (
  `fee_id` int(10) unsigned NOT NULL AUTO_INCREMENT,
  `student_id` int(10) unsigned NOT NULL,
  `semester_id` int(10) unsigned NOT NULL,
  `amount_due` decimal(10,2) NOT NULL,
  `amount_paid` decimal(10,2) NOT NULL DEFAULT 0.00,
  `payment_date` date DEFAULT NULL,
  PRIMARY KEY (`fee_id`),
  UNIQUE KEY `uq_fee` (`student_id`,`semester_id`),
  KEY `idx_fee_sem` (`semester_id`),
  CONSTRAINT `fk_fee_sem` FOREIGN KEY (`semester_id`) REFERENCES `semesters` (`semester_id`) ON UPDATE CASCADE,
  CONSTRAINT `fk_fee_student` FOREIGN KEY (`student_id`) REFERENCES `students` (`person_id`) ON DELETE CASCADE ON UPDATE CASCADE,
  CONSTRAINT `chk_fee_due` CHECK (`amount_due` >= 0),
  CONSTRAINT `chk_fee_paid` CHECK (`amount_paid` >= 0)
) ENGINE=InnoDB AUTO_INCREMENT=4 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `fees`
--

LOCK TABLES `fees` WRITE;
/*!40000 ALTER TABLE `fees` DISABLE KEYS */;
INSERT INTO `fees` VALUES
(1,5,3,5000.00,3000.00,'2026-09-10'),
(2,6,3,5000.00,5000.00,'2026-09-05'),
(3,7,3,5000.00,0.00,NULL);
/*!40000 ALTER TABLE `fees` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `grades`
--

DROP TABLE IF EXISTS `grades`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8mb4 */;
CREATE TABLE `grades` (
  `grade_id` int(10) unsigned NOT NULL AUTO_INCREMENT,
  `enrollment_id` int(10) unsigned NOT NULL,
  `score` decimal(5,2) NOT NULL,
  `letter` varchar(2) NOT NULL,
  `grade_point` decimal(3,2) NOT NULL,
  `graded_by` int(10) unsigned DEFAULT NULL,
  `graded_at` timestamp NOT NULL DEFAULT current_timestamp() ON UPDATE current_timestamp(),
  PRIMARY KEY (`grade_id`),
  UNIQUE KEY `enrollment_id` (`enrollment_id`),
  KEY `fk_grade_by` (`graded_by`),
  CONSTRAINT `fk_grade_by` FOREIGN KEY (`graded_by`) REFERENCES `faculty` (`person_id`) ON DELETE SET NULL ON UPDATE CASCADE,
  CONSTRAINT `fk_grade_enrol` FOREIGN KEY (`enrollment_id`) REFERENCES `enrollments` (`enrollment_id`) ON DELETE CASCADE ON UPDATE CASCADE,
  CONSTRAINT `chk_score` CHECK (`score` between 0 and 100),
  CONSTRAINT `chk_gp` CHECK (`grade_point` between 0 and 4)
) ENGINE=InnoDB AUTO_INCREMENT=9 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `grades`
--

LOCK TABLES `grades` WRITE;
/*!40000 ALTER TABLE `grades` DISABLE KEYS */;
INSERT INTO `grades` VALUES
(1,1,85.00,'A',4.00,3,'2026-12-01 17:32:31'),
(2,2,72.00,'B',3.00,4,'2026-12-01 17:32:31'),
(3,3,68.00,'C+',2.50,3,'2026-12-01 17:32:31'),
(4,4,91.00,'A',4.00,3,'2026-12-01 17:32:31'),
(5,5,78.00,'B+',3.50,4,'2026-12-01 17:32:31'),
(6,6,88.00,'A',4.00,3,'2026-12-01 17:32:31'),
(7,7,81.00,'A',4.00,3,'2026-12-01 17:32:31'),
(8,9,64.00,'C',2.00,NULL,'2026-12-01 17:32:31');
/*!40000 ALTER TABLE `grades` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `persons`
--

DROP TABLE IF EXISTS `persons`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8mb4 */;
CREATE TABLE `persons` (
  `person_id` int(10) unsigned NOT NULL AUTO_INCREMENT,
  `first_name` varchar(60) NOT NULL,
  `last_name` varchar(60) NOT NULL,
  `date_of_birth` date NOT NULL,
  `gender` varchar(20) NOT NULL,
  `email` varchar(120) NOT NULL,
  `phone` varchar(25) DEFAULT NULL,
  `address` varchar(200) DEFAULT NULL,
  `nationality` varchar(60) DEFAULT NULL,
  PRIMARY KEY (`person_id`),
  UNIQUE KEY `email` (`email`),
  KEY `idx_persons_name` (`last_name`,`first_name`)
) ENGINE=InnoDB AUTO_INCREMENT=9 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `persons`
--

LOCK TABLES `persons` WRITE;
/*!40000 ALTER TABLE `persons` DISABLE KEYS */;
INSERT INTO `persons` VALUES
(1,'Sam','Boateng','1985-03-12','Male','sysadmin@uarms.edu','0200000001','Berekuso','Ghanaian'),
(2,'Ama','Darko','1990-07-21','Female','admin1@uarms.edu','0200000002','Accra','Ghanaian'),
(3,'Kofi','Mensah','1978-01-30','Male','kmensah@uarms.edu','0200000003','Aburi','Ghanaian'),
(4,'Abena','Owusu','1982-11-02','Female','aowusu@uarms.edu','0200000004','Kumasi','Ghanaian'),
(5,'Kwame','Asante','2005-05-14','Male','kasante@s.uarms.edu','0240000001','Tema','Ghanaian'),
(6,'Efua','Appiah','2005-09-03','Female','eappiah@s.uarms.edu','0240000002','Accra','Ghanaian'),
(7,'Yaa','Frimpong','2004-12-19','Female','yfrimpong@s.uarms.edu','0240000003','Kumasi','Ghanaian'),
(8,'Nana','Quaye','2005-02-27','Male','nquaye@s.uarms.edu','0240000004','Cape Coast','Ghanaian');
/*!40000 ALTER TABLE `persons` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `programme_courses`
--

DROP TABLE IF EXISTS `programme_courses`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8mb4 */;
CREATE TABLE `programme_courses` (
  `programme_id` int(10) unsigned NOT NULL,
  `course_code` varchar(12) NOT NULL,
  PRIMARY KEY (`programme_id`,`course_code`),
  KEY `fk_pc_course` (`course_code`),
  CONSTRAINT `fk_pc_course` FOREIGN KEY (`course_code`) REFERENCES `courses` (`course_code`) ON DELETE CASCADE ON UPDATE CASCADE,
  CONSTRAINT `fk_pc_prog` FOREIGN KEY (`programme_id`) REFERENCES `programmes` (`programme_id`) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `programme_courses`
--

LOCK TABLES `programme_courses` WRITE;
/*!40000 ALTER TABLE `programme_courses` DISABLE KEYS */;
INSERT INTO `programme_courses` VALUES
(1,'CS111'),
(1,'CS212'),
(1,'CS313'),
(1,'MATH101'),
(2,'CS111'),
(2,'CS212'),
(2,'CS313'),
(2,'MATH101'),
(3,'BA101');
/*!40000 ALTER TABLE `programme_courses` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `programmes`
--

DROP TABLE IF EXISTS `programmes`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8mb4 */;
CREATE TABLE `programmes` (
  `programme_id` int(10) unsigned NOT NULL AUTO_INCREMENT,
  `dept_id` int(10) unsigned NOT NULL,
  `name` varchar(120) NOT NULL,
  `required_credits` int(11) NOT NULL,
  `duration_years` int(11) NOT NULL,
  PRIMARY KEY (`programme_id`),
  UNIQUE KEY `name` (`name`),
  KEY `idx_prog_dept` (`dept_id`),
  CONSTRAINT `fk_prog_dept` FOREIGN KEY (`dept_id`) REFERENCES `departments` (`dept_id`) ON UPDATE CASCADE,
  CONSTRAINT `chk_prog_credits` CHECK (`required_credits` > 0),
  CONSTRAINT `chk_prog_years` CHECK (`duration_years` between 1 and 8)
) ENGINE=InnoDB AUTO_INCREMENT=4 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `programmes`
--

LOCK TABLES `programmes` WRITE;
/*!40000 ALTER TABLE `programmes` DISABLE KEYS */;
INSERT INTO `programmes` VALUES
(1,1,'BSc Computer Science',120,4),
(2,1,'BSc Management Information Systems',6,4),
(3,2,'BSc Business Administration',120,4);
/*!40000 ALTER TABLE `programmes` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `semesters`
--

DROP TABLE IF EXISTS `semesters`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8mb4 */;
CREATE TABLE `semesters` (
  `semester_id` int(10) unsigned NOT NULL AUTO_INCREMENT,
  `academic_year` varchar(9) NOT NULL,
  `term` tinyint(4) NOT NULL,
  `max_credits` int(11) NOT NULL DEFAULT 18,
  `is_registration_open` tinyint(1) NOT NULL DEFAULT 0,
  PRIMARY KEY (`semester_id`),
  UNIQUE KEY `uq_semester` (`academic_year`,`term`),
  CONSTRAINT `chk_term` CHECK (`term` in (1,2)),
  CONSTRAINT `chk_maxcredits` CHECK (`max_credits` > 0)
) ENGINE=InnoDB AUTO_INCREMENT=4 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `semesters`
--

LOCK TABLES `semesters` WRITE;
/*!40000 ALTER TABLE `semesters` DISABLE KEYS */;
INSERT INTO `semesters` VALUES
(1,'2025/2026',1,18,0),
(2,'2025/2026',2,18,0),
(3,'2026/2027',1,18,1);
/*!40000 ALTER TABLE `semesters` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `students`
--

DROP TABLE IF EXISTS `students`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8mb4 */;
CREATE TABLE `students` (
  `person_id` int(10) unsigned NOT NULL,
  `student_index` varchar(20) NOT NULL,
  `programme_id` int(10) unsigned NOT NULL,
  `admission_date` date NOT NULL,
  `year_group` int(11) NOT NULL,
  `guardian_name` varchar(120) DEFAULT NULL,
  `guardian_phone` varchar(25) DEFAULT NULL,
  `previous_school` varchar(150) DEFAULT NULL,
  PRIMARY KEY (`person_id`),
  UNIQUE KEY `student_index` (`student_index`),
  KEY `idx_student_prog` (`programme_id`,`year_group`),
  CONSTRAINT `fk_student_person` FOREIGN KEY (`person_id`) REFERENCES `persons` (`person_id`) ON DELETE CASCADE ON UPDATE CASCADE,
  CONSTRAINT `fk_student_prog` FOREIGN KEY (`programme_id`) REFERENCES `programmes` (`programme_id`) ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `students`
--

LOCK TABLES `students` WRITE;
/*!40000 ALTER TABLE `students` DISABLE KEYS */;
INSERT INTO `students` VALUES
(5,'S2024001',1,'2024-09-01',2028,'Mr Asante','0270000001','Achimota School'),
(6,'S2024002',1,'2024-09-01',2028,'Mrs Appiah','0270000002','Wesley Girls'),
(7,'S2023003',2,'2023-09-01',2027,'Mr Frimpong','0270000003','Prempeh College'),
(8,'S2024004',3,'2024-09-01',2028,'Mrs Quaye','0270000004','Mfantsipim');
/*!40000 ALTER TABLE `students` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `user_accounts`
--

DROP TABLE IF EXISTS `user_accounts`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8mb4 */;
CREATE TABLE `user_accounts` (
  `account_id` int(10) unsigned NOT NULL AUTO_INCREMENT,
  `person_id` int(10) unsigned NOT NULL,
  `username` varchar(50) NOT NULL,
  `password_hash` varchar(255) NOT NULL,
  `role` enum('STUDENT','FACULTY','ADMIN','SYSADMIN') NOT NULL,
  `is_active` tinyint(1) NOT NULL DEFAULT 1,
  `created_at` timestamp NOT NULL DEFAULT current_timestamp(),
  PRIMARY KEY (`account_id`),
  UNIQUE KEY `person_id` (`person_id`),
  UNIQUE KEY `username` (`username`),
  CONSTRAINT `fk_account_person` FOREIGN KEY (`person_id`) REFERENCES `persons` (`person_id`) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB AUTO_INCREMENT=9 DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `user_accounts`
--

LOCK TABLES `user_accounts` WRITE;
/*!40000 ALTER TABLE `user_accounts` DISABLE KEYS */;
INSERT INTO `user_accounts` VALUES
(1,1,'sysadmin','beca88f0e2c27d8d8c093bd80b2f7f6245466f97b00f3cc8c78ca4049278cc9a','SYSADMIN',1,'2026-12-01 17:32:31'),
(2,2,'admin1','240be518fabd2724ddb6f04eeb1da5967448d7e831c08c8fa822809f74c720a9','ADMIN',1,'2026-12-01 17:32:31'),
(3,3,'kmensah','27041f5856c7387a997252694afb048d1aa939228ffcdbd6285b979b8da20e7a','FACULTY',1,'2026-12-01 17:32:31'),
(4,4,'aowusu','27041f5856c7387a997252694afb048d1aa939228ffcdbd6285b979b8da20e7a','FACULTY',1,'2026-12-01 17:32:31'),
(5,5,'s2024001','703b0a3d6ad75b649a28adde7d83c6251da457549263bc7ff45ec709b0a8448b','STUDENT',1,'2026-12-01 17:32:31'),
(6,6,'s2024002','703b0a3d6ad75b649a28adde7d83c6251da457549263bc7ff45ec709b0a8448b','STUDENT',1,'2026-12-01 17:32:31'),
(7,7,'s2023003','703b0a3d6ad75b649a28adde7d83c6251da457549263bc7ff45ec709b0a8448b','STUDENT',1,'2026-12-01 17:32:31'),
(8,8,'s2024004','703b0a3d6ad75b649a28adde7d83c6251da457549263bc7ff45ec709b0a8448b','STUDENT',1,'2026-12-01 17:32:31');
/*!40000 ALTER TABLE `user_accounts` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Temporary table structure for view `v_graduating`
--

DROP TABLE IF EXISTS `v_graduating`;
/*!50001 DROP VIEW IF EXISTS `v_graduating`*/;
SET @saved_cs_client     = @@character_set_client;
SET character_set_client = utf8mb4;
/*!50001 CREATE VIEW `v_graduating` AS SELECT
 1 AS `programme_id`,
  1 AS `programme`,
  1 AS `student_id`,
  1 AS `student_index`,
  1 AS `student_name`,
  1 AS `credits_earned`,
  1 AS `cgpa`,
  1 AS `graduating_class` */;
SET character_set_client = @saved_cs_client;

--
-- Temporary table structure for view `v_login`
--

DROP TABLE IF EXISTS `v_login`;
/*!50001 DROP VIEW IF EXISTS `v_login`*/;
SET @saved_cs_client     = @@character_set_client;
SET character_set_client = utf8mb4;
/*!50001 CREATE VIEW `v_login` AS SELECT
 1 AS `account_id`,
  1 AS `person_id`,
  1 AS `username`,
  1 AS `password_hash`,
  1 AS `role`,
  1 AS `is_active`,
  1 AS `full_name` */;
SET character_set_client = @saved_cs_client;

--
-- Temporary table structure for view `v_semester_gpa`
--

DROP TABLE IF EXISTS `v_semester_gpa`;
/*!50001 DROP VIEW IF EXISTS `v_semester_gpa`*/;
SET @saved_cs_client     = @@character_set_client;
SET character_set_client = utf8mb4;
/*!50001 CREATE VIEW `v_semester_gpa` AS SELECT
 1 AS `student_id`,
  1 AS `semester_id`,
  1 AS `academic_year`,
  1 AS `term`,
  1 AS `credits`,
  1 AS `semester_gpa` */;
SET character_set_client = @saved_cs_client;

--
-- Temporary table structure for view `v_student_cgpa`
--

DROP TABLE IF EXISTS `v_student_cgpa`;
/*!50001 DROP VIEW IF EXISTS `v_student_cgpa`*/;
SET @saved_cs_client     = @@character_set_client;
SET character_set_client = utf8mb4;
/*!50001 CREATE VIEW `v_student_cgpa` AS SELECT
 1 AS `student_id`,
  1 AS `student_index`,
  1 AS `student_name`,
  1 AS `credits_attempted`,
  1 AS `credits_earned`,
  1 AS `cgpa` */;
SET character_set_client = @saved_cs_client;

--
-- Temporary table structure for view `v_transcript`
--

DROP TABLE IF EXISTS `v_transcript`;
/*!50001 DROP VIEW IF EXISTS `v_transcript`*/;
SET @saved_cs_client     = @@character_set_client;
SET character_set_client = utf8mb4;
/*!50001 CREATE VIEW `v_transcript` AS SELECT
 1 AS `student_id`,
  1 AS `student_index`,
  1 AS `student_name`,
  1 AS `semester_id`,
  1 AS `academic_year`,
  1 AS `term`,
  1 AS `course_code`,
  1 AS `title`,
  1 AS `credit_hours`,
  1 AS `score`,
  1 AS `letter`,
  1 AS `grade_point` */;
SET character_set_client = @saved_cs_client;

--
-- Dumping routines for database 'uarms'
--

--
-- Current Database: `uarms`
--

USE `uarms`;

--
-- Final view structure for view `v_graduating`
--

/*!50001 DROP VIEW IF EXISTS `v_graduating`*/;
/*!50001 SET @saved_cs_client          = @@character_set_client */;
/*!50001 SET @saved_cs_results         = @@character_set_results */;
/*!50001 SET @saved_col_connection     = @@collation_connection */;
/*!50001 SET character_set_client      = latin1 */;
/*!50001 SET character_set_results     = latin1 */;
/*!50001 SET collation_connection      = latin1_swedish_ci */;
/*!50001 CREATE ALGORITHM=UNDEFINED */
/*!50013 DEFINER=`root`@`localhost` SQL SECURITY DEFINER */
/*!50001 VIEW `v_graduating` AS select `st`.`programme_id` AS `programme_id`,`pr`.`name` AS `programme`,`g`.`student_id` AS `student_id`,`g`.`student_index` AS `student_index`,`g`.`student_name` AS `student_name`,`g`.`credits_earned` AS `credits_earned`,`g`.`cgpa` AS `cgpa`,case when `g`.`cgpa` >= 3.60 then 'First Class' when `g`.`cgpa` >= 3.00 then 'Second Class Upper' when `g`.`cgpa` >= 2.50 then 'Second Class Lower' when `g`.`cgpa` >= 2.00 then 'Third Class' else 'Pass' end AS `graduating_class` from ((`v_student_cgpa` `g` join `students` `st` on(`st`.`person_id` = `g`.`student_id`)) join `programmes` `pr` on(`pr`.`programme_id` = `st`.`programme_id`)) where `g`.`credits_earned` >= `pr`.`required_credits` */;
/*!50001 SET character_set_client      = @saved_cs_client */;
/*!50001 SET character_set_results     = @saved_cs_results */;
/*!50001 SET collation_connection      = @saved_col_connection */;

--
-- Final view structure for view `v_login`
--

/*!50001 DROP VIEW IF EXISTS `v_login`*/;
/*!50001 SET @saved_cs_client          = @@character_set_client */;
/*!50001 SET @saved_cs_results         = @@character_set_results */;
/*!50001 SET @saved_col_connection     = @@collation_connection */;
/*!50001 SET character_set_client      = latin1 */;
/*!50001 SET character_set_results     = latin1 */;
/*!50001 SET collation_connection      = latin1_swedish_ci */;
/*!50001 CREATE ALGORITHM=UNDEFINED */
/*!50013 DEFINER=`root`@`localhost` SQL SECURITY DEFINER */
/*!50001 VIEW `v_login` AS select `a`.`account_id` AS `account_id`,`a`.`person_id` AS `person_id`,`a`.`username` AS `username`,`a`.`password_hash` AS `password_hash`,`a`.`role` AS `role`,`a`.`is_active` AS `is_active`,concat(`p`.`first_name`,' ',`p`.`last_name`) AS `full_name` from (`user_accounts` `a` join `persons` `p` on(`p`.`person_id` = `a`.`person_id`)) */;
/*!50001 SET character_set_client      = @saved_cs_client */;
/*!50001 SET character_set_results     = @saved_cs_results */;
/*!50001 SET collation_connection      = @saved_col_connection */;

--
-- Final view structure for view `v_semester_gpa`
--

/*!50001 DROP VIEW IF EXISTS `v_semester_gpa`*/;
/*!50001 SET @saved_cs_client          = @@character_set_client */;
/*!50001 SET @saved_cs_results         = @@character_set_results */;
/*!50001 SET @saved_col_connection     = @@collation_connection */;
/*!50001 SET character_set_client      = latin1 */;
/*!50001 SET character_set_results     = latin1 */;
/*!50001 SET collation_connection      = latin1_swedish_ci */;
/*!50001 CREATE ALGORITHM=UNDEFINED */
/*!50013 DEFINER=`root`@`localhost` SQL SECURITY DEFINER */
/*!50001 VIEW `v_semester_gpa` AS select `v_transcript`.`student_id` AS `student_id`,`v_transcript`.`semester_id` AS `semester_id`,`v_transcript`.`academic_year` AS `academic_year`,`v_transcript`.`term` AS `term`,sum(`v_transcript`.`credit_hours`) AS `credits`,round(sum(`v_transcript`.`grade_point` * `v_transcript`.`credit_hours`) / sum(`v_transcript`.`credit_hours`),2) AS `semester_gpa` from `v_transcript` group by `v_transcript`.`student_id`,`v_transcript`.`semester_id`,`v_transcript`.`academic_year`,`v_transcript`.`term` */;
/*!50001 SET character_set_client      = @saved_cs_client */;
/*!50001 SET character_set_results     = @saved_cs_results */;
/*!50001 SET collation_connection      = @saved_col_connection */;

--
-- Final view structure for view `v_student_cgpa`
--

/*!50001 DROP VIEW IF EXISTS `v_student_cgpa`*/;
/*!50001 SET @saved_cs_client          = @@character_set_client */;
/*!50001 SET @saved_cs_results         = @@character_set_results */;
/*!50001 SET @saved_col_connection     = @@collation_connection */;
/*!50001 SET character_set_client      = latin1 */;
/*!50001 SET character_set_results     = latin1 */;
/*!50001 SET collation_connection      = latin1_swedish_ci */;
/*!50001 CREATE ALGORITHM=UNDEFINED */
/*!50013 DEFINER=`root`@`localhost` SQL SECURITY DEFINER */
/*!50001 VIEW `v_student_cgpa` AS select `t`.`student_id` AS `student_id`,`t`.`student_index` AS `student_index`,`t`.`student_name` AS `student_name`,sum(`t`.`credit_hours`) AS `credits_attempted`,sum(case when `t`.`grade_point` > 0 then `t`.`credit_hours` else 0 end) AS `credits_earned`,round(sum(`t`.`grade_point` * `t`.`credit_hours`) / sum(`t`.`credit_hours`),2) AS `cgpa` from `v_transcript` `t` group by `t`.`student_id`,`t`.`student_index`,`t`.`student_name` */;
/*!50001 SET character_set_client      = @saved_cs_client */;
/*!50001 SET character_set_results     = @saved_cs_results */;
/*!50001 SET collation_connection      = @saved_col_connection */;

--
-- Final view structure for view `v_transcript`
--

/*!50001 DROP VIEW IF EXISTS `v_transcript`*/;
/*!50001 SET @saved_cs_client          = @@character_set_client */;
/*!50001 SET @saved_cs_results         = @@character_set_results */;
/*!50001 SET @saved_col_connection     = @@collation_connection */;
/*!50001 SET character_set_client      = latin1 */;
/*!50001 SET character_set_results     = latin1 */;
/*!50001 SET collation_connection      = latin1_swedish_ci */;
/*!50001 CREATE ALGORITHM=UNDEFINED */
/*!50013 DEFINER=`root`@`localhost` SQL SECURITY DEFINER */
/*!50001 VIEW `v_transcript` AS select `s`.`person_id` AS `student_id`,`s`.`student_index` AS `student_index`,concat(`p`.`first_name`,' ',`p`.`last_name`) AS `student_name`,`sem`.`semester_id` AS `semester_id`,`sem`.`academic_year` AS `academic_year`,`sem`.`term` AS `term`,`c`.`course_code` AS `course_code`,`c`.`title` AS `title`,`c`.`credit_hours` AS `credit_hours`,`g`.`score` AS `score`,`g`.`letter` AS `letter`,`g`.`grade_point` AS `grade_point` from (((((`enrollments` `e` join `students` `s` on(`s`.`person_id` = `e`.`student_id`)) join `persons` `p` on(`p`.`person_id` = `s`.`person_id`)) join `courses` `c` on(`c`.`course_code` = `e`.`course_code`)) join `semesters` `sem` on(`sem`.`semester_id` = `e`.`semester_id`)) join `grades` `g` on(`g`.`enrollment_id` = `e`.`enrollment_id`)) where `e`.`status` <> 'DROPPED' */;
/*!50001 SET character_set_client      = @saved_cs_client */;
/*!50001 SET character_set_results     = @saved_cs_results */;
/*!50001 SET collation_connection      = @saved_col_connection */;
/*!40103 SET TIME_ZONE=@OLD_TIME_ZONE */;

/*!40101 SET SQL_MODE=@OLD_SQL_MODE */;
/*!40014 SET FOREIGN_KEY_CHECKS=@OLD_FOREIGN_KEY_CHECKS */;
/*!40014 SET UNIQUE_CHECKS=@OLD_UNIQUE_CHECKS */;
/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
/*!40111 SET SQL_NOTES=@OLD_SQL_NOTES */;

-- Dump completed on 2026-12-01 17:32:33
