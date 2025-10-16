# Library Management System (lms)

## Project Overview

This is a simple Library Management System written in C++.

## Project Folder Structure

```
lms/
├── build/              # Compiled binaries (auto-generated)
├── data/               # Data files (auto-generated)
├── src/                # Source code
│   ├── main.cpp        # Modern C++ version
│   └── main_legacy.cpp # Turbo C++ legacy version
└── .gitignore
├── README.md
```

## How to Build and Run

### On macOS/Linux

1. Build the project:
   ```sh
   g++ src/main.cpp -o build/main
   ```
2. Run the program:
   ```sh
   ./build/main
   ```

### On Windows

1. Build the project:
   ```sh
   g++ src/main.cpp -o build/main.exe
   ```
2. Run the program:
   ```sh
   .\build\main.exe
   ```

Ensure you have a C++ compiler (such as g++) installed. The application will automatically create the necessary `data` directory and files on first run.
