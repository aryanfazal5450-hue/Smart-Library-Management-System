# Project Function Reference

This document provides an overview of the main functions used in the Smart Library Management System and identifies the source files where their implementations are located.

## Data Structure Functions

| Data Structure | Main Functions | Source File |
|---|---|---|
| Singly Linked List | add, remove, find, update | `src/ds/01_SinglyList.inc` |
| Doubly Linked List | previous, next, add | `src/ds/02_DoublyHistory.inc` |
| Circular Linked List | nextTurn, add, remove | `src/ds/03_CircularStaff.inc` |
| Reservation Queue | enqueue, remove, firstForBook | `src/ds/04_ReservationQueue.inc` |
| Library Logic | issue, giveBack, issueNextReservation | `src/ds/05_Library_Logic.inc` |

## GUI Functions

| GUI Module | Main Functions | Source File |
|---|---|---|
| Navigation and Dashboard | buildUi, showPage, makeDashboard, makeReports | `src/gui/01_Navigation_Dashboard.inc` |
| Books and Members | makeBooks, bookForm, makeMembers, memberForm | `src/gui/02_Books_Members.inc` |
| Issue, Return and History | makeIssue, makeReturn, makeHistory | `src/gui/03_Issue_Return_History.inc` |
| Staff and Reservations | makeStaff, makeReservations, save, load | `src/gui/04_Staff_Queue_Data.inc` |

## Project Entry Point

- `src/main.cpp` – Application entry point.
- `src/structures.hpp` – Data structure declarations and shared definitions.
- `CMakeLists.txt` – Project build configuration.

## Purpose

This reference helps developers navigate the source code and locate the main functions and modules of the Smart Library Management System.
