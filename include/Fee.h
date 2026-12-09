#pragma once

using namespace System;
using namespace System::Data;

public ref class Fee {
private:
    int feeId;
    int studentId;
    int semesterId;
    double amountDue;
    double amountPaid;
    Nullable<DateTime> paymentDate;

public:
    Fee();
    Fee(
        int feeId,
        int studentId,
        int semesterId,
        double amountDue,
        double amountPaid,
        Nullable<DateTime> paymentDate
    );

    property int FeeId {
        int get() { return feeId; }
        void set(int value) { feeId = value; }
    }

    property int StudentId {
        int get() { return studentId; }
        void set(int value) { studentId = value; }
    }

    property int SemesterId {
        int get() { return semesterId; }
        void set(int value) { semesterId = value; }
    }

    property double AmountDue {
        double get() { return amountDue; }
        void set(double value) { amountDue = value; }
    }

    property double AmountPaid {
        double get() { return amountPaid; }
        void set(double value) { amountPaid = value; }
    }

    property Nullable<DateTime> PaymentDate {
        Nullable<DateTime> get() { return paymentDate; }
        void set(Nullable<DateTime> value) { paymentDate = value; }
    }

    property double Balance {
        double get() { return amountDue - amountPaid; }
    }

    String^ GetDisplaySummary();

    static Fee^ FromRow(DataRow^ row);

private:
    static bool HasColumn(DataRow^ row, String^ columnName);
    static int ReadInt32(DataRow^ row, String^ columnName);
    static double ReadDouble(DataRow^ row, String^ columnName, double defaultValue);
    static Nullable<DateTime> ReadNullableDateTime(DataRow^ row, String^ columnName);
};