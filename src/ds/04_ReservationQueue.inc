// QUEUE - Library Book Reservations (FIFO)
// front_ is the first waiting request, rear_ is the last.
// One linked queue contains requests for different books.

void clear() {
    Node* current = front_;
    while (current != nullptr) {
        Node* temp = current;
        current = current->next;
        delete temp;
    }
    front_ = nullptr;
    rear_ = nullptr;
}

// ENQUEUE - INSERT AT REAR
bool enqueue(const Reservation& item) {
    Node* current = front_;
    while (current != nullptr) {
        if (current->value.id == item.id ||
            (current->value.bookId == item.bookId &&
             current->value.studentId == item.studentId)) {
            return false;  // Duplicate request
        }
        current = current->next;
    }
    Node* temp = new Node(item);
    if (rear_ == nullptr) {
        front_ = temp;
    } else {
        rear_->next = temp;
    }
    rear_ = temp;
    return true;
}

// PEEK first waiting student for a particular book
const Reservation* firstForBook(int bookId) const {
    Node* current = front_;
    while (current != nullptr) {
        if (current->value.bookId == bookId) {
            return &current->value;
        }
        current = current->next;
    }
    return nullptr;
}

bool hasStudent(int studentId) const {
    Node* current = front_;
    while (current != nullptr) {
        if (current->value.studentId == studentId) {
            return true;
        }
        current = current->next;
    }
    return false;
}

bool hasBook(int bookId) const {
    return firstForBook(bookId) != nullptr;
}

// DEQUEUE BY RESERVATION ID - also supports cancellation in the middle
bool remove(int id) {
    Node* current = front_;
    Node* previous = nullptr;
    while (current != nullptr && current->value.id != id) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) {
        return false;
    }
    if (previous == nullptr) {
        front_ = current->next;
    } else {
        previous->next = current->next;
    }
    if (rear_ == current) {
        rear_ = previous;
    }
    delete current;
    return true;
}

std::vector<Reservation> all() const {
    std::vector<Reservation> records;
    Node* current = front_;
    while (current != nullptr) {
        records.push_back(current->value);
        current = current->next;
    }
    return records;
}

int size() const {
    int count = 0;
    Node* current = front_;
    while (current != nullptr) {
        count++;
        current = current->next;
    }
    return count;
}
