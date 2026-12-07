// ============================================================
// Lab 10 - Task 1
// Hospital Registration System using a Priority Queue
// ------------------------------------------------------------
// Priority factor : condition of the patient
//   1 = Critical   (e.g. heart attack, severe bleeding)
//   2 = Serious    (e.g. fractures, high fever)
//   3 = Moderate   (e.g. infections, minor wounds)
//   4 = Minor      (e.g. cold, headache)
//   5 = Routine    (e.g. check-up)
// A LOWER number means a HIGHER priority.
// Patients with the same condition level are served in the
// order they registered (first come, first served).
// ============================================================

#include <iostream>
#include <string>
#include <limits>
using namespace std;

// ---------- (a) Patient structure ----------
struct Patient {
    int    id;            // unique registration number
    string name;
    int    age;
    int    condition;     // priority factor: 1 (critical) ... 5 (routine)
    int    arrivalOrder;  // used to break ties between equal conditions
};

// Returns the text label for a condition level
string conditionName(int c) {
    switch (c) {
        case 1:  return "Critical";
        case 2:  return "Serious";
        case 3:  return "Moderate";
        case 4:  return "Minor";
        case 5:  return "Routine";
        default: return "Unknown";
    }
}

// ---------- (b, c) Priority Queue (binary min-heap) ----------
class PriorityQueue {
private:
    static const int MAX = 100;
    Patient heap[MAX];
    int     size;

    // true if a should be served BEFORE b
    bool higherPriority(const Patient &a, const Patient &b) const {
        if (a.condition != b.condition)
            return a.condition < b.condition;      // more severe first
        return a.arrivalOrder < b.arrivalOrder;    // earlier arrival first
    }

    void swapPatients(int i, int j) {
        Patient t = heap[i];
        heap[i]   = heap[j];
        heap[j]   = t;
    }

    void heapifyUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (higherPriority(heap[i], heap[parent])) {
                swapPatients(i, parent);
                i = parent;
            } else break;
        }
    }

    void heapifyDown(int i) {
        while (true) {
            int left = 2 * i + 1, right = 2 * i + 2, best = i;
            if (left  < size && higherPriority(heap[left],  heap[best])) best = left;
            if (right < size && higherPriority(heap[right], heap[best])) best = right;
            if (best == i) break;
            swapPatients(i, best);
            i = best;
        }
    }

public:
    PriorityQueue() : size(0) {}

    bool isEmpty() const { return size == 0; }
    bool isFull()  const { return size == MAX; }
    int  count()   const { return size; }

    // Register a patient
    bool enqueue(const Patient &p) {
        if (isFull()) return false;
        heap[size] = p;
        heapifyUp(size);
        size++;
        return true;
    }

    // Serve (remove) the patient with the highest priority
    bool dequeue(Patient &out) {
        if (isEmpty()) return false;
        out = heap[0];
        heap[0] = heap[size - 1];
        size--;
        heapifyDown(0);
        return true;
    }

    // Look at the next patient without removing
    bool peek(Patient &out) const {
        if (isEmpty()) return false;
        out = heap[0];
        return true;
    }

    // Display all waiting patients in the order they will be served
    void display() const {
        if (isEmpty()) {
            cout << "\nNo patients are waiting.\n";
            return;
        }
        PriorityQueue temp = *this;   // copy so the original is untouched
        Patient p;
        int pos = 1;
        cout << "\n----------------------- WAITING LIST -----------------------\n";
        cout << "No.  ID    Name                 Age  Condition\n";
        cout << "------------------------------------------------------------\n";
        while (temp.dequeue(p)) {
            cout << pos++ << "    " << p.id << "     ";
            cout << p.name;
            for (int i = (int)p.name.length(); i < 21; i++) cout << ' ';
            cout << p.age << "   " << conditionName(p.condition)
                 << " (" << p.condition << ")\n";
        }
        cout << "------------------------------------------------------------\n";
    }
};

// ---------- helper for safe integer input ----------
int readInt(const string &prompt, int lo, int hi) {
    int v;
    while (true) {
        cout << prompt;
        if (cin >> v && v >= lo && v <= hi) return v;
        cout << "  Invalid input. Enter a number from " << lo << " to " << hi << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void printPatient(const Patient &p) {
    cout << "ID: " << p.id << " | Name: " << p.name << " | Age: " << p.age
         << " | Condition: " << conditionName(p.condition)
         << " (" << p.condition << ")\n";
}

// ---------- main ----------
int main() {
    PriorityQueue pq;
    int nextId = 1;        // auto-generated patient ID
    int arrivalCounter = 0;
    int choice;

    do {
        cout << "\n========== HOSPITAL REGISTRATION SYSTEM ==========\n";
        cout << "1. Register new patient\n";
        cout << "2. Call next patient (highest priority)\n";
        cout << "3. View next patient\n";
        cout << "4. Display waiting list\n";
        cout << "5. Number of waiting patients\n";
        cout << "0. Exit\n";
        choice = readInt("Enter your choice: ", 0, 5);

        switch (choice) {
        case 1: {
            Patient p;
            p.id = nextId++;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Patient name: ";
            getline(cin, p.name);
            p.age = readInt("Age: ", 0, 120);
            cout << "Condition levels: 1=Critical 2=Serious 3=Moderate 4=Minor 5=Routine\n";
            p.condition = readInt("Condition (1-5): ", 1, 5);
            p.arrivalOrder = arrivalCounter++;

            if (pq.enqueue(p))
                cout << "Patient registered successfully. Assigned ID: " << p.id << "\n";
            else
                cout << "Registration failed: hospital queue is full.\n";
            break;
        }
        case 2: {
            Patient p;
            if (pq.dequeue(p)) {
                cout << "\nNow serving: ";
                printPatient(p);
            } else cout << "\nNo patients are waiting.\n";
            break;
        }
        case 3: {
            Patient p;
            if (pq.peek(p)) {
                cout << "\nNext patient: ";
                printPatient(p);
            } else cout << "\nNo patients are waiting.\n";
            break;
        }
        case 4:
            pq.display();
            break;
        case 5:
            cout << "\nPatients waiting: " << pq.count() << "\n";
            break;
        case 0:
            cout << "Exiting system. Goodbye!\n";
            break;
        }
    } while (choice != 0);

    return 0;
}
