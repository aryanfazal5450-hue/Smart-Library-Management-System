# Smart Library Management System – Technical Documentation

## Project Overview

The Smart Library Management System is a desktop application developed using C++17 and Qt Widgets. It provides a graphical interface for managing library operations, including books, members, issuing, returning, transaction history, staff rotation, and book reservations.

## Source Code Reference

The project is organized into data structure and GUI modules.

### Data Structure Modules

1. **Singly Linked List** – Manages library records such as books, members, and loans.
2. **Doubly Linked List** – Maintains transaction history and supports forward and backward navigation.
3. **Circular Linked List** – Manages staff duty rotation.
4. **Queue** – Handles book reservations using the FIFO (First In, First Out) principle.
5. **Library Logic** – Connects the data structures with issuing, returning, and reservation operations.

### GUI Modules

The graphical interface is divided into modules for navigation, dashboard, books, members, issue and return operations, transaction history, staff, and reservations.

The GUI interacts with the data structure functions to perform library operations and update displayed information.

## Implementation Details

The project uses manually implemented data structures in C++.

- `head_` – Points to the first node.
- `tail_` – Points to the last node.
- `cursor_` – Tracks the current transaction for navigation.
- `turn_` – Tracks the current staff member in circular rotation.
- `front_` and `rear_` – Track the front and rear of the reservation queue.
- `Node* temp = new Node(item)` – Creates a new node containing the provided data.
- `template <typename T>` – Allows a linked list to store different record types.
- `std::vector<T> all()` – Provides a temporary collection of records for displaying data in Qt tables. The actual records remain stored in manually implemented linked-list nodes.

## GUI Integration

The application entry point is `src/main.cpp`. It initializes the Qt application and main window.

GUI modules call the corresponding data structure functions. For example, the Add Book operation inserts a new book into the singly linked list and refreshes the displayed table.

## Build and Run

1. Install Qt 6 with a compatible Desktop Kit.
2. Install CMake and a compatible C++ compiler.
3. Open `CMakeLists.txt` in Qt Creator.
4. Configure the project using the available Qt Desktop Kit.
5. Build and run the application.

## Technologies Used

- C++
- C++17
- Qt Widgets
- CMake
- Qt Creator

## Data Storage

The application uses local file-based storage to preserve library records between sessions.

## Project Purpose

The project demonstrates the practical implementation of fundamental data structures and their integration into a desktop-based library management application.
