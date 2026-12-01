/**
 * @file    DatabaseManager.cpp
 * @brief   Implementation of DatabaseManager (see header for usage).
 * @author  Hariel (Person 2)
 */
#include "DatabaseManager.h"

#include <mysql_driver.h>
#include <cppconn/prepared_statement.h>
#include <cppconn/statement.h>
#include <cppconn/exception.h>

DatabaseManager& DatabaseManager::instance() {
    static DatabaseManager singleton;          // created on first use
    return singleton;
}

DatabaseManager::~DatabaseManager() { disconnect(); }

void DatabaseManager::remember(const std::string& msg, int code) {
    lastError_ = msg;
    lastErrorCode_ = code;
}

bool DatabaseManager::connect(const DbConfig& cfg) {
    try {
        sql::mysql::MySQL_Driver* driver = sql::mysql::get_mysql_driver_instance();
        conn_.reset(driver->connect(cfg.host, cfg.user, cfg.password));
        conn_->setSchema(cfg.schema);
        remember("", 0);
        return true;
    } catch (sql::SQLException& e) {
        conn_.reset();
        remember(e.what(), e.getErrorCode());
        return false;
    }
}

void DatabaseManager::disconnect() {
    if (conn_) {
        try { conn_->close(); } catch (...) {}
        conn_.reset();
    }
}

bool DatabaseManager::isConnected() const {
    return conn_ && !conn_->isClosed();
}

/** Binds each Param to its "?" placeholder (1-based index) using the matching setter. */
template <class PS>
void DatabaseManager::bindAll(PS& ps, const std::vector<Param>& params) {
    for (std::size_t i = 0; i < params.size(); ++i) {
        const int idx = static_cast<int>(i) + 1;
        const Param& p = params[i];
        if      (std::holds_alternative<std::nullptr_t>(p)) ps.setNull(idx, 0);
        else if (std::holds_alternative<std::int64_t>(p))   ps.setInt64(idx, std::get<std::int64_t>(p));
        else if (std::holds_alternative<double>(p))         ps.setDouble(idx, std::get<double>(p));
        else                                                ps.setString(idx, std::get<std::string>(p));
    }
}

int DatabaseManager::execute(const std::string& sql, const std::vector<Param>& params) {
    if (!isConnected()) { remember("Not connected to database", -1); return -1; }
    try {
        std::unique_ptr<sql::PreparedStatement> ps(conn_->prepareStatement(sql));
        bindAll(*ps, params);
        int affected = ps->executeUpdate();
        remember("", 0);
        return affected;
    } catch (sql::SQLException& e) {
        remember(e.what(), e.getErrorCode());   // e.g. 1451 = FK restrict, 1062 = duplicate
        return -1;
    }
}

std::unique_ptr<sql::ResultSet> DatabaseManager::query(const std::string& sql,
                                                       const std::vector<Param>& params) {
    if (!isConnected()) { remember("Not connected to database", -1); return nullptr; }
    try {
        std::unique_ptr<sql::PreparedStatement> ps(conn_->prepareStatement(sql));
        bindAll(*ps, params);
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());  // rs outlives ps safely
        remember("", 0);
        return rs;
    } catch (sql::SQLException& e) {
        remember(e.what(), e.getErrorCode());
        return nullptr;
    }
}

std::uint64_t DatabaseManager::lastInsertId() {
    auto rs = query("SELECT LAST_INSERT_ID()");
    return (rs && rs->next()) ? rs->getUInt64(1) : 0;
}

bool DatabaseManager::beginTransaction() {
    try { conn_->setAutoCommit(false); return true; }
    catch (sql::SQLException& e) { remember(e.what(), e.getErrorCode()); return false; }
}
bool DatabaseManager::commit() {
    try { conn_->commit(); conn_->setAutoCommit(true); return true; }
    catch (sql::SQLException& e) { remember(e.what(), e.getErrorCode()); return false; }
}
bool DatabaseManager::rollback() {
    try { conn_->rollback(); conn_->setAutoCommit(true); return true; }
    catch (sql::SQLException& e) { remember(e.what(), e.getErrorCode()); return false; }
}

std::string DatabaseManager::hashPassword(const std::string& plain) {
    auto rs = query("SELECT SHA2(?, 256)", {Param(plain)});
    return (rs && rs->next()) ? std::string(rs->getString(1)) : std::string();
}
