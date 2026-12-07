#include <iostream>
using namespace std;

class Queue {
    int arr[20];
    int frontIdx, rearIdx, count;
public:
    Queue() { frontIdx = 0; rearIdx = -1; count = 0; }

    bool isEmpty() { return count == 0; }
    bool isFull()  { return count == 20; }

    void enqueue(int x) {
        if (isFull()) { cout << "Queue is full\n"; return; }
        rearIdx = (rearIdx + 1) % 20;
        arr[rearIdx] = x;
        count++;
    }
    int dequeue() {
        if (isEmpty()) { cout << "Queue is empty\n"; return -1; }
        int x = arr[frontIdx];
        frontIdx = (frontIdx + 1) % 20;
        count--;
        return x;
    }
    int front() {
        if (isEmpty()) { cout << "Queue is empty\n"; return -1; }
        return arr[frontIdx];
    }
    void print() {
        cout << "[";
        for (int i = 0; i < count; i++)
            cout << arr[(frontIdx + i) % 20] << (i < count - 1 ? ", " : "");
        cout << "]";
    }
};
class MyStack {
    Queue q1, q2;
public:
    void push(int x) {
        q2.enqueue(x);                    
        while (!q1.isEmpty())             
            q2.enqueue(q1.dequeue());
        while (!q2.isEmpty())            
            q1.enqueue(q2.dequeue());
    }
    int pop() {
        if (q1.isEmpty()) { cout << "Stack is empty\n"; return -1; }
        return q1.dequeue();              
    }
    int top() {
        if (q1.isEmpty()) { cout << "Stack is empty\n"; return -1; }
        return q1.front();
    }
    bool isEmpty() { return q1.isEmpty(); }

    void show() {
        cout << "q1 = "; q1.print();
        cout << "   q2 = "; q2.print();
        cout << "\n";
    }
};

int main() {
    MyStack s;
    s.push(15); cout << "push(15): "; s.show();
    s.push(25); cout << "push(25): "; s.show();
    s.push(35); cout << "push(35): "; s.show();
    cout << "pop() gives " << s.pop() << ": "; s.show();
    s.push(45); cout << "push(45): "; s.show();
    cout << "top() gives " << s.top() << ": "; s.show();
    cout << "pop() gives " << s.pop() << ": "; s.show();
    return 0;
}
