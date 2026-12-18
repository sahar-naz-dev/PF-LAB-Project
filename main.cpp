// main.cpp - window, main menu and screen switching (shared by the whole group)
//
// Build (Linux):   g++ main.cpp -o hospital -std=c++17 -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
// Run:             ./hospital          (GUI)
//                  ./hospital --test   (automated tests in the terminal)
#include "common.h"
#include "patient.h"    // Sahar
#include "doctor.h"     // Zainab
#include "billing.h"    // Maryam
#include "tests.h"      // Maryam
#include <cstring>

enum Screen { MENU, PATIENTS, DOCTORS, APPOINTMENTS, BILLING };

static void LoadAll() { LoadPatients(); LoadDoctors(); LoadAppointments(); LoadBills(); }
static void SaveAll() { SavePatients(); SaveDoctors(); SaveAppointments(); SaveBills(); }

int main(int argc, char** argv) {
    if (argc > 1 && strcmp(argv[1], "--test") == 0) return RunTests();

    InitWindow(1000, 650, "Hospital Management System");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);          // ESC goes back to the menu instead of closing the program

    LoadAll();
    if (doctors.empty()) {         // sample doctors so the demo is not empty on first run
        AddDoctor("Dr. Sara Ahmed", "Cardiology",  "9am-1pm", "1500");
        AddDoctor("Dr. Omar Khan",  "Dermatology", "2pm-6pm", "1000");
        AddDoctor("Dr. Ayesha Ali", "Pediatrics",  "10am-2pm", "1200");
        SaveDoctors();
    }

    Screen screen = MENU;
    bool running = true;

    while (running && !WindowShouldClose()) {
        Screen current = screen;   // decide once per frame so a click doesn't leak into the next screen

        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (current == MENU) {
            DrawText("HOSPITAL MANAGEMENT SYSTEM", 215, 70, 36, DARKBLUE);
            DrawText("Programming Fundamentals Lab Project", 320, 120, 20, DARKGRAY);

            if (Button({300, 180, 400, 56}, "Patient Registration & Search")) { screen = PATIENTS;     activeBox = nullptr; }
            if (Button({300, 255, 400, 56}, "Doctor Information"))            { screen = DOCTORS;      activeBox = nullptr; }
            if (Button({300, 330, 400, 56}, "Appointments"))                  { screen = APPOINTMENTS; activeBox = nullptr; }
            if (Button({300, 405, 400, 56}, "Billing System"))                { screen = BILLING;      activeBox = nullptr; }
            if (Button({300, 480, 400, 56}, "Save & Exit", Color{255, 190, 190, 255})) running = false;

            DrawText("Sahar: Patients    Zainab: Doctors & Appointments    Maryam: Billing & Testing",
                     135, 590, 18, GRAY);
        } else {
            DrawRectangle(0, 0, 1000, 60, DARKBLUE);
            if (Button({15, 14, 95, 32}, "< Menu") || IsKeyPressed(KEY_ESCAPE)) { screen = MENU; activeBox = nullptr; }
            const char* title = current == PATIENTS ? "Patients"
                              : current == DOCTORS ? "Doctors"
                              : current == APPOINTMENTS ? "Appointments" : "Billing";
            DrawText(title, 135, 17, 28, WHITE);

            switch (current) {
                case PATIENTS:     PatientScreen();     break;
                case DOCTORS:      DoctorScreen();      break;
                case APPOINTMENTS: AppointmentScreen(); break;
                case BILLING:      BillingScreen();     break;
                default: break;
            }
        }

        if (GetTime() < statusUntil) DrawText(statusMsg.c_str(), 20, 618, 20, MAROON);
        EndDrawing();
    }

    SaveAll();
    CloseWindow();
    return 0;
}
