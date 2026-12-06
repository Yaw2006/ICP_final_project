/**
 * @file    DatabaseManager.cpp
 * @brief   Implementation of DbParams and DatabaseManager (see header for usage).
 * @author  Hariel (Person 2)
 */
#include "DatabaseManager.h"

// ---------------------------------------------------------------- DbParams
DbParams::DbParams() {
    items_ = gcnew List<MySqlParameter^>();
}

DbParams^ DbParams::Add(String^ name, Object^ value) {
    Object^ v = value;
    if (v == nullptr) v = DBNull::Value;          // nullptr -> SQL NULL
    items_->Add(gcnew MySqlParameter(name, v));
    return this;
}

// --------------------------------------------------------- DatabaseManager
DatabaseManager::DatabaseManager() {
    conn_ = nullptr;
    tx_ = nullptr;
    lastError_ = "";
    lastErrorCode_ = 0;
    lastInsertId_ = 0;
}

void DatabaseManager::ClearError() {
    lastError_ = "";
    lastErrorCode_ = 0;
}

void DatabaseManager::Remember(Exception^ ex) {
    lastError_ = ex->Message;
    MySqlException^ me = dynamic_cast<MySqlException^>(ex);
    lastErrorCode_ = (me != nullptr) ? me->Number : -1;   // 1451 = FK restrict, 1062 = duplicate
}

bool DatabaseManager::Connect() {
    try {
        Disconnect();
        // Same settings as the lecture's connection string, built safely.
        MySqlConnectionStringBuilder^ sb = gcnew MySqlConnectionStringBuilder();
        sb->Server   = gcnew String(UARMS_DB_HOST);
        sb->Port     = (unsigned int)UARMS_DB_PORT;
        sb->UserID   = gcnew String(UARMS_DB_USER);
        sb->Password = gcnew String(UARMS_DB_PASSWORD);
        sb->Database = gcnew String(UARMS_DB_SCHEMA);

        conn_ = gcnew MySqlConnection(sb->ConnectionString);
        conn_->Open();
        ClearError();
        return true;
    }
    catch (Exception^ ex) {
        conn_ = nullptr;
        Remember(ex);
        return false;
    }
}

void DatabaseManager::Disconnect() {
    try {
        if (tx_ != nullptr) { tx_->Rollback(); tx_ = nullptr; }   // never leave work half-done
        if (conn_ != nullptr) { conn_->Close(); }
    }
    catch (Exception^) { /* closing must never throw */ }
    conn_ = nullptr;
}

bool DatabaseManager::IsConnected() {
    return conn_ != nullptr && conn_->State == ConnectionState::Open;
}

/** Builds a command on the open connection and attaches @parameters and the active transaction. */
MySqlCommand^ DatabaseManager::MakeCommand(String^ sql, DbParams^ params) {
    MySqlCommand^ cmd = gcnew MySqlCommand(sql, conn_);
    if (tx_ != nullptr) cmd->Transaction = tx_;
    if (params != nullptr) {
        for each (MySqlParameter^ p in params->Items)
            cmd->Parameters->Add(p);
    }
    return cmd;
}

int DatabaseManager::Execute(String^ sql, DbParams^ params) {
    if (!IsConnected()) { lastError_ = "Not connected to database"; lastErrorCode_ = -1; return -1; }
    try {
        MySqlCommand^ cmd = MakeCommand(sql, params);
        int affected = cmd->ExecuteNonQuery();
        lastInsertId_ = cmd->LastInsertedId;
        ClearError();
        return affected;
    }
    catch (Exception^ ex) {
        Remember(ex);
        return -1;
    }
}
int DatabaseManager::Execute(String^ sql) { return Execute(sql, nullptr); }

DataTable^ DatabaseManager::Query(String^ sql, DbParams^ params) {
    if (!IsConnected()) { lastError_ = "Not connected to database"; lastErrorCode_ = -1; return nullptr; }
    try {
        MySqlCommand^ cmd = MakeCommand(sql, params);
        MySqlDataAdapter^ adapter = gcnew MySqlDataAdapter(cmd);
        DataTable^ table = gcnew DataTable();
        adapter->Fill(table);
        ClearError();
        return table;
    }
    catch (Exception^ ex) {
        Remember(ex);
        return nullptr;
    }
}
DataTable^ DatabaseManager::Query(String^ sql) { return Query(sql, nullptr); }

Object^ DatabaseManager::ExecuteScalar(String^ sql, DbParams^ params) {
    if (!IsConnected()) { lastError_ = "Not connected to database"; lastErrorCode_ = -1; return nullptr; }
    try {
        MySqlCommand^ cmd = MakeCommand(sql, params);
        Object^ result = cmd->ExecuteScalar();
        ClearError();
        return result;
    }
    catch (Exception^ ex) {
        Remember(ex);
        return nullptr;
    }
}
Object^ DatabaseManager::ExecuteScalar(String^ sql) { return ExecuteScalar(sql, nullptr); }

bool DatabaseManager::BeginTransaction() {
    if (!IsConnected()) { lastError_ = "Not connected to database"; lastErrorCode_ = -1; return false; }
    try { tx_ = conn_->BeginTransaction(); ClearError(); return true; }
    catch (Exception^ ex) { Remember(ex); return false; }
}

bool DatabaseManager::Commit() {
    if (tx_ == nullptr) return false;
    try { tx_->Commit(); tx_ = nullptr; ClearError(); return true; }
    catch (Exception^ ex) { Remember(ex); return false; }
}

bool DatabaseManager::Rollback() {
    if (tx_ == nullptr) return false;
    try { tx_->Rollback(); tx_ = nullptr; ClearError(); return true; }
    catch (Exception^ ex) { Remember(ex); return false; }
}

String^ DatabaseManager::HashPassword(String^ plain) {
    DbParams^ p = gcnew DbParams();
    p->Add("@p", plain);
    Object^ o = ExecuteScalar("SELECT SHA2(@p, 256)", p);
    if (o == nullptr) return String::Empty;
    array<Byte>^ bytes = dynamic_cast<array<Byte>^>(o);   // some driver versions return bytes
    if (bytes != nullptr) return System::Text::Encoding::UTF8->GetString(bytes);
    return o->ToString();
}
