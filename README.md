# Student Record Management System

CS-222 (Data Structures & Algorithms) semester project — GIKI, Fall 2026.

Team: Momin, Qasim, Noor, Furqan.

A C++ desktop GUI app (wxWidgets) for managing student academic records,
built using core DSA concepts instead of STL containers.

## Project layout

Each team member owns a folder:

- `Furqan/` — Student model (`Student.h`), singly linked list (`StudentList`)
  with merge sort by name / CGPA / registration number.
- `Qasim/` — Hash table (`HashTable`, separate chaining) for O(1) lookup by
  registration number, and `StudentRepository` tying the list, hash table
  and undo stack together.
- `Noor/` — Roles and permissions (`Role`), the pending-request queue
  (`RequestQueue`), and file persistence (`FileManager`), including CSV
  import for class lists and attendance.
- `Momin/` — wxWidgets GUI (`MainFrame`), app entry point (`main.cpp`), and
  the `assets/` folder (GIKI logo).

## Features

- Add / update / delete / search / sort student records
- Role-based access (Admin / Faculty / Student) with password-gated role
  switching
- Faculty and Student additions go through an approval queue; Admin can
  add directly
- Undo last deletion (up to 50 deep)
- Save / load to a plain text file next to the executable
- CSV import: a class list (`RegNo,Name,Department,Semester`) to bulk-add
  students, or an exported attendance sheet (`RegNo,Name,<P/A per class
  day>...`, 3 header rows) to bulk-update attendance — the percentage is
  computed from the P/A marks, no precomputed column needed. Class list
  import is Admin-only, attendance import is available to Admin and
  Faculty
- Attendance eligibility and academic standing based on GIKI's actual
  rules (80% attendance required for exam eligibility, CGPA below 2.00
  means academic probation), looked up by registration number on the
  Academics tab
- Dark, gold-accented UI with a custom rounded-button style

## Building on Windows (MSYS2 / MinGW-w64)

Install the toolchain once:

```bash
pacman -S mingw-w64-x86_64-cmake mingw-w64-x86_64-wxwidgets3.2-msw mingw-w64-x86_64-ninja
```

Then build (run from a shell where MSYS2's `mingw64/bin` comes before any
space-containing `PATH` entries):

```bash
cmake -G Ninja -B build
cmake --build build
```

`StudentRecordManagementSystem.exe` ends up in `build/`, along with a copy
of `assets/` (GIKI logo) that CMake copies there automatically.
`students.txt` is created next to the executable on first save.

## Building on Linux

Install the toolchain once (Debian/Ubuntu):

```bash
sudo apt install build-essential cmake libwxgtk3.2-dev
```

Then build:

```bash
cmake -B build
cmake --build build
```

The resulting executable is `build/StudentRecordManagementSystem`.

## Known issues

- On Windows, `cmake -G Ninja -B build` can fail to locate wxWidgets with an
  error like `wx/version.h file not found in C:/Program;C:/Program` if any
  directory in `PATH` contains a space (e.g. `C:\Program Files\...`). Run the
  configure step from a shell where MSYS2's `mingw64/bin` is placed before
  any space-containing paths, or strip those paths for the command.
- Hardcoded role passwords, no automated tests, single-file persistence —
  acceptable tradeoffs for the scope of this class project.
