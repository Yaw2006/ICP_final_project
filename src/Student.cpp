#include "Student.h"

Student::Student() : Person() {
    studentIndex = String::Empty;
    programmeId = 0;
    admissionDate = DateTime::MinValue;
    yearGroup = 0;
    guardianName = nullptr;
    guardianPhone = nullptr;
    previousSchool = nullptr;
}

Student::Student(
    int personId,
    String^ firstName,
    String^ lastName,
    DateTime dateOfBirth,
    String^ gender,
    String^ email,
    String^ phone,
    String^ address,
    String^ nationality,
    String^ studentIndex,
    int programmeId,
    DateTime admissionDate,
    int yearGroup,
    String^ guardianName,
    String^ guardianPhone,
    String^ previousSchool
) : Person(personId, firstName, lastName, dateOfBirth, gender, email, phone, address, nationality) {
    this->studentIndex = studentIndex == nullptr ? String::Empty : studentIndex;
    this->programmeId = programmeId;
    this->admissionDate = admissionDate;
    this->yearGroup = yearGroup;
    this->guardianName = guardianName;
    this->guardianPhone = guardianPhone;
    this->previousSchool = previousSchool;
}

String^ Student::GetRoleName() {
    return "STUDENT";
}

String^ Student::GetDisplaySummary() {
    return String::Format("{0} - {1} (Year Group {2})", StudentIndex, FullName, YearGroup);
}

Student^ Student::FromRow(DataRow^ row) {
    if (row == nullptr) {
        return nullptr;
    }

    Person^ basePerson = Person::FromRow(row);
    Student^ s = gcnew Student();

    s->PersonId = basePerson->PersonId;
    s->FirstName = basePerson->FirstName;
    s->LastName = basePerson->LastName;
    s->DateOfBirth = basePerson->DateOfBirth;
    s->Gender = basePerson->Gender;
    s->Email = basePerson->Email;
    s->Phone = basePerson->Phone;
    s->Address = basePerson->Address;
    s->Nationality = basePerson->Nationality;

    s->StudentIndex = ReadRequiredString(row, "student_index");
    s->ProgrammeId = ReadInt32(row, "programme_id");
    s->AdmissionDate = ReadDateTime(row, "admission_date");
    s->YearGroup = ReadInt32(row, "year_group");
    s->GuardianName = ReadStringOrNull(row, "guardian_name");
    s->GuardianPhone = ReadStringOrNull(row, "guardian_phone");
    s->PreviousSchool = ReadStringOrNull(row, "previous_school");

    return s;
}