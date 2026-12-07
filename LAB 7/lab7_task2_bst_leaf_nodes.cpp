#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int d) : data(d), left(nullptr), right(nullptr) {}
};

class BST {
    Node* root;

    Node* insert(Node* node, int val, bool& added) {
        if (!node) { added = true; return new Node(val); }
        if (val < node->data)      node->left  = insert(node->left, val, added);
        else if (val > node->data) node->right = insert(node->right, val, added);
        return node;                       // duplicates are ignored
    }

    // Prints every leaf (left to right) and returns how many there are.
    int printLeaves(Node* n) const {
        if (!n) return 0;
        if (!n->left && !n->right) {       // no children -> leaf
            cout << n->data << " ";
            return 1;
        }
        return printLeaves(n->left) + printLeaves(n->right);
    }

    int countLeaves(Node* n) const {
        if (!n) return 0;
        if (!n->left && !n->right) return 1;
        return countLeaves(n->left) + countLeaves(n->right);
    }

    void inOrder(Node* n) const {
        if (!n) return;
        inOrder(n->left);
        cout << n->data << " ";
        inOrder(n->right);
    }

    void destroy(Node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

public:
    BST() : root(nullptr) {}
    ~BST() { destroy(root); }

    bool isEmpty() const { return root == nullptr; }

    bool insert(int val) {
        bool added = false;
        root = insert(root, val, added);
        return added;
    }

    // Prints all leaf nodes and returns their count.
    int printLeaves() const {
        cout << "Leaf nodes: ";
        int c = printLeaves(root);
        cout << endl;
        return c;
    }

    int countLeaves() const { return countLeaves(root); }

    void inOrder() const { inOrder(root); cout << endl; }
};

int main() {
    BST tree;
    int choice, val;

    do {
        cout << "\n--- BST: Leaf Nodes ---\n"
             << "1. Insert\n2. Print leaf nodes and count them\n"
             << "3. Count leaf nodes only\n4. Display tree (In Order)\n0. Exit\nChoice: ";
        if (!(cin >> choice)) break;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> val;
                if (tree.insert(val)) cout << val << " inserted\n";
                else cout << val << " already exists, ignored\n";
                break;
            case 2:
                if (tree.isEmpty()) { cout << "Tree is empty\n"; break; }
                val = tree.printLeaves();
                cout << "Number of leaf nodes: " << val << "\n";
                break;
            case 3:
                cout << "Number of leaf nodes: " << tree.countLeaves() << "\n";
                break;
            case 4:
                cout << "In Order: ";
                if (tree.isEmpty()) cout << "Tree is empty\n"; else tree.inOrder();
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
