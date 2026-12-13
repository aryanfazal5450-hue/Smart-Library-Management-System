# Smart Library Management System — Simple Viva Layout

C++17 + Qt Widgets project with 10 pages, manual Singly/Doubly/Circular Linked Lists and a manual reservation Queue.

## Run
1. Open `CMakeLists.txt` in Qt Creator.
2. Select your compatible Qt 6 Desktop Kit.
3. Build and Run.

## Understand the code
- `src/main.cpp`: application entry, MainWindow, calls GUI code.
- `src/structures.hpp`: manual node classes and backend.
- `src/gui/`: **4 topic-wise files** for the screens, buttons, refresh and saving.
- `src/ds/`: **5 topic-wise files** for linked lists, Queue and issue/return logic.
- `FUNCTION_INDEX.md`: exact files/functions for viva.

**This version groups existing functions without intentionally changing their behavior.** Backend unit tests were run; a Windows Qt GUI build still needs verification in Qt Creator.


## Easy classroom code
Open `CLASS_STYLE_GUIDE.md`. The 5 source files in `src/ds/` have been rewritten into readable C++ `Node*`/`while`/`if` style; GUI screens and functionality remain the same.
