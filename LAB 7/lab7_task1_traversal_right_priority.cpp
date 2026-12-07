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

    // Right-branch-priority traversals: the right child is always visited
    // before the left child.

    // Pre Order (NRL): Node, Right, Left
    void preOrderNRL(Node* n) const {
        if (!n) return;
        cout << n->data << " ";
        preOrderNRL(n->right);
        preOrderNRL(n->left);
    }

    // Post Order (RLN): Right, Left, Node
    void postOrderRLN(Node* n) const {
        if (!n) return;
        postOrderRLN(n->right);
        postOrderRLN(n->left);
        cout << n->data << " ";
    }

    // In Order (RNL): Right, Node, Left  (gives descending order in a BST)
    void inOrderRNL(Node* n) const {
        if (!n) return;
        inOrderRNL(n->right);
        cout << n->data << " ";
        inOrderRNL(n->left);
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

    void preOrderNRL()  const { preOrderNRL(root); cout << endl; }
    void postOrderRLN() const { postOrderRLN(root); cout << endl; }
    void inOrderRNL()   const { inOrderRNL(root); cout << endl; }
};

int main() {
    BST tree;
    int choice, val;

    do {
        cout << "\n--- BST: Right Branch Priority Traversals ---\n"
             << "1. Insert\n2. Pre Order  (NRL)\n3. Post Order (RLN)\n"
             << "4. In Order   (RNL)\n0. Exit\nChoice: ";
        if (!(cin >> choice)) break;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> val;
                if (tree.insert(val)) cout << val << " inserted\n";
                else cout << val << " already exists, ignored\n";
                break;
            case 2:
                cout << "Pre Order (NRL):  ";
                if (tree.isEmpty()) cout << "Tree is empty\n"; else tree.preOrderNRL();
                break;
            case 3:
                cout << "Post Order (RLN): ";
                if (tree.isEmpty()) cout << "Tree is empty\n"; else tree.postOrderRLN();
                break;
            case 4:
                cout << "In Order (RNL):   ";
                if (tree.isEmpty()) cout << "Tree is empty\n"; else tree.inOrderRNL();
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
