# Assignment 2 — Requirement-by-Requirement Audit

## Project: Smart Library Management System

This document provides an overview of the project requirements and their implementation in the Smart Library Management System. It highlights the graphical interface, manually implemented data structures, validation mechanisms and core system functionality.

| Project Requirement | Project Implementation | Evidence |
|---|---|---|
| Real-World Management System | Smart Library Management System | Books, Members, Loans, Staff, Reservations and Transaction History |
| Graphical User Interface | Qt Widgets GUI with 10 functional pages | `src/main.cpp` |
| Forms, Buttons, Tables and Search | Interactive forms, buttons, data tables and search functionality | `src/main.cpp` |
| Input Validation and Messages | Required fields, positive IDs, duplicate checks, valid dates, stock and loan validation | `bookForm`, `historyForm`, `Library::issue`, `Library::giveBack` |
| Singly Linked List | Manually implemented for Books, Members and Loans | `src/structures.hpp` — `SinglyList<T>` |
| Doubly Linked List | Manually implemented for Transaction History with Previous and Next navigation | `DoublyHistory` |
| FIFO Queue | Manually implemented for Book Reservations with Join, Cancel and Issue Next operations | `ReservationQueue` |
| Circular Linked List | Manually implemented for Staff Management and Round-Robin Duty Rotation | `CircularStaff` |
| Manual Node Pointers | Pointer-based node connections and memory management | `next`, `prev`, `head`, `tail`, `turn`, `new` and `delete` |
| Add, Delete, Search, Update and Display | GUI-based management operations | Books, Members, Staff and Transaction History |
| GUI Refresh After Modifications | Tables and displayed information refresh after modifications | `changed()` in `src/main.cpp` |
| Error Handling | Handles empty fields, missing records, duplicate IDs and invalid operations | GUI validation and data structure methods |
| Sample Data | Sample books, students, staff and loan records | `seed()` |
| Backend Testing | Unit tests for data structures and reservation queue | `tests/test_structures.cpp`, `tests/test_reservation_queue.cpp` |
| C++ Implementation | Project developed using C++17 and Qt Widgets | `CMakeLists.txt`, `src/` |

## Conclusion

The Smart Library Management System combines a functional graphical user interface with manually implemented data structures to provide practical library management operations.

The project demonstrates the use of Singly Linked Lists, Doubly Linked Lists, Circular Linked Lists and FIFO Queues. It also incorporates CRUD operations, input validation, pointer-based memory management, reservation handling, transaction history and staff duty rotation.

The application is developed in C++17 using Qt Widgets, with its implementation organized into source files and supporting project components.
