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

// Deletes all nodes whose data is even (removeEven = true)
// or odd (removeEven = false).
void deleteByParity(Node*& head, bool removeEven) {
    int target = removeEven ? 0 : 1;      // value % 2 == target -> delete

    // delete matching nodes at the front
    while (head && ((head->data % 2) + 2) % 2 == target) {
        Node* t = head;
        head = head->next;
        delete t;
    }
    // delete matching nodes in the rest of the list
    Node* cur = head;
    while (cur && cur->next) {
        if (((cur->next->data % 2) + 2) % 2 == target) {
            Node* t = cur->next;
            cur->next = t->next;
            delete t;
        } else {
            cur = cur->next;
        }
    }
}

int main() {
    Node* head = nullptr;

    for (int v : {1, 2, 3, 4, 5, 6, 7, 8, 10}) append(head, v);
    cout << "Original:      "; printList(head);
    deleteByParity(head, true);
    cout << "Even removed:  "; printList(head);
    freeList(head);

    for (int v : {1, 2, 3, 4, 5, 6, 7, 8, 10}) append(head, v);
    deleteByParity(head, false);
    cout << "Odd removed:   "; printList(head);
    freeList(head);

    return 0;
}
