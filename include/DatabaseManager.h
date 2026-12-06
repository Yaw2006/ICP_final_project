/**
 * @file    DatabaseManager.h
 * @brief   Single gateway between the UARMS Windows Forms application and MySQL.
 * @author  Hariel (Person 2)
 *
 * Built for a C++/CLI project (CLR Empty Project, .NET Framework) that references
 * MySql.Data.dll (Connector/NET), as in the Week 11 lecture.
 *
 * Every entity class (Student, Faculty, Course ...) talks to the database ONLY
 * through this class. Values are passed as @parameters (DbParams), never joined
 * into the SQL text, which protects against SQL injection.
 *
 * Quick use:
 *     DatabaseManager^ db = DatabaseManager::Instance;
 *     if (!db->Connect()) MessageBox::Show(db->LastError);
 *
 *     DbParams^ p = gcnew DbParams();
 *     p->Add("@u", txtUser->Text)->Add("@h", db->HashPassword(txtPass->Text));
 *     DataTable^ dt = db->Query("SELECT role FROM v_login "
 *                               "WHERE username=@u AND password_hash=@h AND is_active=1", p);
 *     if (dt != nullptr && dt->Rows->Count == 1) { ... dt->Rows[0]["role"]->ToString() ... }
 */
#pragma once

#include "db_config.h"   // local, git-ignored: copy db_config.example.h to db_config.h

using namespace System;
using namespace System::Data;
using namespace System::Collections::Generic;
using namespace MySql::Data::MySqlClient;

/** Collects the @parameters of one SQL statement. Add() returns this, so calls can be chained. */
public ref class DbParams {
public:
    DbParams();

    /** Adds @name = value. Pass nullptr for SQL NULL. @return this (for chaining). */
    DbParams^ Add(String^ name, Object^ value);

    property List<MySqlParameter^>^ Items {
        List<MySqlParameter^>^ get() { return items_; }
    }

private:
    List<MySqlParameter^>^ items_;
};

public ref class DatabaseManager {
public:
    /** The one shared instance (Singleton: only one connection is opened). */
    static property DatabaseManager^ Instance {
        DatabaseManager^ get() {
            if (instance_ == nullptr) instance_ = gcnew DatabaseManager();
            return instance_;
        }
    }

    /** Opens the connection using db_config.h. @return true on success; see LastError otherwise. */
    bool Connect();

    /** Closes the connection (safe to call more than once). */
    void Disconnect();

    /** @return true while the connection is open. */
    bool IsConnected();

    /**
     * INSERT / UPDATE / DELETE with @parameters (lecture: ExecuteNonQuery).
     * @return rows affected, or -1 on error. A foreign-key refusal (e.g. deleting a
     *         course that has enrollments) returns -1 and LastErrorCode == 1451.
     */
    int Execute(String^ sql, DbParams^ params);
    int Execute(String^ sql);

    /**
     * SELECT with @parameters (lecture: MySqlDataAdapter + Fill). Returns a disconnected
     * DataTable that can be bound to a DataGridView: dgv->DataSource = dt;
     * @return the table, or nullptr on error.
     */
    DataTable^ Query(String^ sql, DbParams^ params);
    DataTable^ Query(String^ sql);

    /** First column of the first row (lecture: ExecuteScalar), e.g. COUNT(*). nullptr if none/error. */
    Object^ ExecuteScalar(String^ sql, DbParams^ params);
    Object^ ExecuteScalar(String^ sql);

    /** AUTO_INCREMENT id created by the most recent Execute() INSERT (0 if none). */
    property long long LastInsertId {
        long long get() { return lastInsertId_; }
    }

    /** Transactions: wrap multi-step saves (e.g. persons row + students row + account). */
    bool BeginTransaction();
    bool Commit();
    bool Rollback();

    /** SHA-256 hex of a password, computed by MySQL (same function the seed accounts use). */
    String^ HashPassword(String^ plain);

    /** Text and MySQL error number of the last failure ("" / 0 when none). */
    property String^ LastError     { String^ get() { return lastError_; } }
    property int     LastErrorCode { int get() { return lastErrorCode_; } }

private:
    DatabaseManager();

    static DatabaseManager^ instance_;
    MySqlConnection^  conn_;
    MySqlTransaction^ tx_;
    String^           lastError_;
    int               lastErrorCode_;
    long long         lastInsertId_;

    MySqlCommand^ MakeCommand(String^ sql, DbParams^ params);
    void ClearError();
    void Remember(Exception^ ex);
};
