// patient.h - Patient registration + search            (Member: SAHAR)
#pragma once
#include "common.h"

// ===================== LOGIC =====================

inline void SavePatients(const string& file = "patients.txt") {
    ofstream out(file);
    for (const auto& p : patients)
        out << p.id << '|' << p.name << '|' << p.age << '|' << p.gender << '|' << p.phone << '|' << p.disease << '\n';
}

inline void LoadPatients(const string& file = "patients.txt") {
    patients.clear();
    ifstream in(file);
    string line;
    while (getline(in, line)) {
        vector<string> f = Split(line);
        if (f.size() < 6) continue;
        patients.push_back({ToInt(f[0]), f[1], ToInt(f[2]), f[3], f[4], f[5]});
    }
}

// phone must be 10-13 digits
inline bool ValidPhone(const string& p) { return AllDigits(p) && p.size() >= 10 && p.size() <= 13; }

// returns "" if the patient was added, otherwise an error message
inline string AddPatient(const string& name, const string& ageStr, const string& gender,
                         const string& phone, const string& disease) {
    if (name.empty()) return "Name cannot be empty";
    int age = ToInt(ageStr);
    if (ageStr.empty() || age < 1 || age > 120) return "Age must be between 1 and 120";
    if (gender.empty()) return "Enter gender (M / F)";
    if (!ValidPhone(phone)) return "Phone must be 10-13 digits";
    patients.push_back({NextId(patients), name, age, gender, phone, disease.empty() ? "-" : disease});
    return "";
}

// search by name (partial), exact ID, or phone (partial). Returns indexes into `patients`.
inline vector<int> SearchPatients(const string& query) {
    vector<int> result;
    string q = Lower(query);
    for (int i = 0; i < (int)patients.size(); i++) {
        const Patient& p = patients[i];
        bool match = q.empty()
                  || Lower(p.name).find(q) != string::npos
                  || to_string(p.id) == query
                  || p.phone.find(query) != string::npos;
        if (match) result.push_back(i);
    }
    return result;
}

// delete a patient (and their appointments)
inline void DeletePatient(int id) {
    patients.erase(remove_if(patients.begin(), patients.end(),
                             [id](const Patient& p) { return p.id == id; }), patients.end());
    appointments.erase(remove_if(appointments.begin(), appointments.end(),
                                 [id](const Appointment& a) { return a.patientId == id; }), appointments.end());
}

// ===================== SCREEN =====================

inline TextBox pName   {{20, 130, 280, 32}, "", 18, false};
inline TextBox pAge    {{20, 195, 280, 32}, "", 3,  true};
inline TextBox pGender {{20, 260, 280, 32}, "", 6,  false};
inline TextBox pPhone  {{20, 325, 280, 32}, "", 13, true};
inline TextBox pDisease{{20, 390, 280, 32}, "", 14, false};
inline TextBox pSearch {{350, 130, 400, 32}, "", 20, false};
inline int pScroll = 0;

inline void ClearPatientForm() {
    pName.text.clear(); pAge.text.clear(); pGender.text.clear();
    pPhone.text.clear(); pDisease.text.clear();
}

inline void PatientScreen() {
    DrawText("Register New Patient", 20, 85, 22, DARKBLUE);
    DrawTextBox(pName,    "Full name");
    DrawTextBox(pAge,     "Age");
    DrawTextBox(pGender,  "Gender (M / F)");
    DrawTextBox(pPhone,   "Phone (digits only)");
    DrawTextBox(pDisease, "Disease / complaint");

    if (Button({20, 440, 135, 36}, "Add Patient", Color{170, 235, 170, 255})) {
        string err = AddPatient(pName.text, pAge.text, pGender.text, pPhone.text, pDisease.text);
        if (err.empty()) { ClearPatientForm(); SavePatients(); SetStatus("Patient registered successfully"); }
        else SetStatus(err);
    }
    if (Button({165, 440, 135, 36}, "Clear")) ClearPatientForm();

    // ---- search + list ----
    DrawText("Search Patients", 350, 85, 22, DARKBLUE);
    DrawTextBox(pSearch, "Type a name, ID or phone number");
    vector<int> res = SearchPatients(pSearch.text);
    DrawText(("Results: " + to_string(res.size())).c_str(), 770, 138, 18, DARKGRAY);

    const int rowH = 28, visible = 14;
    float wheel = GetMouseWheelMove();
    if (GetMousePosition().x > 340) { if (wheel > 0) pScroll--; else if (wheel < 0) pScroll++; }
    pScroll = min(max(pScroll, 0), max(0, (int)res.size() - visible));

    DrawText("ID", 350, 176, 16, DARKGRAY);   DrawText("Name", 395, 176, 16, DARKGRAY);
    DrawText("Age", 560, 176, 16, DARKGRAY);  DrawText("Gender", 610, 176, 16, DARKGRAY);
    DrawText("Phone", 690, 176, 16, DARKGRAY); DrawText("Disease", 805, 176, 16, DARKGRAY);
    DrawLine(340, 198, 980, 198, DARKGRAY);

    int deleteId = -1;
    for (int k = 0; k < visible && pScroll + k < (int)res.size(); k++) {
        const Patient& p = patients[res[pScroll + k]];
        int y = 202 + k * rowH;
        if (k % 2 == 0) DrawRectangle(340, y, 640, rowH, Color{235, 242, 250, 255});
        DrawText(to_string(p.id).c_str(), 350, y + 6, 16, BLACK);
        DrawText(Trunc(p.name, 17).c_str(), 395, y + 6, 16, BLACK);
        DrawText(to_string(p.age).c_str(), 560, y + 6, 16, BLACK);
        DrawText(p.gender.c_str(), 610, y + 6, 16, BLACK);
        DrawText(p.phone.c_str(), 690, y + 6, 16, BLACK);
        DrawText(Trunc(p.disease, 12).c_str(), 805, y + 6, 16, BLACK);
        if (Button({925, (float)(y + 3), 50, 22}, "Del", Color{255, 170, 170, 255})) deleteId = p.id;
    }
    if (deleteId != -1) { DeletePatient(deleteId); SavePatients(); SetStatus("Patient deleted"); }
}
