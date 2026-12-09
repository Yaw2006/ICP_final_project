#pragma once

#include "DatabaseManager.h"
#include "Fee.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;

public ref class BillingService {
private:
    DatabaseManager^ db_;

public:
    BillingService(DatabaseManager^ db);

    property DatabaseManager^ Db {
        DatabaseManager^ get() { return db_; }
    }

    // Read / lookup operations
    List<Fee^>^ GetFeesByStudent(int studentId);
    List<Fee^>^ GetFeesBySemester(int semesterId);
    Fee^ GetFeeById(int feeId);
    double GetStudentTotalBalance(int studentId);
    double GetStudentSemesterBalance(int studentId, int semesterId);

    // Billing & payment operations
    bool CreateFeeRecord(Fee^ fee, String^% errorMessage);
    bool RecordPayment(int feeId, double paymentAmount, Nullable<DateTime> paymentDate, String^% errorMessage);
    bool UpdateFeeAmountDue(int feeId, double newAmountDue, String^% errorMessage);
    bool DeleteFeeRecord(int feeId, String^% errorMessage);
};