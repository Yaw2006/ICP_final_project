#include "UserAccount.h"

using namespace System::Globalization;

UserAccount::UserAccount() {
    accountId = 0;
    personId = 0;
    username = String::Empty;
    passwordHash = String::Empty;
    role = String::Empty;
    isActive = true;
    createdAt = DateTime::MinValue;
}

UserAccount::UserAccount(
    int accountId,
    int personId,
    String^ username,
    String^ passwordHash,
    String^ role,
    bool isActive,
    DateTime createdAt
) {
    this->accountId = accountId;
    this->personId = personId;
    this->username = username == nullptr ? String::Empty : username;
    this->passwordHash = passwordHash == nullptr ? String::Empty : passwordHash;
    this->role = role == nullptr ? String::Empty : role->Trim()->ToUpperInvariant();
    this->isActive = isActive;
    this->createdAt = createdAt;
}

bool UserAccount::HasRole(String^ expectedRole) {
    if (String::IsNullOrWhiteSpace(expectedRole) || String::IsNullOrWhiteSpace(role)) {
        return false;
    }
    return String::Equals(role->Trim(), expectedRole->Trim(), StringComparison::OrdinalIgnoreCase);
}

bool UserAccount::IsStudent() {
    return HasRole("STUDENT");
}

bool UserAccount::IsFaculty() {
    return HasRole("FACULTY");
}

bool UserAccount::IsAdmin() {
    return HasRole("ADMIN");
}

bool UserAccount::IsSysAdmin() {
    return HasRole("SYSADMIN");
}

bool UserAccount::HasColumn(DataRow^ row, String^ columnName) {
    return row != nullptr && row->Table != nullptr && row->Table->Columns->Contains(columnName);
}

String^ UserAccount::ReadString(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return String::Empty;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return String::Empty;
    }
    return Convert::ToString(val);
}

int UserAccount::ReadInt32(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return 0;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return 0;
    }
    return Convert::ToInt32(val, CultureInfo::InvariantCulture);
}

bool UserAccount::ReadBool(DataRow^ row, String^ columnName, bool defaultValue) {
    if (!HasColumn(row, columnName)) {
        return defaultValue;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return defaultValue;
    }
    if (Boolean::typeid->IsInstanceOfType(val)) {
        return safe_cast<bool>(val);
    }
    return Convert::ToInt32(val, CultureInfo::InvariantCulture) != 0;
}

DateTime UserAccount::ReadDateTime(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return DateTime::MinValue;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return DateTime::MinValue;
    }
    if (DateTime::typeid->IsInstanceOfType(val)) {
        return safe_cast<DateTime>(val);
    }
    DateTime parsed;
    if (DateTime::TryParse(Convert::ToString(val), CultureInfo::InvariantCulture, DateTimeStyles::None, parsed)) {
        return parsed;
    }
    return Convert::ToDateTime(val, CultureInfo::InvariantCulture);
}

UserAccount^ UserAccount::FromRow(DataRow^ row) {
    if (row == nullptr) {
        return nullptr;
    }

    UserAccount^ account = gcnew UserAccount();
    account->AccountId = ReadInt32(row, "account_id");
    account->PersonId = ReadInt32(row, "person_id");
    account->Username = ReadString(row, "username");
    account->PasswordHash = ReadString(row, "password_hash");
    account->Role = ReadString(row, "role");
    account->IsActive = ReadBool(row, "is_active", true);
    account->CreatedAt = ReadDateTime(row, "created_at");
    return account;
}