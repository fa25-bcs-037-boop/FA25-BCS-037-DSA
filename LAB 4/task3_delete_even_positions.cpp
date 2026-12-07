#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int d) : data(d), next(nullptr) {}
};

void append(Node*& head, int val) {
    Node* n = new Node(val);
    if (!head) { head = n; return; }
    Node* t = head;
    while (t->next) t = t->next;
    t->next = n;
}

void printList(Node* head) {
    for (Node* t = head; t; t = t->next) cout << t->data << " ";
    cout << endl;
}

void freeList(Node*& head) {
    while (head) { Node* t = head; head = head->next; delete t; }
}

// Deletes all even-positioned nodes (2nd, 4th, 6th, ...; positions start at 1).
// If the last node is at an even position, it is deleted too.
void deleteEvenPositions(Node*& head) {
    Node* cur = head;
    while (cur && cur->next) {
        Node* t = cur->next;              // node at even position
        cur->next = t->next;              // also handles the last node (next = nullptr)
        delete t;
        cur = cur->next;                  // next odd-positioned node
    }
}

int main() {
    Node* head = nullptr;

    for (int v : {10, 20, 30, 40, 50, 60}) append(head, v);   // even length
    cout << "Original:  "; printList(head);
    deleteEvenPositions(head);
    cout << "Result:    "; printList(head);
    freeList(head);

    for (int v : {10, 20, 30, 40, 50}) append(head, v);       // odd length
    cout << "Original:  "; printList(head);
    deleteEvenPositions(head);
    cout << "Result:    "; printList(head);
    freeList(head);

    return 0;
}
