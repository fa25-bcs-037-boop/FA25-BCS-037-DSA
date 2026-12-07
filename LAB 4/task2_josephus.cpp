#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int d) : data(d), next(nullptr) {}
};

// Josephus problem: n people stand in a circle and every k-th person
// is eliminated until one remains. Returns the survivor's number (1..n).
int josephus(int n, int k) {
    if (n <= 0 || k <= 0) return -1;

    // build circular list 1..n
    Node* head = new Node(1);
    Node* tail = head;
    for (int i = 2; i <= n; i++) {
        tail->next = new Node(i);
        tail = tail->next;
    }
    tail->next = head;                    // make it circular

    Node* prev = tail;                    // node just before 'cur'
    Node* cur = head;
    while (cur->next != cur) {            // until one node remains
        for (int i = 1; i < k; i++) {     // move k-1 steps
            prev = cur;
            cur = cur->next;
        }
        cout << "Eliminated: " << cur->data << endl;
        prev->next = cur->next;           // unlink
        delete cur;
        cur = prev->next;
    }
    int survivor = cur->data;
    delete cur;
    return survivor;
}

int main() {
    int n = 7, k = 3;
    cout << "n = " << n << ", k = " << k << endl;
    int s = josephus(n, k);
    cout << "Survivor: " << s << endl;
    return 0;
}
