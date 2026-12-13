// CIRCULAR LINKED LIST - Librarian Duty Rotation
// The last node (tail_) points back to the first node.

void clear() {
    if (tail_ == nullptr) {
        return;
    }
    Node* current = tail_->next;  // First node
    tail_->next = nullptr;        // Break circle before deleting
    while (current != nullptr) {
        Node* temp = current;
        current = current->next;
        delete temp;
    }
    tail_ = nullptr;
    turn_ = nullptr;
}

Staff* find(int id) {
    if (tail_ == nullptr) {
        return nullptr;
    }
    Node* current = tail_->next;
    do {
        if (current->value.id == id) {
            return &current->value;
        }
        current = current->next;
    } while (current != tail_->next);
    return nullptr;
}

// INSERT AT END - keep last->next pointing to first
bool add(const Staff& item) {
    if (find(item.id) != nullptr) {
        return false;
    }
    Node* temp = new Node(item);
    if (tail_ == nullptr) {
        temp->next = temp;  // First node points to itself
        tail_ = temp;
        turn_ = temp;
    } else {
        temp->next = tail_->next;
        tail_->next = temp;
        tail_ = temp;
    }
    return true;
}

bool update(int id, const Staff& item) {
    Staff* existing = find(id);
    if (existing == nullptr || item.id != id) {
        return false;
    }
    *existing = item;
    return true;
}

bool remove(int id) {
    if (tail_ == nullptr) {
        return false;
    }
    Node* previous = tail_;
    Node* current = tail_->next;
    do {
        if (current->value.id == id) {
            if (current == current->next) {  // One node only
                delete current;
                tail_ = nullptr;
                turn_ = nullptr;
                return true;
            }
            previous->next = current->next;
            if (tail_ == current) {
                tail_ = previous;
            }
            if (turn_ == current) {
                turn_ = current->next;
            }
            delete current;
            return true;
        }
        previous = current;
        current = current->next;
    } while (current != tail_->next);
    return false;
}

// ROTATION: choose one librarian and move to the next
const Staff* nextTurn() {
    if (turn_ == nullptr) {
        return nullptr;
    }
    Node* selected = turn_;
    turn_ = turn_->next;
    return &selected->value;
}

const Staff* upcoming() const {
    if (turn_ == nullptr) {
        return nullptr;
    }
    return &turn_->value;
}

bool setNextTurn(int id) {
    if (tail_ == nullptr) {
        return false;
    }
    Node* current = tail_->next;
    do {
        if (current->value.id == id) {
            turn_ = current;
            return true;
        }
        current = current->next;
    } while (current != tail_->next);
    return false;
}

std::vector<Staff> all() const {
    std::vector<Staff> records;
    if (tail_ == nullptr) {
        return records;
    }
    Node* current = tail_->next;
    do {
        records.push_back(current->value);
        current = current->next;
    } while (current != tail_->next);
    return records;
}

int size() const {
    return static_cast<int>(all().size());
}
