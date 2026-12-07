#include <iostream>
using namespace std;

// ---------- Deque using a doubly linked list ----------
struct Node {
    int data;
    Node* prev;
    Node* next;
    Node(int d) : data(d), prev(nullptr), next(nullptr) {}
};

class Deque {
    Node* frontPtr;
    Node* rearPtr;
    int count;
public:
    Deque() : frontPtr(nullptr), rearPtr(nullptr), count(0) {}
    ~Deque() { clear(); }

    bool isEmpty() const { return frontPtr == nullptr; }
    int size() const { return count; }

    void insertFront(int val) {
        Node* n = new Node(val);
        if (isEmpty()) frontPtr = rearPtr = n;
        else {
            n->next = frontPtr;
            frontPtr->prev = n;
            frontPtr = n;
        }
        count++;
    }

    void insertRear(int val) {
        Node* n = new Node(val);
        if (isEmpty()) frontPtr = rearPtr = n;
        else {
            n->prev = rearPtr;
            rearPtr->next = n;
            rearPtr = n;
        }
        count++;
    }

    bool deleteFront(int& val) {
        if (isEmpty()) return false;
        Node* t = frontPtr;
        val = t->data;
        frontPtr = t->next;
        if (frontPtr) frontPtr->prev = nullptr;
        else rearPtr = nullptr;
        delete t;
        count--;
        return true;
    }

    bool deleteRear(int& val) {
        if (isEmpty()) return false;
        Node* t = rearPtr;
        val = t->data;
        rearPtr = t->prev;
        if (rearPtr) rearPtr->next = nullptr;
        else frontPtr = nullptr;
        delete t;
        count--;
        return true;
    }

    bool getFront(int& val) const {
        if (isEmpty()) return false;
        val = frontPtr->data;
        return true;
    }

    bool getRear(int& val) const {
        if (isEmpty()) return false;
        val = rearPtr->data;
        return true;
    }

    void display() const {
        if (isEmpty()) { cout << "Deque is empty\n"; return; }
        cout << "Front <-> ";
        for (Node* t = frontPtr; t; t = t->next) cout << t->data << " ";
        cout << "<-> Rear\n";
    }

    void clear() {
        int tmp;
        while (deleteFront(tmp)) {}
    }
};

int main() {
    Deque dq;
    int choice, val;

    do {
        cout << "\n--- Deque (linked list) ---\n"
             << "1. Insert at front\n2. Insert at rear\n"
             << "3. Delete from front\n4. Delete from rear\n"
             << "5. Front element\n6. Rear element\n"
             << "7. Size\n8. Is empty?\n9. Display\n0. Exit\n"
             << "Choice: ";
        if (!(cin >> choice)) break;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> val;
                dq.insertFront(val);
                cout << val << " inserted at front\n";
                break;
            case 2:
                cout << "Enter value: ";
                cin >> val;
                dq.insertRear(val);
                cout << val << " inserted at rear\n";
                break;
            case 3:
                if (dq.deleteFront(val)) cout << "Deleted from front: " << val << "\n";
                else cout << "Deque is empty (underflow)\n";
                break;
            case 4:
                if (dq.deleteRear(val)) cout << "Deleted from rear: " << val << "\n";
                else cout << "Deque is empty (underflow)\n";
                break;
            case 5:
                if (dq.getFront(val)) cout << "Front: " << val << "\n";
                else cout << "Deque is empty\n";
                break;
            case 6:
                if (dq.getRear(val)) cout << "Rear: " << val << "\n";
                else cout << "Deque is empty\n";
                break;
            case 7:
                cout << "Size: " << dq.size() << "\n";
                break;
            case 8:
                cout << (dq.isEmpty() ? "Yes, empty\n" : "No, not empty\n");
                break;
            case 9:
                dq.display();
                break;
            case 0:
                cout << "Bye\n";
                break;
            default:
                cout << "Invalid choice\n";
        }
    } while (choice != 0);

    return 0;
}
