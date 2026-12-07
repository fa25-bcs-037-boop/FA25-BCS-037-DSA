#include <iostream>
#include <string>
#include <sstream>
#include <cmath>
#include <cctype>
using namespace std;

// ---------- dynamic stack of doubles ----------
struct Node {
    double data;
    Node* next;
    Node(double d, Node* n) : data(d), next(n) {}
};

class Stack {
    Node* topPtr;
    int count;
public:
    Stack() : topPtr(nullptr), count(0) {}
    ~Stack() { while (!isEmpty()) pop(); }
    bool isEmpty() const { return topPtr == nullptr; }
    int size() const { return count; }
    void push(double v) { topPtr = new Node(v, topPtr); count++; }
    double pop() {
        Node* t = topPtr;
        double v = t->data;
        topPtr = t->next;
        delete t;
        count--;
        return v;
    }
};

bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

// Evaluates a postfix expression. Letters are variables (values asked from the
// user, once per distinct letter); digits are single-digit numeric constants.
bool evaluatePostfix(const string& expr, double& result, string& error) {
    Stack st;
    double values[26];
    bool known[26] = {false};

    for (char c : expr) {
        if (isspace((unsigned char)c)) continue;

        if (isalpha((unsigned char)c)) {
            int idx = tolower(c) - 'a';
            if (!known[idx]) {
                cout << "  Enter value of " << c << ": ";
                string line;
                if (!getline(cin, line)) { error = "input ended"; return false; }
                istringstream in(line);
                if (!(in >> values[idx])) { error = "invalid number for variable " + string(1, c); return false; }
                known[idx] = true;
            }
            st.push(values[idx]);
        } else if (isdigit((unsigned char)c)) {
            st.push(c - '0');
        } else if (isOperator(c)) {
            if (st.size() < 2) { error = "too many operators (stack underflow)"; return false; }
            double b = st.pop();
            double a = st.pop();
            switch (c) {
                case '+': st.push(a + b); break;
                case '-': st.push(a - b); break;
                case '*': st.push(a * b); break;
                case '/':
                    if (b == 0) { error = "division by zero"; return false; }
                    st.push(a / b);
                    break;
                case '^': st.push(pow(a, b)); break;
            }
        } else {
            error = string("invalid character '") + c + "'";
            return false;
        }
    }

    if (st.size() != 1) { error = "too many operands"; return false; }
    result = st.pop();
    return true;
}

int main() {
    cout << "Postfix evaluator (operators: + - * / ^)\n";
    cout << "Letters are variables, digits are constants. Enter 'quit' to exit.\n";

    string line;
    while (true) {
        cout << "\nPostfix: ";
        if (!getline(cin, line) || line == "quit") break;

        double result;
        string error;
        if (evaluatePostfix(line, result, error))
            cout << "Result = " << result << "\n";
        else
            cout << "Error: " << error << "\n";
    }
    return 0;
}
