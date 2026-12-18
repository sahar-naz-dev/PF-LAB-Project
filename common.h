// common.h - shared data structures and UI helpers (used by ALL members)
#pragma once
#include "raylib.h"
#include <string>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <cctype>
#include <algorithm>
using namespace std;

// ------------------------- DATA -------------------------
struct Patient     { int id; string name; int age; string gender; string phone; string disease; };
struct Doctor      { int id; string name; string specialization; string timing; int fee; };
struct Appointment { int id; int patientId; int doctorId; string date; };
struct Bill        { int id; int patientId; int doctorId; int consultFee; int medicine; int room; int discount; int total; bool paid; };

// The whole program keeps its data in these four lists (loaded from / saved to .txt files)
inline vector<Patient>     patients;
inline vector<Doctor>      doctors;
inline vector<Appointment> appointments;
inline vector<Bill>        bills;

// ------------------------- STATUS MESSAGE (bottom of the window) -------------------------
inline string statusMsg;
inline double statusUntil = 0;
inline void SetStatus(const string& m) { statusMsg = m; statusUntil = GetTime() + 3.0; }

// ------------------------- HELPERS -------------------------
inline vector<string> Split(const string& s, char d = '|') {
    vector<string> out;
    string cur;
    for (char c : s) {
        if (c == d) { out.push_back(cur); cur.clear(); }
        else if (c != '\r') cur.push_back(c);
    }
    out.push_back(cur);
    return out;
}

inline string Lower(string s) {
    for (auto& c : s) c = (char)tolower((unsigned char)c);
    return s;
}

inline int ToInt(const string& s) { return atoi(s.c_str()); }

inline bool AllDigits(const string& s) {
    if (s.empty()) return false;
    for (char c : s) if (!isdigit((unsigned char)c)) return false;
    return true;
}

// shorten long text so it fits in a table column
inline string Trunc(const string& s, size_t n) { return s.size() <= n ? s : s.substr(0, n - 2) + ".."; }

// next free ID = (largest existing id) + 1
template <typename T>
int NextId(const vector<T>& v) {
    int m = 0;
    for (const auto& x : v) if (x.id > m) m = x.id;
    return m + 1;
}

inline Patient* FindPatient(int id) {
    for (auto& p : patients) if (p.id == id) return &p;
    return nullptr;
}
inline Doctor* FindDoctor(int id) {
    for (auto& d : doctors) if (d.id == id) return &d;
    return nullptr;
}
inline string PatientName(int id) { Patient* p = FindPatient(id); return p ? p->name : "(deleted)"; }
inline string DoctorName(int id)  { Doctor* d = FindDoctor(id);  return d ? d->name : "(deleted)"; }

// ------------------------- UI: BUTTON -------------------------
// returns true on the frame the mouse is released over the button
inline bool Button(Rectangle r, const char* label, Color base = LIGHTGRAY) {
    bool hover = CheckCollisionPointRec(GetMousePosition(), r);
    DrawRectangleRec(r, hover ? Color{170, 210, 255, 255} : base);
    DrawRectangleLinesEx(r, 2, DARKGRAY);
    int w = MeasureText(label, 16);
    DrawText(label, (int)(r.x + (r.width - w) / 2), (int)(r.y + (r.height - 16) / 2), 16, BLACK);
    return hover && IsMouseButtonReleased(MOUSE_LEFT_BUTTON);
}

// ------------------------- UI: TEXT BOX -------------------------
struct TextBox {
    Rectangle r;
    string text;
    int maxLen;
    bool numeric;   // true = digits only
};

inline TextBox* activeBox = nullptr;   // the box currently being typed into

inline void DrawTextBox(TextBox& t, const char* label) {
    Vector2 m = GetMousePosition();
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        if (CheckCollisionPointRec(m, t.r)) activeBox = &t;
        else if (activeBox == &t) activeBox = nullptr;
    }
    bool active = (activeBox == &t);
    if (active) {
        int c = GetCharPressed();
        while (c > 0) {
            bool ok = (c >= 32 && c <= 126 && c != '|') && (int)t.text.size() < t.maxLen;
            if (ok && t.numeric && !(c >= '0' && c <= '9')) ok = false;
            if (ok) t.text.push_back((char)c);
            c = GetCharPressed();
        }
        if (IsKeyPressed(KEY_BACKSPACE) && !t.text.empty()) t.text.pop_back();
    }
    DrawText(label, (int)t.r.x, (int)t.r.y - 18, 16, DARKGRAY);
    DrawRectangleRec(t.r, WHITE);
    DrawRectangleLinesEx(t.r, 2, active ? BLUE : GRAY);
    DrawText(t.text.c_str(), (int)t.r.x + 6, (int)(t.r.y + (t.r.height - 18) / 2), 18, BLACK);
}
