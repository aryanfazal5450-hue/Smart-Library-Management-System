# Smart Library - Class-Style C++ Guide

This is the SAME Qt library program, with Data Structure functions rewritten in clear, line-by-line classroom C++ style. It uses ordinary `Node*`, `current`, `previous`, `next`, `prev`, `while`, `do-while`, `new`, and `delete`.

## Find the code fast (open src/ds/)

1. `01_SinglyList.inc`: `add`, `find`, `update`, `remove`, `all`, `clear` - books, students, loans.
2. `02_DoublyHistory.inc`: `add`, `remove`, `previous`, `next`, `newest` - transaction history.
3. `03_CircularStaff.inc`: `add`, `remove`, `nextTurn` - librarians in a circle.
4. `04_ReservationQueue.inc`: `enqueue`, `firstForBook`, `remove` - book waiting list.
5. `05_Library_Logic.inc`: `waitForBook`, `issue`, `issueNextReservation`, `giveBack` - connecting the lists.

## GUI code

`src/main.cpp` sets up the Qt window and includes four files from `src/gui/`. Those four GUI files have not had their functionality changed. The GUI calls the DS functions directly. For example: Add Book button -> `db.books.add(book)` -> a new Singly List node -> refresh table.

## Class vs project names

- `head_` = classroom `head` (underscore is just a name)
- `tail_` = last node
- `cursor_` = current transaction for Back/Next
- `turn_` = next librarian for circular rotation
- `front_`, `rear_` = Queue front and rear
- `Node* temp = new Node(item)` = `new Node` as learned in class, with a constructor that fills the data.
- `template <typename T>` means the same Singly List code can store a Book, Student or Loan. The node operations are normal linked-list operations.
- `std::vector<T> all()` is a temporary copy **only for display** in Qt tables; records are stored in manually created nodes, not vectors.

## Build

Open `CMakeLists.txt` in Qt Creator using the installed Qt 6 MinGW kit, Build, Run. C++ backend tests can be checked without Qt using the commands in README.
