// tests.h - automated tests (run with:  ./hospital --test)   (Member: MARYAM)
// These test the LOGIC only (no window needed), so they run in the terminal.
#pragma once
#include "common.h"
#include "patient.h"
#include "doctor.h"
#include "billing.h"
#include <iostream>
#include <cstdio>

inline int testPass = 0, testFail = 0;

#define CHECK(cond) do { if (cond) { testPass++; } else { testFail++; \
    cout << "  FAIL: " #cond "   (line " << __LINE__ << ")\n"; } } while (0)

inline void ResetData() { patients.clear(); doctors.clear(); appointments.clear(); bills.clear(); }

inline int RunTests() {
    cout << "Running Hospital Management System tests...\n";

    cout << "[1] Billing calculation\n";
    CHECK(CalculateTotal(500, 200, 1000, 10) == 1530);
    CHECK(CalculateTotal(500, 0, 0, 0) == 500);
    CHECK(CalculateTotal(500, 200, 300, 100) == 0);
    CHECK(CalculateTotal(1000, 0, 0, 150) == 0);      // discount above 100 is clamped
    CHECK(CalculateTotal(0, 0, 0, 20) == 0);

    cout << "[2] Date validation\n";
    CHECK(ValidDate("15-12-2026"));
    CHECK(ValidDate("29-02-2028"));                   // leap year
    CHECK(!ValidDate("29-02-2027"));                  // not a leap year
    CHECK(!ValidDate("31-04-2026"));                  // April has 30 days
    CHECK(!ValidDate("2026-12-15"));                  // wrong order
    CHECK(!ValidDate("15/12/2026"));                  // wrong separator
    CHECK(!ValidDate("1-1-2026"));                    // missing zeros
    CHECK(!ValidDate(""));

    cout << "[3] Phone validation\n";
    CHECK(ValidPhone("03001234567"));
    CHECK(!ValidPhone("0300123"));
    CHECK(!ValidPhone("0300abc4567"));
    CHECK(!ValidPhone(""));

    cout << "[4] Patient registration + search\n";
    ResetData();
    CHECK(NextId(patients) == 1);
    CHECK(AddPatient("", "30", "M", "03001234567", "Fever") != "");            // empty name
    CHECK(AddPatient("Ali Khan", "0", "M", "03001234567", "Fever") != "");     // bad age
    CHECK(AddPatient("Ali Khan", "130", "M", "03001234567", "Fever") != "");   // bad age
    CHECK(AddPatient("Ali Khan", "30", "", "03001234567", "Fever") != "");     // no gender
    CHECK(AddPatient("Ali Khan", "30", "M", "123", "Fever") != "");            // bad phone
    CHECK(patients.empty());
    CHECK(AddPatient("Ali Khan", "30", "M", "03001234567", "Fever") == "");
    CHECK(AddPatient("Sana Malik", "25", "F", "03217654321", "") == "");
    CHECK(patients.size() == 2);
    CHECK(patients[1].id == 2);
    CHECK(patients[1].disease == "-");
    CHECK(SearchPatients("KHAN").size() == 1);         // case-insensitive partial name
    CHECK(SearchPatients("ali").size() == 2);          // "Ali Khan" and "Sana Malik" both contain "ali"
    CHECK(SearchPatients("MALIK").size() == 1);
    CHECK(SearchPatients("2").size() >= 1);            // ID 2 (also matches phone digits)
    CHECK(SearchPatients("0321").size() == 1);         // phone
    CHECK(SearchPatients("").size() == 2);             // empty search = everyone
    CHECK(SearchPatients("zzz").empty());

    cout << "[5] Doctors + appointments\n";
    CHECK(AddDoctor("", "Cardiology", "9am-1pm", "1500") != "");
    CHECK(AddDoctor("Dr. Sara", "Cardiology", "9am-1pm", "0") != "");
    CHECK(doctors.empty());
    CHECK(AddDoctor("Dr. Sara", "Cardiology", "9am-1pm", "1500") == "");
    CHECK(AddDoctor("Dr. Omar", "Dermatology", "2pm-6pm", "1000") == "");
    CHECK(SearchDoctors("cardio").size() == 1);
    CHECK(BookAppointment("1", "1", "20-12-2026") == "");
    CHECK(BookAppointment("1", "1", "20-12-2026") != "");   // duplicate
    CHECK(BookAppointment("1", "2", "20-12-2026") == "");   // different doctor is fine
    CHECK(BookAppointment("99", "1", "20-12-2026") != "");  // unknown patient
    CHECK(BookAppointment("1", "99", "20-12-2026") != "");  // unknown doctor
    CHECK(BookAppointment("1", "1", "32-12-2026") != "");   // bad date
    CHECK(BookAppointment("", "1", "20-12-2026") != "");    // empty field
    CHECK(appointments.size() == 2);
    CancelAppointment(1);
    CHECK(appointments.size() == 1);
    DeleteDoctor(2);                                        // also removes their appointments
    CHECK(doctors.size() == 1 && appointments.empty());

    cout << "[6] Billing flow\n";
    CHECK(GenerateBill("1", "1", "500", "2000", "10") == "");
    CHECK(bills.size() == 1);
    CHECK(bills[0].consultFee == 1500);                     // taken from the doctor
    CHECK(bills[0].total == 3600);                          // (1500+500+2000) - 10%
    CHECK(!bills[0].paid);
    CHECK(GenerateBill("99", "1", "0", "0", "0") != "");    // unknown patient
    CHECK(GenerateBill("1", "99", "0", "0", "0") != "");    // unknown doctor
    CHECK(GenerateBill("1", "1", "0", "0", "150") != "");   // discount too high
    CHECK(GenerateBill("1", "1", "", "", "") == "");        // empty charges count as 0
    CHECK(bills[1].total == 1500);
    long long paid, pending;
    BillTotals(paid, pending);
    CHECK(paid == 0 && pending == 5100);
    CHECK(MarkPaid(1));
    CHECK(!MarkPaid(99));
    BillTotals(paid, pending);
    CHECK(paid == 3600 && pending == 1500);

    cout << "[7] Save / load files\n";
    SavePatients("test_patients.txt");
    SaveDoctors("test_doctors.txt");
    SaveBills("test_bills.txt");
    ResetData();
    LoadPatients("test_patients.txt");
    LoadDoctors("test_doctors.txt");
    LoadBills("test_bills.txt");
    CHECK(patients.size() == 2 && patients[0].name == "Ali Khan");
    CHECK(doctors.size() == 1 && doctors[0].fee == 1500);
    CHECK(bills.size() == 2 && bills[0].paid && !bills[1].paid);
    CHECK(WriteReceipt(1));
    CHECK(!WriteReceipt(99));
    remove("test_patients.txt"); remove("test_doctors.txt"); remove("test_bills.txt");
    remove("receipt_1.txt");

    cout << "\nResult: " << testPass << " passed, " << testFail << " failed\n";
    return testFail == 0 ? 0 : 1;
}
