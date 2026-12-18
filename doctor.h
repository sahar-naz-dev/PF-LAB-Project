// doctor.h - Doctor information + appointments           (Member: ZAINAB)
#pragma once
#include "common.h"

// ===================== LOGIC: DOCTORS =====================

inline void SaveDoctors(const string& file = "doctors.txt") {
    ofstream out(file);
    for (const auto& d : doctors)
        out << d.id << '|' << d.name << '|' << d.specialization << '|' << d.timing << '|' << d.fee << '\n';
}

inline void LoadDoctors(const string& file = "doctors.txt") {
    doctors.clear();
    ifstream in(file);
    string line;
    while (getline(in, line)) {
        vector<string> f = Split(line);
        if (f.size() < 5) continue;
        doctors.push_back({ToInt(f[0]), f[1], f[2], f[3], ToInt(f[4])});
    }
}

// returns "" on success, otherwise an error message
inline string AddDoctor(const string& name, const string& spec, const string& timing, const string& feeStr) {
    if (name.empty())   return "Doctor name cannot be empty";
    if (spec.empty())   return "Enter specialization";
    if (timing.empty()) return "Enter timing (e.g. 9am-1pm)";
    int fee = ToInt(feeStr);
    if (fee <= 0)       return "Fee must be greater than 0";
    doctors.push_back({NextId(doctors), name, spec, timing, fee});
    return "";
}

// search doctors by name or specialization
inline vector<int> SearchDoctors(const string& query) {
    vector<int> result;
    string q = Lower(query);
    for (int i = 0; i < (int)doctors.size(); i++) {
        if (q.empty() || Lower(doctors[i].name).find(q) != string::npos
                      || Lower(doctors[i].specialization).find(q) != string::npos)
            result.push_back(i);
    }
    return result;
}

// delete a doctor (and their appointments)
inline void DeleteDoctor(int id) {
    doctors.erase(remove_if(doctors.begin(), doctors.end(),
                            [id](const Doctor& d) { return d.id == id; }), doctors.end());
    appointments.erase(remove_if(appointments.begin(), appointments.end(),
                                 [id](const Appointment& a) { return a.doctorId == id; }), appointments.end());
}

// ===================== LOGIC: APPOINTMENTS =====================

inline void SaveAppointments(const string& file = "appointments.txt") {
    ofstream out(file);
    for (const auto& a : appointments)
        out << a.id << '|' << a.patientId << '|' << a.doctorId << '|' << a.date << '\n';
}

inline void LoadAppointments(const string& file = "appointments.txt") {
    appointments.clear();
    ifstream in(file);
    string line;
    while (getline(in, line)) {
        vector<string> f = Split(line);
        if (f.size() < 4) continue;
        appointments.push_back({ToInt(f[0]), ToInt(f[1]), ToInt(f[2]), f[3]});
    }
}

// date must look like DD-MM-YYYY and be a real calendar date
inline bool ValidDate(const string& d) {
    if (d.size() != 10 || d[2] != '-' || d[5] != '-') return false;
    for (int i : {0, 1, 3, 4, 6, 7, 8, 9}) if (!isdigit((unsigned char)d[i])) return false;
    int day = ToInt(d.substr(0, 2)), mon = ToInt(d.substr(3, 2)), yr = ToInt(d.substr(6, 4));
    if (yr < 2024 || yr > 2100 || mon < 1 || mon > 12) return false;
    int daysIn[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = (yr % 4 == 0 && yr % 100 != 0) || (yr % 400 == 0);
    int maxDay = daysIn[mon - 1] + ((mon == 2 && leap) ? 1 : 0);
    return day >= 1 && day <= maxDay;
}

inline bool IsDuplicateAppointment(int pid, int did, const string& date) {
    for (const auto& a : appointments)
        if (a.patientId == pid && a.doctorId == did && a.date == date) return true;
    return false;
}

// returns "" on success, otherwise an error message
inline string BookAppointment(const string& pidStr, const string& didStr, const string& date) {
    if (pidStr.empty() || didStr.empty()) return "Enter both Patient ID and Doctor ID";
    int pid = ToInt(pidStr), did = ToInt(didStr);
    if (!FindPatient(pid)) return "No patient with that ID";
    if (!FindDoctor(did))  return "No doctor with that ID";
    if (!ValidDate(date))  return "Date must be DD-MM-YYYY (e.g. 20-12-2026)";
    if (IsDuplicateAppointment(pid, did, date)) return "This appointment is already booked";
    appointments.push_back({NextId(appointments), pid, did, date});
    return "";
}

inline void CancelAppointment(int id) {
    appointments.erase(remove_if(appointments.begin(), appointments.end(),
                                 [id](const Appointment& a) { return a.id == id; }), appointments.end());
}

// ===================== SCREEN: DOCTORS =====================

inline TextBox dName  {{20, 130, 280, 32}, "", 20, false};
inline TextBox dSpec  {{20, 195, 280, 32}, "", 16, false};
inline TextBox dTime  {{20, 260, 280, 32}, "", 12, false};
inline TextBox dFee   {{20, 325, 280, 32}, "", 6,  true};
inline TextBox dSearch{{350, 130, 400, 32}, "", 20, false};
inline int dScroll = 0;

inline void DoctorScreen() {
    DrawText("Add Doctor", 20, 85, 22, DARKBLUE);
    DrawTextBox(dName, "Doctor name (e.g. Dr. Sara)");
    DrawTextBox(dSpec, "Specialization");
    DrawTextBox(dTime, "Timing (e.g. 9am-1pm)");
    DrawTextBox(dFee,  "Consultation fee (Rs)");

    if (Button({20, 375, 135, 36}, "Add Doctor", Color{170, 235, 170, 255})) {
        string err = AddDoctor(dName.text, dSpec.text, dTime.text, dFee.text);
        if (err.empty()) {
            dName.text.clear(); dSpec.text.clear(); dTime.text.clear(); dFee.text.clear();
            SaveDoctors(); SetStatus("Doctor added successfully");
        } else SetStatus(err);
    }
    if (Button({165, 375, 135, 36}, "Clear")) {
        dName.text.clear(); dSpec.text.clear(); dTime.text.clear(); dFee.text.clear();
    }

    DrawText("Doctors List", 350, 85, 22, DARKBLUE);
    DrawTextBox(dSearch, "Search by name or specialization");
    vector<int> res = SearchDoctors(dSearch.text);

    const int rowH = 28, visible = 14;
    float wheel = GetMouseWheelMove();
    if (GetMousePosition().x > 340) { if (wheel > 0) dScroll--; else if (wheel < 0) dScroll++; }
    dScroll = min(max(dScroll, 0), max(0, (int)res.size() - visible));

    DrawText("ID", 350, 176, 16, DARKGRAY);       DrawText("Name", 395, 176, 16, DARKGRAY);
    DrawText("Specialization", 570, 176, 16, DARKGRAY); DrawText("Timing", 715, 176, 16, DARKGRAY);
    DrawText("Fee", 830, 176, 16, DARKGRAY);
    DrawLine(340, 198, 980, 198, DARKGRAY);

    int deleteId = -1;
    for (int k = 0; k < visible && dScroll + k < (int)res.size(); k++) {
        const Doctor& d = doctors[res[dScroll + k]];
        int y = 202 + k * rowH;
        if (k % 2 == 0) DrawRectangle(340, y, 640, rowH, Color{235, 242, 250, 255});
        DrawText(to_string(d.id).c_str(), 350, y + 6, 16, BLACK);
        DrawText(Trunc(d.name, 18).c_str(), 395, y + 6, 16, BLACK);
        DrawText(Trunc(d.specialization, 14).c_str(), 570, y + 6, 16, BLACK);
        DrawText(Trunc(d.timing, 12).c_str(), 715, y + 6, 16, BLACK);
        DrawText(to_string(d.fee).c_str(), 830, y + 6, 16, BLACK);
        if (Button({925, (float)(y + 3), 50, 22}, "Del", Color{255, 170, 170, 255})) deleteId = d.id;
    }
    if (deleteId != -1) {
        DeleteDoctor(deleteId); SaveDoctors(); SaveAppointments();
        SetStatus("Doctor deleted (and their appointments)");
    }
}

// ===================== SCREEN: APPOINTMENTS =====================

inline TextBox aPid {{20, 130, 280, 32}, "", 6,  true};
inline TextBox aDid {{20, 195, 280, 32}, "", 6,  true};
inline TextBox aDate{{20, 260, 280, 32}, "", 10, false};
inline int aScroll = 0;

inline void AppointmentScreen() {
    DrawText("Book Appointment", 20, 85, 22, DARKBLUE);
    DrawTextBox(aPid,  "Patient ID");
    DrawTextBox(aDid,  "Doctor ID");
    DrawTextBox(aDate, "Date (DD-MM-YYYY)");

    // live lookup so the user can confirm they typed the right IDs
    if (!aPid.text.empty()) {
        Patient* p = FindPatient(ToInt(aPid.text));
        DrawText(p ? ("Patient: " + p->name).c_str() : "Patient not found", 20, 305, 16, p ? DARKGREEN : MAROON);
    }
    if (!aDid.text.empty()) {
        Doctor* d = FindDoctor(ToInt(aDid.text));
        DrawText(d ? ("Doctor: " + d->name + " (" + d->timing + ")").c_str() : "Doctor not found", 20, 330, 16, d ? DARKGREEN : MAROON);
    }

    if (Button({20, 375, 135, 36}, "Book", Color{170, 235, 170, 255})) {
        string err = BookAppointment(aPid.text, aDid.text, aDate.text);
        if (err.empty()) {
            aPid.text.clear(); aDid.text.clear(); aDate.text.clear();
            SaveAppointments(); SetStatus("Appointment booked");
        } else SetStatus(err);
    }
    if (Button({165, 375, 135, 36}, "Clear")) { aPid.text.clear(); aDid.text.clear(); aDate.text.clear(); }

    DrawText("All Appointments", 350, 85, 22, DARKBLUE);
    DrawText(("Total: " + to_string(appointments.size())).c_str(), 350, 120, 18, DARKGRAY);

    const int rowH = 28, visible = 14;
    float wheel = GetMouseWheelMove();
    if (GetMousePosition().x > 340) { if (wheel > 0) aScroll--; else if (wheel < 0) aScroll++; }
    aScroll = min(max(aScroll, 0), max(0, (int)appointments.size() - visible));

    DrawText("ID", 350, 176, 16, DARKGRAY);      DrawText("Patient", 395, 176, 16, DARKGRAY);
    DrawText("Doctor", 555, 176, 16, DARKGRAY);  DrawText("Date", 715, 176, 16, DARKGRAY);
    DrawLine(340, 198, 980, 198, DARKGRAY);

    int cancelId = -1;
    for (int k = 0; k < visible && aScroll + k < (int)appointments.size(); k++) {
        const Appointment& a = appointments[aScroll + k];
        int y = 202 + k * rowH;
        if (k % 2 == 0) DrawRectangle(340, y, 640, rowH, Color{235, 242, 250, 255});
        DrawText(to_string(a.id).c_str(), 350, y + 6, 16, BLACK);
        DrawText(Trunc(PatientName(a.patientId), 16).c_str(), 395, y + 6, 16, BLACK);
        DrawText(Trunc(DoctorName(a.doctorId), 16).c_str(), 555, y + 6, 16, BLACK);
        DrawText(a.date.c_str(), 715, y + 6, 16, BLACK);
        if (Button({890, (float)(y + 3), 85, 22}, "Cancel", Color{255, 170, 170, 255})) cancelId = a.id;
    }
    if (cancelId != -1) { CancelAppointment(cancelId); SaveAppointments(); SetStatus("Appointment cancelled"); }
}
