#include <iostream>
#include <string>
using namespace std;

// ---------- dynamic stack of chars ----------
struct Node {
    char data;
    Node* next;
    Node(char d, Node* n) : data(d), next(n) {}
};

class Stack {
    Node* topPtr;
public:
    Stack() : topPtr(nullptr) {}
    ~Stack() { while (!isEmpty()) pop(); }
    bool isEmpty() const { return topPtr == nullptr; }
    void push(char c) { topPtr = new Node(c, topPtr); }
    char pop() {
        Node* t = topPtr;
        char c = t->data;
        topPtr = t->next;
        delete t;
        return c;
    }
    char top() const { return topPtr->data; }
};

// Priority of opening brackets: [ is highest, then {, then (.
// A bracket may only be nested inside a bracket of the same or higher priority.
int priority(char c) {
    if (c == '[') return 3;
    if (c == '{') return 2;
    if (c == '(') return 1;
    return 0;
}

bool isOpen(char c)  { return c == '[' || c == '{' || c == '('; }
bool isClose(char c) { return c == ']' || c == '}' || c == ')'; }

char matching(char close) {
    if (close == ']') return '[';
    if (close == '}') return '{';
    return '(';
}

// Returns true if balanced; otherwise sets 'reason'.
bool isBalanced(const string& s, string& reason) {
    Stack st;
    for (size_t i = 0; i < s.size(); i++) {
        char c = s[i];
        if (isOpen(c)) {
            if (!st.isEmpty() && priority(c) > priority(st.top())) {
                reason = string("priority violated: '") + c + "' placed inside '" +
                         st.top() + "' at position " + to_string(i + 1);
                return false;
            }
            st.push(c);
        } else if (isClose(c)) {
            if (st.isEmpty()) {
                reason = string("extra closing '") + c + "' at position " + to_string(i + 1);
                return false;
            }
            if (st.top() != matching(c)) {
                reason = string("mismatch: '") + c + "' at position " + to_string(i + 1) +
                         " does not close '" + st.top() + "'";
                return false;
            }
            st.pop();
        }
        // any other character is ignored
    }
    if (!st.isEmpty()) {
        reason = string("unclosed '") + st.top() + "'";
        return false;
    }
    return true;
}

int main() {
    cout << "Bracket balance checker (priority: [ > { > ( )\n";
    cout << "Enter a string of brackets, or 'quit' to exit.\n";

    string line;
    while (true) {
        cout << "\n> ";
        if (!getline(cin, line) || line == "quit") break;

        string reason;
        if (isBalanced(line, reason))
            cout << "Balanced\n";
        else
            cout << "Not Balanced (" << reason << ")\n";
    }
    return 0;
}
