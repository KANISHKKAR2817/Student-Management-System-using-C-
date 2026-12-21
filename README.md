# Student Management System (C++)

A console-based Student Management System built in C++ with persistent file storage.

## Features

- **Add New Student** — stores name, roll number, course, email ID, contact number, and address (prevents duplicate roll numbers).
- **Display All Students** — lists all saved records along with the total count.
- **Modify Student** — updates an existing student's details by roll number.
- **Search Student** — looks up a student by roll number.
- **Delete Student** — removes a student record with confirmation (`Y/N`).
- **Persistent Storage** — records are saved to `studentRecord.txt` (pipe-delimited `|`) and loaded automatically on startup.
- **Input Validation** — rejects empty inputs, values containing `|`, and invalid menu choices.

## Build & Run

### Standard (`g++` / `clang++`)

```bash
g++ -std=gnu++14 student_management_system.cpp -o student_management_system
./student_management_system
```

### macOS (if Command Line Tools cannot find `<iostream>`)

```bash
g++ -std=gnu++14 -isystem /Library/Developer/CommandLineTools/SDKs/MacOSX.sdk/usr/include/c++/v1 student_management_system.cpp -o student_management_system
./student_management_system
```

## Project Structure

- `student_management_system.cpp` — main C++ source code
- `studentRecord.txt` — generated automatically at runtime to store records (ignored by Git)
