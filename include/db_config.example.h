/**
 * db_config.example.h : template for local database settings.
 * Copy this file to db_config.h (same folder) and enter YOUR MySQL details.
 * db_config.h is listed in .gitignore and must NEVER be committed.
 *
 * XAMPP default: user "root" with an empty password (as in the Week 11 lecture).
 * Safer option: run database/app_user.sql and use the "uarms_app" account instead.
 */
#ifndef DB_CONFIG_H
#define DB_CONFIG_H

#define UARMS_DB_HOST     "localhost"
#define UARMS_DB_PORT     3306
#define UARMS_DB_USER     "root"
#define UARMS_DB_PASSWORD ""
#define UARMS_DB_SCHEMA   "uarms"

#endif
