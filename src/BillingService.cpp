#include "BillingService.h"

using namespace System::Globalization;

BillingService::BillingService(DatabaseManager^ db) {
    db_ = db;
}

List<Fee^>^ BillingService::GetFeesByStudent(int studentId) {
    List<Fee^>^ list = gcnew List<Fee^>();
    if (db_ == nullptr || studentId <= 0) return list;

    DbParams^ p = (gcnew DbParams())->Add("@student_id", studentId);
    DataTable^ dt = db_->Query(
        "SELECT fee_id, student_id, semester_id, amount_due, amount_paid, payment_date "
        "FROM fees WHERE student_id = @student_id ORDER BY semester_id DESC, fee_id DESC",
        p
    );

    if (dt == nullptr) return list;
    for each (DataRow ^ row in dt->Rows) {
        Fee^ item = Fee::FromRow(row);
        if (item != nullptr) list->Add(item);
    }
    return list;
}

List<Fee^>^ BillingService::GetFeesBySemester(int semesterId) {
    List<Fee^>^ list = gcnew List<Fee^>();
    if (db_ == nullptr || semesterId <= 0) return list;

    DbParams^ p = (gcnew DbParams())->Add("@semester_id", semesterId);
    DataTable^ dt = db_->Query(
        "SELECT fee_id, student_id, semester_id, amount_due, amount_paid, payment_date "
        "FROM fees WHERE semester_id = @semester_id ORDER BY student_id, fee_id",
        p
    );

    if (dt == nullptr) return list;
    for each (DataRow ^ row in dt->Rows) {
        Fee^ item = Fee::FromRow(row);
        if (item != nullptr) list->Add(item);
    }
    return list;
}

Fee^ BillingService::GetFeeById(int feeId) {
    if (db_ == nullptr || feeId <= 0) return nullptr;

    DbParams^ p = (gcnew DbParams())->Add("@fee_id", feeId);
    DataTable^ dt = db_->Query(
        "SELECT fee_id, student_id, semester_id, amount_due, amount_paid, payment_date "
        "FROM fees WHERE fee_id = @fee_id LIMIT 1",
        p
    );

    if (dt == nullptr || dt->Rows->Count == 0) return nullptr;
    return Fee::FromRow(dt->Rows[0]);
}

double BillingService::GetStudentTotalBalance(int studentId) {
    if (db_ == nullptr || studentId <= 0) return 0.0;

    DbParams^ p = (gcnew DbParams())->Add("@student_id", studentId);
    Object^ val = db_->ExecuteScalar(
        "SELECT COALESCE(SUM(amount_due - amount_paid), 0.0) "
        "FROM fees WHERE student_id = @student_id",
        p
    );

    if (val == nullptr || Convert::IsDBNull(val)) return 0.0;
    return Convert::ToDouble(val, CultureInfo::InvariantCulture);
}

double BillingService::GetStudentSemesterBalance(int studentId, int semesterId) {
    if (db_ == nullptr || studentId <= 0 || semesterId <= 0) return 0.0;

    DbParams^ p = (gcnew DbParams())
        ->Add("@student_id", studentId)
        ->Add("@semester_id", semesterId);

    Object^ val = db_->ExecuteScalar(
        "SELECT COALESCE(SUM(amount_due - amount_paid), 0.0) "
        "FROM fees WHERE student_id = @student_id AND semester_id = @semester_id",
        p
    );

    if (val == nullptr || Convert::IsDBNull(val)) return 0.0;
    return Convert::ToDouble(val, CultureInfo::InvariantCulture);
}

bool BillingService::CreateFeeRecord(Fee^ fee, String^% errorMessage) {
    errorMessage = String::Empty;
    if (db_ == nullptr || fee == nullptr) {
        errorMessage = "Invalid fee record.";
        return false;
    }

    if (fee->StudentId <= 0 || fee->SemesterId <= 0) {
        errorMessage = "Student ID and Semester ID must be valid.";
        return false;
    }

    if (fee->AmountDue < 0.0 || fee->AmountPaid < 0.0) {
        errorMessage = "Fee amounts cannot be negative.";
        return false;
    }

    Object^ payDateParam = fee->PaymentDate.HasValue
        ? (Object^)fee->PaymentDate.Value
        : nullptr;

    DbParams^ p = (gcnew DbParams())
        ->Add("@student_id", fee->StudentId)
        ->Add("@semester_id", fee->SemesterId)
        ->Add("@amount_due", fee->AmountDue)
        ->Add("@amount_paid", fee->AmountPaid)
        ->Add("@payment_date", payDateParam);

    int affected = db_->Execute(
        "INSERT INTO fees (student_id, semester_id, amount_due, amount_paid, payment_date) "
        "VALUES (@student_id, @semester_id, @amount_due, @amount_paid, @payment_date)",
        p
    );

    if (affected <= 0) {
        errorMessage = String::IsNullOrWhiteSpace(db_->LastError)
            ? "Failed to create fee record."
            : db_->LastError;
        return false;
    }

    fee->FeeId = (int)db_->LastInsertId;
    return true;
}

bool BillingService::RecordPayment(
    int feeId,
    double paymentAmount,
    Nullable<DateTime> paymentDate,
    String^% errorMessage
) {
    errorMessage = String::Empty;
    if (db_ == nullptr || feeId <= 0) {
        errorMessage = "Invalid fee ID.";
        return false;
    }

    if (paymentAmount <= 0.0) {
        errorMessage = "Payment amount must be greater than zero.";
        return false;
    }

    if (!db_->BeginTransaction()) {
        errorMessage = db_->LastError;
        return false;
    }

    Fee^ current = GetFeeById(feeId);
    if (current == nullptr) {
        db_->Rollback();
        errorMessage = "Fee record not found.";
        return false;
    }

    double updatedPaid = current->AmountPaid + paymentAmount;
    DateTime effectiveDate = paymentDate.HasValue ? paymentDate.Value : DateTime::Today;

    DbParams^ p = (gcnew DbParams())
        ->Add("@fee_id", feeId)
        ->Add("@amount_paid", updatedPaid)
        ->Add("@payment_date", effectiveDate);

    int affected = db_->Execute(
        "UPDATE fees SET amount_paid = @amount_paid, payment_date = @payment_date "
        "WHERE fee_id = @fee_id",
        p
    );

    if (affected <= 0) {
        db_->Rollback();
        errorMessage = String::IsNullOrWhiteSpace(db_->LastError)
            ? "Failed to record payment."
            : db_->LastError;
        return false;
    }

    if (!db_->Commit()) {
        db_->Rollback();
        errorMessage = db_->LastError;
        return false;
    }

    return true;
}

bool BillingService::UpdateFeeAmountDue(int feeId, double newAmountDue, String^% errorMessage) {
    errorMessage = String::Empty;
    if (db_ == nullptr || feeId <= 0) {
        errorMessage = "Invalid fee ID.";
        return false;
    }

    if (newAmountDue < 0.0) {
        errorMessage = "Amount due cannot be negative.";
        return false;
    }

    DbParams^ p = (gcnew DbParams())
        ->Add("@fee_id", feeId)
        ->Add("@amount_due", newAmountDue);

    int affected = db_->Execute(
        "UPDATE fees SET amount_due = @amount_due WHERE fee_id = @fee_id",
        p
    );

    if (affected < 0) {
        errorMessage = String::IsNullOrWhiteSpace(db_->LastError)
            ? "Failed to update fee amount due."
            : db_->LastError;
        return false;
    }

    return true;
}

bool BillingService::DeleteFeeRecord(int feeId, String^% errorMessage) {
    errorMessage = String::Empty;
    if (db_ == nullptr || feeId <= 0) {
        errorMessage = "Invalid fee ID.";
        return false;
    }

    DbParams^ p = (gcnew DbParams())->Add("@fee_id", feeId);
    int affected = db_->Execute("DELETE FROM fees WHERE fee_id = @fee_id", p);

    if (affected <= 0) {
        errorMessage = String::IsNullOrWhiteSpace(db_->LastError)
            ? "Failed to delete fee record."
            : db_->LastError;
        return false;
    }

    return true;
}