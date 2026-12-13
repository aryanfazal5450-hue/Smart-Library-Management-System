// SINGLY LINKED LIST - Books, Members and Active Loans
// head_ points to the first node. Every node has a next pointer.

void clear() {
    Node* current = head_;
    while (current != nullptr) {
        Node* temp = current;
        current = current->next;
        delete temp;
    }
    head_ = nullptr;
}

// INSERT AT END
bool add(const T& item) {
    if (find(item.id) != nullptr) {
        return false;  // Duplicate ID
    }
    Node* temp = new Node(item);
    if (head_ == nullptr) {
        head_ = temp;
    } else {
        Node* current = head_;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = temp;
    }
    return true;
}

// SEARCH BY ID
T* find(int id) {
    Node* current = head_;
    while (current != nullptr) {
        if (current->value.id == id) {
            return &current->value;
        }
        current = current->next;
    }
    return nullptr;
}

// SEARCH WITHOUT CHANGING THE LIST (used by const functions)
const T* find(int id) const {
    Node* current = head_;
    while (current != nullptr) {
        if (current->value.id == id) {
            return &current->value;
        }
        current = current->next;
    }
    return nullptr;
}

// UPDATE AN EXISTING NODE
bool update(int id, const T& item) {
    T* existing = find(id);
    if (existing == nullptr || item.id != id) {
        return false;
    }
    *existing = item;
    return true;
}

// DELETE: first node, middle node, and last node
bool remove(int id) {
    Node* current = head_;
    Node* previous = nullptr;
    while (current != nullptr && current->value.id != id) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) {
        return false;  // Not found
    }
    if (previous == nullptr) {
        head_ = current->next;  // Deleting first node
    } else {
        previous->next = current->next;
    }
    delete current;
    return true;
}

// DISPLAY: copy records to a vector ONLY for the Qt GUI table
std::vector<T> all() const {
    std::vector<T> records;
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
