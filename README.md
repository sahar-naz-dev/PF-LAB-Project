# Hospital Management System (C++ / raylib)

Programming Fundamentals lab project. Everything is in one folder:

| File | Owner | What it contains |
|---|---|---|
| `common.h` | everyone | structs (Patient, Doctor, Appointment, Bill), Button and TextBox helpers |
| `patient.h` | **Sahar** | patient registration, search (name / ID / phone), delete, save/load |
| `doctor.h` | **Zainab** | doctor info, appointments (book / cancel, date + duplicate checks), save/load |
| `billing.h` | **Maryam** | bill calculation, mark paid, receipt file, totals |
| `tests.h` | **Maryam** | 70+ automated checks of the logic |
| `main.cpp` | shared | window, main menu, switching between screens |
| `CMakeLists.txt` | shared | optional CMake build |

Data is saved automatically to `patients.txt`, `doctors.txt`, `appointments.txt`, `bills.txt` in the folder you run the program from.

## How to run

Needs a C++17 compiler and the raylib library.

**Windows (easiest):** install raylib from raylib.com/ (the Windows installer includes the compiler and an editor), or with MSYS2 run `pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-raylib` in the MSYS2 UCRT64 terminal. Then, inside the project folder:

```
g++ main.cpp -o hospital.exe -std=c++17 -lraylib -lopengl32 -lgdi32 -lwinmm
hospital.exe
```

**Linux (Ubuntu/Debian):** install raylib (build from source or `sudo apt install libraylib-dev` if your version has it), then:

```
g++ main.cpp -o hospital -std=c++17 -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./hospital
```

**macOS:** `brew install raylib`, then:

```
g++ main.cpp -o hospital -std=c++17 $(pkg-config --cflags --libs raylib)
./hospital
```

**CMake (any OS, downloads raylib automatically if missing):**

```
cmake -B build
cmake --build build
./build/hospital
```

**Run the automated tests (no window):** `./hospital --test`

## Using the program

1. Main menu → pick a section. `Esc` or `< Menu` goes back.
2. Click a text box and type. Mouse wheel scrolls long lists.
3. Order to try: add patients → check doctors (3 samples are created on first run) → book an appointment using the Patient ID and Doctor ID → generate a bill → click **Pay** and **Receipt**.

## Teamwork tips (3 people, one project)

- Each person edits only their own `.h` file, so you never conflict. Put the files in a shared Git repo (GitHub) or a shared folder.
- If someone needs a change in `common.h` or `main.cpp`, tell the others first.
- Compile and run `./hospital --test` before every submission.
