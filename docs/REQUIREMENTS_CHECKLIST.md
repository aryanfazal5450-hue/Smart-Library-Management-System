# Assignment 2 — requirement-by-requirement audit

| Teacher requirement | This project | Evidence |
|---|---|---|
| Real-world management system | Library Management System | Books, members, loans, staff, transaction history |
| GUI: forms, buttons, tables, search | 10 Qt Widgets pages | `src/main.cpp` `makeBooks/makeMembers/makeHistory/makeStaff/makeReservations` |
| Validations and messages | Positive IDs, required fields, duplicate IDs, valid date, stock and loan checks | `bookForm`, `historyForm`, `Library::issue`, `Library::giveBack` |
| Manually coded Singly Linked List | Books, members, loans | `src/structures.hpp` `SinglyList<T>` |
| Manually coded Doubly Linked List | Transaction history Previous/Next + Demo CRUD | `DoublyHistory`, `makeHistory`, `historyForm` |
| Manual FIFO Queue for book reservations | `ReservationQueue` with `front_` and `rear_`; GUI Join / Cancel / Issue Next | `src/structures.hpp`, `makeReservations()` |
| Manually coded Circular Linked List | Librarian CRUD and round-robin | `CircularStaff`, `makeStaff`, `makeRotation` |
| Manual node pointers | `next`, `prev`, `head`, `tail`, `turn`, `new`, `delete` | `src/structures.hpp` |
| Add/Delete/Search/Update/Display through GUI | Books/Members/Staff + Demo History | corresponding Qt forms, tables and filter boxes |
| Refresh GUI after every modification | Save + refresh | `changed()` in `src/main.cpp` |
| Empty/missing/duplicate/invalid | Handled with clear alerts and safe checks | GUI and data structure methods |
| Realistic sample data | Books 101-104; students 201-203; staff 301-303; issued loans | `seed()` |
| Backend tests | C++ unit tests pass | `tests/test_structures.cpp`, `tests/test_reservation_queue.cpp` |
| Screenshots | Must be captured on user's Windows Qt build | `docs/SCREENSHOT_CHECKLIST.md` |
| Source, report, demo/video | Source and report included; demo/video must be recorded or presented by student | `src/`, `docs/Project_Report.pdf` |
| Explaining GUI/DS communication | Viva guide | `docs/VIVA_GUIDE.md` |

**Limitation:** Qt GUI compilation and real window screenshots are not validated here because Qt 6 development libraries are unavailable in this runtime. Run in Qt Creator before final submission.
