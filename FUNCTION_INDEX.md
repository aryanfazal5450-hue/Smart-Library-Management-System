# Simple Function Guide (Viva)

Open these files in Qt Creator. Use **Ctrl+F** to find the exact function name.

| Ma’am asks | Open file | Find |
|---|---|---|
| Singly Linked List add/delete/search/update | `src/ds/01_SinglyList.inc` | `add`, `remove`, `find`, `update` |
| Doubly Linked List navigation | `src/ds/02_DoublyHistory.inc` | `previous`, `next`, `add` |
| Circular Linked List staff rotation | `src/ds/03_CircularStaff.inc` | `nextTurn`, `add`, `remove` |
| Queue enqueue/dequeue | `src/ds/04_ReservationQueue.inc` | `enqueue`, `remove`, `firstForBook` |
| Issue/Return and queue integration | `src/ds/05_Library_Logic.inc` | `issue`, `giveBack`, `issueNextReservation` |
| Dashboard/sidebar/reports | `src/gui/01_Navigation_Dashboard.inc` | `buildUi`, `showPage`, `makeDashboard`, `makeReports` |
| Books and Members GUI | `src/gui/02_Books_Members.inc` | `makeBooks`, `bookForm`, `makeMembers`, `memberForm` |
| Issue, Return and History GUI | `src/gui/03_Issue_Return_History.inc` | `makeIssue`, `makeReturn`, `makeHistory` |
| Staff, Reservations, Save/Load | `src/gui/04_Staff_Queue_Data.inc` | `makeStaff`, `makeReservations`, `save`, `load` |

`src/main.cpp` launches the application and contains the Qt MainWindow. `src/structures.hpp` defines the data structures and includes the grouped functions. `.inc` files hold **C++**, not Python, and are compiled via the parent source. Do not compile them individually.
