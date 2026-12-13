// LIBRARY BUSINESS LOGIC - connects books, members, loans, history and Queue

// Student joins waiting queue when the book is unavailable or already reserved.
bool waitForBook(int bookId, int studentId, const std::string& date,
                 std::string& error) {
    Book* book = books.find(bookId);
    if (book == nullptr) {
        error = "Book not found";
        return false;
    }
    if (students.find(studentId) == nullptr) {
        error = "Member not found";
        return false;
    }
    if (book->available > 0 && !reservations.hasBook(bookId)) {
        error = "Book is available. Use Issue Book instead";
        return false;
    }
    for (const Loan& loan : loans.all()) {
        if (loan.bookId == bookId && loan.studentId == studentId) {
            error = "Member already has this book";
            return false;
        }
    }
    Reservation request{nextReservationId, bookId, studentId, date};
    if (!reservations.enqueue(request)) {
        error = "Member is already waiting for this book";
        return false;
    }
    nextReservationId++;
    return true;
}

// Give the next waiting student the book, but only when stock is available.
bool issueNextReservation(int bookId, const std::string& date,
                          std::string& error) {
    const Reservation* first = reservations.firstForBook(bookId);
    if (first == nullptr) {
        error = "No waiting student for this book";
        return false;
    }
    Book* book = books.find(bookId);
    if (book == nullptr || book->available <= 0) {
        error = "Book is not available yet";
        return false;
    }
    return issue(bookId, first->studentId, date, error);
}

bool hasLoanForBook(int id) const {
    for (const Loan& loan : loans.all()) {
        if (loan.bookId == id) {
            return true;
        }
    }
    return false;
}

bool hasLoanForStudent(int id) const {
    for (const Loan& loan : loans.all()) {
        if (loan.studentId == id) {
            return true;
        }
    }
    return false;
}

// ISSUE BOOK - Check stock, check queue, add loan and add transaction
bool issue(int bookId, int studentId, const std::string& date,
           std::string& error) {
    Book* book = books.find(bookId);
    if (book == nullptr) {
        error = "Book not found";
        return false;
    }
    if (students.find(studentId) == nullptr) {
        error = "Member not found";
        return false;
    }
    if (book->available <= 0) {
        error = "No available copies";
        return false;
    }
    const Reservation* first = reservations.firstForBook(bookId);
    if (first != nullptr && first->studentId != studentId) {
        error = "Book reserved for the first waiting member";
        return false;
    }
    for (const Loan& loan : loans.all()) {
        if (loan.bookId == bookId && loan.studentId == studentId) {
            error = "This member already has this book";
            return false;
        }
    }
    Loan loan{nextLoanId++, bookId, studentId, date};
    loans.add(loan);
    book->available--;
    Transaction transaction{nextTransactionId++, bookId, studentId,
                            "ISSUED", date};
    history.add(transaction);
    if (first != nullptr) {
        reservations.remove(first->id);
    }
    return true;
}

// RETURN BOOK - Remove loan, increase stock and record return in history
bool giveBack(int loanId, const std::string& date, std::string& error) {
    const Loan* activeLoan = loans.find(loanId);
    if (activeLoan == nullptr) {
        error = "Active loan not found";
        return false;
    }
    Loan loan = *activeLoan;
    Book* book = books.find(loan.bookId);
    if (book == nullptr) {
        error = "Related book missing";
        return false;
    }
    book->available++;
    loans.remove(loanId);
    Transaction transaction{nextTransactionId++, loan.bookId, loan.studentId,
                            "RETURNED", date};
    history.add(transaction);
    return true;
}
