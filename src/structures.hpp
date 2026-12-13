#pragma once
#include <string>
#include <vector>
#include <stdexcept>
#include <utility>

struct Book { int id=0; std::string title, author, category; int total=0, available=0; };
struct Student { int id=0; std::string name, department; };
struct Loan { int id=0, bookId=0, studentId=0; std::string date; };
struct Transaction { int id=0, bookId=0, studentId=0; std::string action, date; };
struct Staff { int id=0; std::string name, shift; };

// All primary record storage uses manually linked nodes (no STL container as storage).
template <typename T> class SinglyList {
    struct Node {
        T value;
        Node* next;
        Node(const T& item) : value(item), next(nullptr) {}
    };
    Node* head_=nullptr;
public:
    SinglyList()=default;
    SinglyList(const SinglyList&)=delete; SinglyList& operator=(const SinglyList&)=delete;
    ~SinglyList(){clear();}
    #include "ds/01_SinglyList.inc"
};

class DoublyHistory {
    struct Node {
        Transaction value;
        Node* prev;
        Node* next;
        Node(const Transaction& item) : value(item), prev(nullptr), next(nullptr) {}
    };
    Node *head_=nullptr,*tail_=nullptr,*cursor_=nullptr;
public:
    DoublyHistory()=default;
    DoublyHistory(const DoublyHistory&)=delete;DoublyHistory& operator=(const DoublyHistory&)=delete;
    ~DoublyHistory(){clear();}
    #include "ds/02_DoublyHistory.inc"
};

class CircularStaff {
    struct Node {
        Staff value;
        Node* next;
        Node(const Staff& item) : value(item), next(nullptr) {}
    };
    Node* tail_=nullptr;Node* turn_=nullptr;
public:
    CircularStaff()=default;
    CircularStaff(const CircularStaff&)=delete;CircularStaff& operator=(const CircularStaff&)=delete;
    ~CircularStaff(){clear();}
    #include "ds/03_CircularStaff.inc"
};

// Manually implemented FIFO waiting list, linked with front/rear pointers.
// Entries for different books share one list; FIFO order is preserved per book.
struct Reservation { int id=0, bookId=0, studentId=0; std::string date; };
class ReservationQueue {
    struct Node {
        Reservation value;
        Node* next;
        Node(const Reservation& item) : value(item), next(nullptr) {}
    };
    Node *front_=nullptr,*rear_=nullptr;
public:
    ReservationQueue()=default;
    ReservationQueue(const ReservationQueue&)=delete;
    ReservationQueue& operator=(const ReservationQueue&)=delete;
    ~ReservationQueue(){clear();}
    #include "ds/04_ReservationQueue.inc"
};

class Library {
public:
    SinglyList<Book> books;
    SinglyList<Student> students;
    SinglyList<Loan> loans;
    DoublyHistory history;
    CircularStaff staff;
    ReservationQueue reservations;
    int nextLoanId=1,nextTransactionId=1,nextReservationId=1;
    #include "ds/05_Library_Logic.inc"
};
