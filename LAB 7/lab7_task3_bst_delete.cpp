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

    Node* findMin(Node* n) const {
        while (n->left) n = n->left;
        return n;
    }

    // Deletes 'val' from the subtree rooted at 'node' and returns the new root
    // of that subtree. Sets 'found' to true if the value existed.
    // 'announce' controls whether the deletion case is printed (it is turned
    // off for the internal removal of the successor in Case 3).
    Node* remove(Node* node, int val, bool& found, bool announce = true) {
        if (!node) return nullptr;         // value not in tree

        if (val < node->data) {
            node->left = remove(node->left, val, found, announce);
        } else if (val > node->data) {
            node->right = remove(node->right, val, found, announce);
        } else {
            found = true;

            // Case 1: node with no child (leaf)
            if (!node->left && !node->right) {
                if (announce) cout << "(Case 1: leaf node)\n";
                delete node;
                return nullptr;
            }
            // Case 2: node with one child -> replace node by that child
            if (!node->left) {
                if (announce) cout << "(Case 2: node with one child - right)\n";
                Node* child = node->right;
                delete node;
                return child;
            }
            if (!node->right) {
                if (announce) cout << "(Case 2: node with one child - left)\n";
                Node* child = node->left;
                delete node;
                return child;
            }
            // Case 3: node with two children -> copy the in-order successor
            // (smallest value in the right subtree) here, then delete that node.
            if (announce) cout << "(Case 3: node with two children)\n";
            Node* succ = findMin(node->right);
            node->data = succ->data;
            bool dummy = false;
            node->right = remove(node->right, succ->data, dummy, false);
        }
        return node;
    }

    void inOrder(Node* n) const {
        if (!n) return;
        inOrder(n->left);
        cout << n->data << " ";
        inOrder(n->right);
    }

    // Sideways picture of the tree (right subtree on top) so the structure is visible.
    void printTree(Node* n, int depth) const {
        if (!n) return;
        printTree(n->right, depth + 1);
        for (int i = 0; i < depth; i++) cout << "    ";
        cout << n->data << "\n";
        printTree(n->left, depth + 1);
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

    bool remove(int val) {
        bool found = false;
        root = remove(root, val, found);
        return found;
    }

    void inOrder() const { inOrder(root); cout << endl; }
    void printTree() const { printTree(root, 0); }
};

int main() {
    BST tree;
    int choice, val;

    do {
        cout << "\n--- BST: Deletion ---\n"
             << "1. Insert\n2. Delete\n3. Display (In Order)\n"
             << "4. Display tree shape (root at left, right subtree on top)\n0. Exit\nChoice: ";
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
                cout << "Enter value to delete: ";
                cin >> val;
                if (tree.remove(val)) cout << val << " deleted\n";
                else cout << val << " not found\n";
                break;
            case 3:
                cout << "In Order: ";
                if (tree.isEmpty()) cout << "Tree is empty\n"; else tree.inOrder();
                break;
            case 4:
                if (tree.isEmpty()) cout << "Tree is empty\n"; else tree.printTree();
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
