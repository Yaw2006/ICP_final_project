/** Smoke test: connects, logs in with a prepared statement, tests FK refusal + transaction. */
#include "DatabaseManager.h"
#include <iostream>
int main(int argc, char** argv) {
    DbConfig cfg;   // values come from include/db_config.h
    (void)argc; (void)argv;
    auto& db = DatabaseManager::instance();
    if (!db.connect(cfg)) { std::cout << "CONNECT FAIL: " << db.lastError() << "\n"; return 1; }
    std::cout << "connected\n";

    auto rs = db.query("SELECT role, is_active FROM v_login WHERE username=? AND password_hash=?",
                       {Param("admin1"), Param(db.hashPassword("admin123"))});
    if (rs && rs->next()) std::cout << "login ok, role=" << rs->getString("role") << "\n";

    int n = db.execute("DELETE FROM courses WHERE course_code=?", {Param("CS111")});
    std::cout << "delete course with enrollments -> " << n << " code=" << db.lastErrorCode() << "\n";

    // injection attempt is just treated as text
    auto bad = db.query("SELECT COUNT(*) c FROM v_login WHERE username=?", {Param("x' OR '1'='1")});
    if (bad && bad->next()) std::cout << "injection rows=" << bad->getInt("c") << "\n";

    db.beginTransaction();
    db.execute("INSERT INTO departments(name) VALUES(?)", {Param("Temp Dept")});
    std::cout << "inserted id=" << db.lastInsertId() << "\n";
    db.rollback();
    auto c = db.query("SELECT COUNT(*) c FROM departments WHERE name=?", {Param("Temp Dept")});
    c->next(); std::cout << "after rollback rows=" << c->getInt("c") << "\n";
    return 0;
}
