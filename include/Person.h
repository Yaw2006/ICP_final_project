#pragma once
#pragma once

using namespace System;
using namespace System::Data;

public ref class Person {
private:
    int personId;
    String^ firstName;
    String^ lastName;
    DateTime dateOfBirth;
    String^ gender;
    String^ email;
    String^ phone;
    String^ address;
    String^ nationality;

public:
    Person();
    Person(
        int personId,
        String^ firstName,
        String^ lastName,
        DateTime dateOfBirth,
        String^ gender,
        String^ email,
        String^ phone,
        String^ address,
        String^ nationality
    );

    property int PersonId {
        int get() { return personId; }
        void set(int value) { personId = value; }
    }

    property String^ FirstName {
        String^ get() { return firstName; }
        void set(String^ value) { firstName = value == nullptr ? String::Empty : value; }
    }

    property String^ LastName {
        String^ get() { return lastName; }
        void set(String^ value) { lastName = value == nullptr ? String::Empty : value; }
    }

    property DateTime DateOfBirth {
        DateTime get() { return dateOfBirth; }
        void set(DateTime value) { dateOfBirth = value; }
    }

    property String^ Gender {
        String^ get() { return gender; }
        void set(String^ value) { gender = value == nullptr ? String::Empty : value; }
    }

    property String^ Email {
        String^ get() { return email; }
        void set(String^ value) { email = value == nullptr ? String::Empty : value; }
    }

    property String^ Phone {
        String^ get() { return phone; }
        void set(String^ value) { phone = value; }
    }

    property String^ Address {
        String^ get() { return address; }
        void set(String^ value) { address = value; }
    }

    property String^ Nationality {
        String^ get() { return nationality; }
        void set(String^ value) { nationality = value; }
    }

    property String^ FullName {
        String^ get() {
            return (FirstName + " " + LastName)->Trim();
        }
    }

    virtual String^ GetRoleName();
    virtual String^ GetDisplaySummary();

    static Person^ FromRow(DataRow^ row);

protected:
    static bool HasColumn(DataRow^ row, String^ columnName);
    static String^ ReadStringOrNull(DataRow^ row, String^ columnName);
    static String^ ReadRequiredString(DataRow^ row, String^ columnName);
    static int ReadInt32(DataRow^ row, String^ columnName);
    static DateTime ReadDateTime(DataRow^ row, String^ columnName);
};