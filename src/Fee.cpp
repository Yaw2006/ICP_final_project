#include "Fee.h"

using namespace System::Globalization;

Fee::Fee() {
    feeId = 0;
    studentId = 0;
    semesterId = 0;
    amountDue = 0.0;
    amountPaid = 0.0;
    paymentDate = Nullable<DateTime>();
}

Fee::Fee(
    int feeId,
    int studentId,
    int semesterId,
    double amountDue,
    double amountPaid,
    Nullable<DateTime> paymentDate
) {
    this->feeId = feeId;
    this->studentId = studentId;
    this->semesterId = semesterId;
    this->amountDue = amountDue;
    this->amountPaid = amountPaid;
    this->paymentDate = paymentDate;
}

String^ Fee::GetDisplaySummary() {
    return String::Format(
        "Student #{0} (Sem #{1}): Paid {2:0.00} / Due {3:0.00} (Bal: {4:0.00})",
        StudentId,
        SemesterId,
        AmountPaid,
        AmountDue,
        Balance
    );
}

bool Fee::HasColumn(DataRow^ row, String^ columnName) {
    return row != nullptr && row->Table != nullptr && row->Table->Columns->Contains(columnName);
}

int Fee::ReadInt32(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return 0;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return 0;
    }
    return Convert::ToInt32(val, CultureInfo::InvariantCulture);
}

double Fee::ReadDouble(DataRow^ row, String^ columnName, double defaultValue) {
    if (!HasColumn(row, columnName)) {
        return defaultValue;
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return defaultValue;
    }
    return Convert::ToDouble(val, CultureInfo::InvariantCulture);
}

Nullable<DateTime> Fee::ReadNullableDateTime(DataRow^ row, String^ columnName) {
    if (!HasColumn(row, columnName)) {
        return Nullable<DateTime>();
    }
    Object^ val = row[columnName];
    if (val == nullptr || Convert::IsDBNull(val)) {
        return Nullable<DateTime>();
    }
    return Nullable<DateTime>(Convert::ToDateTime(val, CultureInfo::InvariantCulture));
}

Fee^ Fee::FromRow(DataRow^ row) {
    if (row == nullptr) {
        return nullptr;
    }

    Fee^ fee = gcnew Fee();
    fee->FeeId = ReadInt32(row, "fee_id");
    fee->StudentId = ReadInt32(row, "student_id");
    fee->SemesterId = ReadInt32(row, "semester_id");
    fee->AmountDue = ReadDouble(row, "amount_due", 0.0);
    fee->AmountPaid = ReadDouble(row, "amount_paid", 0.0);
    fee->PaymentDate = ReadNullableDateTime(row, "payment_date");
    return fee;
}