#pragma once

#include "DatabaseManager.h"
#include "Person.h"
#include "Student.h"
#include "Faculty.h"
#include "AdminStaff.h"
#include "UserAccount.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;

public ref class AuthService {
private:
    DatabaseManager^ db_;

public:
    AuthService(DatabaseManager^ db);

    property DatabaseManager^ Db {
        DatabaseManager^ get() { return db_; }
    }

    // Authentication & session lookup
    UserAccount^ Login(String^ username, String^ plainPassword);
    UserAccount^ GetAccountByUsername(String^ username);
    bool SetAccountActive(int accountId, bool isActive);
    bool ChangePassword(int accountId, String^ newPlainPassword);

    // Transactional account + person + role creation
    bool RegisterStudentAccount(
        Person^ person,
        Student^ student,
        String^ username,
        String^ plainPassword
    );

    bool RegisterFacultyAccount(
        Person^ person,
        Faculty^ faculty,
        String^ username,
        String^ plainPassword
    );

    bool RegisterAdminStaffAccount(
        Person^ person,
        AdminStaff^ staff,
        String^ username,
        String^ plainPassword,
        String^ role
    );
};