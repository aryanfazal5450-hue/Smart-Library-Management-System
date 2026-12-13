// DOUBLY LINKED LIST - Transaction History
// prev points backward, next points forward.

void clear() {
    Node* current = head_;
    while (current != nullptr) {
        Node* temp = current;
        current = current->next;
        delete temp;
    }
    head_ = nullptr;
    tail_ = nullptr;
    cursor_ = nullptr;
}

// INSERT AT END
bool add(const Transaction& item) {
    if (find(item.id) != nullptr) {
        return false;
    }
    Node* temp = new Node(item);
    temp->prev = tail_;
    if (tail_ == nullptr) {
        head_ = temp;
    } else {
        tail_->next = temp;
    }
    tail_ = temp;
    cursor_ = temp;
    return true;
}

Transaction* find(int id) {
    Node* current = head_;
    while (current != nullptr) {
        if (current->value.id == id) {
            return &current->value;
        }
        current = current->next;
    }
    return nullptr;
}

bool update(int id, const Transaction& item) {
    Transaction* existing = find(id);
    if (existing == nullptr || item.id != id) {
        return false;
    }
    *existing = item;
    return true;
}

// DELETE WITH BOTH PREV AND NEXT POINTERS
bool remove(int id) {
    Node* current = head_;
    while (current != nullptr && current->value.id != id) {
        current = current->next;
    }
    if (current == nullptr) {
        return false;
    }
    if (current->prev != nullptr) {
        current->prev->next = current->next;
    } else {
        head_ = current->next;
    }
    if (current->next != nullptr) {
        current->next->prev = current->prev;
    } else {
        tail_ = current->prev;
    }
    if (cursor_ == current) {
        if (current->prev != nullptr) {
            cursor_ = current->prev;
        } else {
            cursor_ = current->next;
        }
    }
    delete current;
    return true;
}

const Transaction* current() const {
    if (cursor_ == nullptr) {
        return nullptr;
    }
    return &cursor_->value;
}

const Transaction* previous() {
    if (cursor_ != nullptr && cursor_->prev != nullptr) {
        cursor_ = cursor_->prev;
    }
    return current();
}

const Transaction* next() {
    if (cursor_ != nullptr && cursor_->next != nullptr) {
        cursor_ = cursor_->next;
    }
    return current();
}

void newest() {
    cursor_ = tail_;
}

std::vector<Transaction> all() const {
    std::vector<Transaction> records;
    Node* current = head_;
    while (current != nullptr) {
        records.push_back(current->value);
        current = current->next;
    }
    return records;
}

int size() const {
    int count = 0;
    Node* current = head_;
    while (current != nullptr) {
        count++;
        current = current->next;
    }
    return count;
}
