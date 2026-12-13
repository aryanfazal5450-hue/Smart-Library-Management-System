# Assignment 2 — Requirement-by-Requirement Audit

## Project: Smart Library Management System

This document presents a detailed overview of the Smart Library Management System, highlighting the implementation of its core features, graphical user interface, and manually developed data structures. It demonstrates how the project fulfills the specified functional and technical requirements through practical implementation and supporting source code.

| Project Requirement | Project Implementation | Evidence |
|---|---|---|
| Real-World Management System | Smart Library Management System | Books, Members, Loans, Staff, Reservations and Transaction History |
| GUI: Forms, Buttons, Tables and Search | Fully functional Qt Widgets GUI with 10 pages | `src/main.cpp` |
| Input Validation and Messages | Required fields, positive IDs, duplicate checks, valid dates, stock and loan validation | `bookForm`, `historyForm`, `Library::issue`, `Library::giveBack` |
| Manually Implemented Singly Linked List | Used for Books, Members and Loans | `src/structures.hpp` — `SinglyList<T>` |
| Manually Implemented Doubly Linked List | Used for Transaction History with Previous and Next navigation | `DoublyHistory`, `makeHistory()` |
| Manual FIFO Queue | Used for Book Reservations with Join, Cancel and Issue Next operations | `ReservationQueue`, `makeReservations()` |
| Manually Implemented Circular Linked List | Used for Staff Management and Round-Robin Duty Rotation | `CircularStaff`, `makeStaff()`, `makeRotation()` |
| Manual Node Pointers | Pointer-based node connections and memory management | `next`, `prev`, `head`, `tail`, `turn`, `new` and `delete` in `src/structures.hpp` |
| Add, Delete, Search, Update and Display | GUI-based management operations | Books, Members, Staff and Transaction History |
| GUI Refresh After Modifications | Tables and displayed information refresh after modifications | `changed()` in `src/main.cpp` |
| Error and Invalid Input Handling | Handles empty fields, missing records, duplicate IDs and invalid operations with appropriate messages | GUI validation and data structure methods |
| Realistic Sample Data | Sample books, students, staff and loan records | `seed()` |
| Backend Testing | Unit tests for data structures and reservation queue | `tests/test_structures.cpp`, `tests/test_reservation_queue.cpp` |
| GUI Execution | Qt Widgets application successfully built and executed | Running Smart Library Management System |
| Project Documentation | Complete project report and supporting documentation | `docs/Project_Report.pdf` |
| Screenshots | GUI screenshots demonstrating the system's functionality | `docs/SCREENSHOT_CHECKLIST.md` |
| Source Code | Complete C++ source code and project configuration | `src/`, `CMakeLists.txt` |
| Demo and Viva Preparation | Project demonstration and explanation of GUI and data structure implementation | `docs/VIVA_GUIDE.md` |

## Conclusion

The Smart Library Management System successfully integrates manually implemented data structures with a functional graphical user interface.

The system demonstrates the practical application of Singly Linked Lists, Doubly Linked Lists, Circular Linked Lists and FIFO Queues. It also includes CRUD operations, input validation, pointer-based memory management, reservation handling, transaction history and staff duty rotation.

The project has been developed in C++ using Qt Widgets. All major components are organized into separate source files and supporting documentation to maintain a clear project structure and facilitate understanding, testing and demonstration.

The complete source code, project report, test files and supporting documentation are included in the project repository.
