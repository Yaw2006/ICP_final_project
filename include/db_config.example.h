/**
 * db_config.example.h : template for local database settings.
 * Copy this file to db_config.h and enter YOUR MySQL details.
 * db_config.h is listed in .gitignore and must NEVER be committed.
 */
#ifndef DB_CONFIG_H
#define DB_CONFIG_H

#define UARMS_DB_HOST     "tcp://127.0.0.1:3306"
#define UARMS_DB_USER     "uarms_app"      // created by database/app_user.sql
#define UARMS_DB_PASSWORD "change_me"      // set the same password in app_user.sql locally
#define UARMS_DB_SCHEMA   "uarms"

#endif
