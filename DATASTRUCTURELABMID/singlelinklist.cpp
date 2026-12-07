#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};


void insertEnd(Node*& head, int value) {
    Node* n = new Node;
    n->data = value;
    n->next = NULL;

    if (head == NULL) {           
    
        head = n;
        return;
    }
    Node* temp = head;
    while (temp->next != NULL)     
        temp = temp->next;
    temp->next = n;
}

void display(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        cout << temp->data << " -> ";
        temp = temp->next;
    }
    cout << "NULL\n";
}

// Part A: reverse the links
void reverseList(Node*& head) {
    Node* prev = NULL;
    Node* curr = head;
    Node* next = NULL;

    while (curr != NULL) {
        next = curr->next;     
        curr->next = prev;     
        prev = curr;           
        curr = next;           
    }
    head = prev;               
}

// Part B
void deleteAlternate(Node*& head) {
    Node* curr = head;

    while (curr != NULL && curr->next != NULL) {
        Node* del = curr->next;        
        curr->next = del->next;       
        delete del;                    
        curr = curr->next;             
    }
}


void clearList(Node*& head) {
    while (head != NULL) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    //Part A 
    Node* head = NULL;
    for (int i = 10; i <= 50; i += 10) insertEnd(head, i);

    cout << "Before reverse: ";
    display(head);
    reverseList(head);
    cout << "After reverse : ";
    display(head);
    clearList(head);

    //Part B
    for (int i = 10; i <= 60; i += 10) insertEnd(head, i);

    cout << "\nBefore delete : ";
    display(head);
    deleteAlternate(head);
    cout << "After delete  : ";
    display(head);
    clearList(head);

    
    reverseList(head);
    deleteAlternate(head);
    cout << "\nEmpty list    : ";
    display(head);

    
    insertEnd(head, 5);
    reverseList(head);
    deleteAlternate(head);
    cout << "Single node   : ";
    display(head);
    clearList(head);
    return 0;
}
