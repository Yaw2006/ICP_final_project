#pragma once
#pragma once

using namespace System;
using namespace System::Data;

public ref class UserAccount {
private:
    int accountId;
    int personId;
    String^ username;
    String^ passwordHash;
    String^ role;
    bool isActive;
    DateTime createdAt;

public:
    UserAccount();
    UserAccount(
        int accountId,
        int personId,
        String^ username,
        String^ passwordHash,
        String^ role,
        bool isActive,
        DateTime createdAt
    );

    property int AccountId {
        int get() { return accountId; }
        void set(int value) { accountId = value; }
    }

    property int PersonId {
        int get() { return personId; }
        void set(int value) { personId = value; }
    }

    property String^ Username {
        String^ get() { return username; }
        void set(String^ value) { username = value == nullptr ? String::Empty : value; }
    }

    property String^ PasswordHash {
        String^ get() { return passwordHash; }
        void set(String^ value) { passwordHash = value == nullptr ? String::Empty : value; }
    }

    property String^ Role {
        String^ get() { return role; }
        void set(String^ value) { role = value == nullptr ? String::Empty : value->Trim()->ToUpperInvariant(); }
    }

    property bool IsActive {
        bool get() { return isActive; }
        void set(bool value) { isActive = value; }
    }

    property DateTime CreatedAt {
        DateTime get() { return createdAt; }
        void set(DateTime value) { createdAt = value; }
    }

    bool HasRole(String^ expectedRole);
    bool IsStudent();
    bool IsFaculty();
    bool IsAdmin();
    bool IsSysAdmin();

    static UserAccount^ FromRow(DataRow^ row);

private:
    static bool HasColumn(DataRow^ row, String^ columnName);
    static String^ ReadString(DataRow^ row, String^ columnName);
    static int ReadInt32(DataRow^ row, String^ columnName);
    static bool ReadBool(DataRow^ row, String^ columnName, bool defaultValue);
    static DateTime ReadDateTime(DataRow^ row, String^ columnName);
};