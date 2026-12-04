-- Creates the least-privilege MySQL account the C++ application connects with.
-- Run as root AFTER 01 and 02:  mysql -u root -p < 03_uarms_app_user.sql
CREATE USER IF NOT EXISTS 'uarms_app'@'localhost'  IDENTIFIED BY 'change_me';
CREATE USER IF NOT EXISTS 'uarms_app'@'127.0.0.1'  IDENTIFIED BY 'change_me';
GRANT SELECT, INSERT, UPDATE, DELETE ON uarms.* TO 'uarms_app'@'localhost';
GRANT SELECT, INSERT, UPDATE, DELETE ON uarms.* TO 'uarms_app'@'127.0.0.1';
FLUSH PRIVILEGES;
