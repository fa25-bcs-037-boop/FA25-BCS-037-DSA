#include <iostream>
using namespace std;

// ---------- Dynamic (linked) queue ----------
struct Node {
    int data;
    Node* next;
    Node(int d) : data(d), next(nullptr) {}
};

class Queue {
    Node* frontPtr;
    Node* rearPtr;
    int count;
public:
    Queue() : frontPtr(nullptr), rearPtr(nullptr), count(0) {}
    ~Queue() { clear(); }

    bool isEmpty() const { return frontPtr == nullptr; }
    int size() const { return count; }

    // add at the rear
    void enqueue(int val) {
        Node* n = new Node(val);
        if (isEmpty()) frontPtr = rearPtr = n;
        else { rearPtr->next = n; rearPtr = n; }
        count++;
    }

    // remove from the front; returns false if the queue is empty
    bool dequeue(int& val) {
        if (isEmpty()) return false;
        Node* t = frontPtr;
        val = t->data;
        frontPtr = t->next;
        if (!frontPtr) rearPtr = nullptr;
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
        if (isEmpty()) { cout << "Queue is empty\n"; return; }
        cout << "Front -> ";
        for (Node* t = frontPtr; t; t = t->next) cout << t->data << " ";
        cout << "<- Rear\n";
    }

    void clear() {
        int tmp;
        while (dequeue(tmp)) {}
    }
};

int main() {
    Queue q;
    int choice, val;

    do {
        cout << "\n--- Dynamic Queue ---\n"
             << "1. Enqueue\n2. Dequeue\n3. Front element\n4. Rear element\n"
             << "5. Size\n6. Is empty?\n7. Display\n8. Clear\n0. Exit\n"
             << "Choice: ";
        if (!(cin >> choice)) break;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> val;
                q.enqueue(val);
                cout << val << " enqueued\n";
                break;
            case 2:
                if (q.dequeue(val)) cout << "Dequeued: " << val << "\n";
                else cout << "Queue is empty (underflow)\n";
                break;
            case 3:
                if (q.getFront(val)) cout << "Front: " << val << "\n";
                else cout << "Queue is empty\n";
                break;
            case 4:
                if (q.getRear(val)) cout << "Rear: " << val << "\n";
                else cout << "Queue is empty\n";
                break;
            case 5:
                cout << "Size: " << q.size() << "\n";
                break;
            case 6:
                cout << (q.isEmpty() ? "Yes, empty\n" : "No, not empty\n");
                break;
            case 7:
                q.display();
                break;
            case 8:
                q.clear();
                cout << "Queue cleared\n";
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
