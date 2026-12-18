// billing.h - Billing system                              (Member: MARYAM)
#pragma once
#include "common.h"

// ===================== LOGIC =====================

inline void SaveBills(const string& file = "bills.txt") {
    ofstream out(file);
    for (const auto& b : bills)
        out << b.id << '|' << b.patientId << '|' << b.doctorId << '|' << b.consultFee << '|'
            << b.medicine << '|' << b.room << '|' << b.discount << '|' << b.total << '|' << (b.paid ? 1 : 0) << '\n';
}

inline void LoadBills(const string& file = "bills.txt") {
    bills.clear();
    ifstream in(file);
    string line;
    while (getline(in, line)) {
        vector<string> f = Split(line);
        if (f.size() < 9) continue;
        bills.push_back({ToInt(f[0]), ToInt(f[1]), ToInt(f[2]), ToInt(f[3]), ToInt(f[4]),
                         ToInt(f[5]), ToInt(f[6]), ToInt(f[7]), ToInt(f[8]) == 1});
    }
}

// total = (consultation + medicine + room) minus discount %
inline int CalculateTotal(int consult, int medicine, int room, int discountPercent) {
    if (discountPercent < 0)   discountPercent = 0;
    if (discountPercent > 100) discountPercent = 100;
    long long gross = (long long)consult + medicine + room;
    return (int)(gross - gross * discountPercent / 100);
}

// returns "" on success, otherwise an error message.
// The consultation fee is taken automatically from the doctor's record.
inline string GenerateBill(const string& pidStr, const string& didStr, const string& medStr,
                           const string& roomStr, const string& discStr) {
    if (pidStr.empty() || didStr.empty()) return "Enter both Patient ID and Doctor ID";
    Patient* p = FindPatient(ToInt(pidStr));
    Doctor*  d = FindDoctor(ToInt(didStr));
    if (!p) return "No patient with that ID";
    if (!d) return "No doctor with that ID";
    int disc = ToInt(discStr);
    if (disc < 0 || disc > 100) return "Discount must be between 0 and 100 %";
    int med = ToInt(medStr), room = ToInt(roomStr);
    int total = CalculateTotal(d->fee, med, room, disc);
    bills.push_back({NextId(bills), p->id, d->id, d->fee, med, room, disc, total, false});
    return "";
}

inline bool MarkPaid(int billId) {
    for (auto& b : bills) if (b.id == billId) { b.paid = true; return true; }
    return false;
}

inline void BillTotals(long long& paid, long long& pending) {
    paid = 0; pending = 0;
    for (const auto& b : bills) { if (b.paid) paid += b.total; else pending += b.total; }
}

// writes receipt_<id>.txt next to the program
inline bool WriteReceipt(int billId) {
    for (const auto& b : bills) {
        if (b.id != billId) continue;
        ofstream out("receipt_" + to_string(b.id) + ".txt");
        if (!out) return false;
        out << "========== HOSPITAL MANAGEMENT SYSTEM ==========\n"
            << "Receipt No   : " << b.id << "\n"
            << "Patient      : " << PatientName(b.patientId) << " (ID " << b.patientId << ")\n"
            << "Doctor       : " << DoctorName(b.doctorId) << "\n"
            << "------------------------------------------------\n"
            << "Consultation : Rs " << b.consultFee << "\n"
            << "Medicine     : Rs " << b.medicine << "\n"
            << "Room charges : Rs " << b.room << "\n"
            << "Discount     : " << b.discount << " %\n"
            << "------------------------------------------------\n"
            << "TOTAL        : Rs " << b.total << "\n"
            << "Status       : " << (b.paid ? "PAID" : "UNPAID") << "\n"
            << "================================================\n";
        return true;
    }
    return false;
}

// ===================== SCREEN =====================

inline TextBox bPid {{20, 130, 280, 30}, "", 6, true};
inline TextBox bDid {{20, 190, 280, 30}, "", 6, true};
inline TextBox bMed {{20, 250, 280, 30}, "", 6, true};
inline TextBox bRoom{{20, 310, 280, 30}, "", 6, true};
inline TextBox bDisc{{20, 370, 280, 30}, "", 3, true};
inline int bScroll = 0;

inline void ClearBillForm() {
    bPid.text.clear(); bDid.text.clear(); bMed.text.clear(); bRoom.text.clear(); bDisc.text.clear();
}

inline void BillingScreen() {
    DrawText("Generate Bill", 20, 85, 22, DARKBLUE);
    DrawTextBox(bPid,  "Patient ID");
    DrawTextBox(bDid,  "Doctor ID (consultation fee is automatic)");
    DrawTextBox(bMed,  "Medicine charges (Rs)");
    DrawTextBox(bRoom, "Room charges (Rs)");
    DrawTextBox(bDisc, "Discount (%)  0-100");

    if (Button({20, 420, 135, 36}, "Generate Bill", Color{170, 235, 170, 255})) {
        string err = GenerateBill(bPid.text, bDid.text, bMed.text, bRoom.text, bDisc.text);
        if (err.empty()) { ClearBillForm(); SaveBills(); SetStatus("Bill generated"); }
        else SetStatus(err);
    }
    if (Button({165, 420, 135, 36}, "Clear")) ClearBillForm();

    // live preview of the amount
    Doctor* d = bDid.text.empty() ? nullptr : FindDoctor(ToInt(bDid.text));
    if (d) {
        int disc = min(ToInt(bDisc.text), 100);
        int total = CalculateTotal(d->fee, ToInt(bMed.text), ToInt(bRoom.text), disc);
        DrawText(("Consultation fee: Rs " + to_string(d->fee)).c_str(), 20, 475, 16, DARKGRAY);
        DrawText(("Estimated total:  Rs " + to_string(total)).c_str(), 20, 500, 18, DARKGREEN);
    } else if (!bDid.text.empty()) {
        DrawText("Doctor not found", 20, 475, 16, MAROON);
    }

    // ---- bills list ----
    long long paid, pending;
    BillTotals(paid, pending);
    DrawText("All Bills", 350, 85, 22, DARKBLUE);
    DrawText(("Collected: Rs " + to_string(paid) + "     Pending: Rs " + to_string(pending)).c_str(), 350, 118, 18, DARKGRAY);

    const int rowH = 28, visible = 14;
    float wheel = GetMouseWheelMove();
    if (GetMousePosition().x > 340) { if (wheel > 0) bScroll--; else if (wheel < 0) bScroll++; }
    bScroll = min(max(bScroll, 0), max(0, (int)bills.size() - visible));

    DrawText("ID", 350, 176, 16, DARKGRAY);     DrawText("Patient", 390, 176, 16, DARKGRAY);
    DrawText("Doctor", 530, 176, 16, DARKGRAY); DrawText("Total", 670, 176, 16, DARKGRAY);
    DrawText("Status", 765, 176, 16, DARKGRAY);
    DrawLine(340, 198, 980, 198, DARKGRAY);

    int payId = -1, receiptId = -1;
    for (int k = 0; k < visible && bScroll + k < (int)bills.size(); k++) {
        const Bill& b = bills[bScroll + k];
        int y = 202 + k * rowH;
        if (k % 2 == 0) DrawRectangle(340, y, 640, rowH, Color{235, 242, 250, 255});
        DrawText(to_string(b.id).c_str(), 350, y + 6, 16, BLACK);
        DrawText(Trunc(PatientName(b.patientId), 14).c_str(), 390, y + 6, 16, BLACK);
        DrawText(Trunc(DoctorName(b.doctorId), 14).c_str(), 530, y + 6, 16, BLACK);
        DrawText(("Rs " + to_string(b.total)).c_str(), 670, y + 6, 16, BLACK);
        DrawText(b.paid ? "PAID" : "UNPAID", 765, y + 6, 16, b.paid ? DARKGREEN : MAROON);
        if (!b.paid && Button({835, (float)(y + 3), 60, 22}, "Pay", Color{170, 235, 170, 255})) payId = b.id;
        if (Button({905, (float)(y + 3), 70, 22}, "Receipt")) receiptId = b.id;
    }
    if (payId != -1)     { MarkPaid(payId); SaveBills(); SetStatus("Bill marked as paid"); }
    if (receiptId != -1) {
        if (WriteReceipt(receiptId)) SetStatus("Saved receipt_" + to_string(receiptId) + ".txt in the program folder");
        else SetStatus("Could not write the receipt file");
    }
}
