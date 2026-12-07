#include <iostream>
#include <string>
#include <cctype>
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

bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

int precedence(char op) {
    switch (op) {
        case '^': return 3;
        case '*':
        case '/': return 2;
        case '+':
        case '-': return 1;
    }
    return 0;
}

bool isRightAssoc(char op) { return op == '^'; }

// Converts infix to postfix. Operands are single letters or digits.
// Returns false (and sets 'error') if the expression is invalid.
bool infixToPostfix(const string& infix, string& postfix, string& error) {
    Stack st;
    postfix = "";

    for (char c : infix) {
        if (isspace((unsigned char)c)) continue;

        if (isalnum((unsigned char)c)) {
            postfix += c;                                   // operand goes straight to output
        } else if (c == '(') {
            st.push(c);
        } else if (c == ')') {
            while (!st.isEmpty() && st.top() != '(')
                postfix += st.pop();
            if (st.isEmpty()) { error = "unmatched ')'"; return false; }
            st.pop();                                       // discard '('
        } else if (isOperator(c)) {
            while (!st.isEmpty() && st.top() != '(' &&
                   (precedence(st.top()) > precedence(c) ||
                    (precedence(st.top()) == precedence(c) && !isRightAssoc(c))))
                postfix += st.pop();
            st.push(c);
        } else {
            error = string("invalid character '") + c + "'";
            return false;
        }
    }

    while (!st.isEmpty()) {
        char op = st.pop();
        if (op == '(') { error = "unmatched '('"; return false; }
        postfix += op;
    }
    return true;
}

int main() {
    cout << "Infix to Postfix converter (operators: + - * / ^ and parentheses)\n";
    cout << "Operands are single letters or digits. Enter 'quit' to exit.\n";

    string line;
    while (true) {
        cout << "\nInfix:   ";
        if (!getline(cin, line) || line == "quit") break;

        string postfix, error;
        if (infixToPostfix(line, postfix, error))
            cout << "Postfix: " << postfix << "\n";
        else
            cout << "Error:   " << error << "\n";
    }
    return 0;
}
