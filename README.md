# Skip List — Student Records (C++)

This repository contains a Skip List implementation in C++ used to store and search simple `Student` records (ID, Name, Age). The main source file is `true final.cpp` (original student project file).

## Features
- Skip List insertion with randomized levels
- Search by student ID
- Console UI for inserting multiple student records and searching
- Displays skip list contents per level

## Files
- `true final.cpp` — C++ source implementing the skip list and a simple console interface.
- `README.md` — This file.

## Build & Run
Requires a C++ compiler (g++ or similar).

Compile:

```bash
g++ "true final.cpp" -o skiplist -std=c++11
```

Run:

```bash
./skiplist
```

Follow the prompts to insert student records (enter `-1` as ID to stop), then search by ID.

## Notes
- The implementation uses a fixed maximum level and a randomized level generator (probability 0.5).
- This is a teaching/demo project — consider adding proper memory management and input validation for production code.

## License
You can add a license if you want (MIT recommended for student projects).
