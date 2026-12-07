#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int data;
    int height;                            // height of the subtree rooted here (leaf = 1)
    Node* left;
    Node* right;
    Node(int d) : data(d), height(1), left(nullptr), right(nullptr) {}
};

int height(Node* n) { return n ? n->height : 0; }
int balanceFactor(Node* n) { return n ? height(n->left) - height(n->right) : 0; }
void updateHeight(Node* n) { n->height = 1 + max(height(n->left), height(n->right)); }

class AVL {
    Node* root;

    // ---------- the two basic (single) rotations ----------

    /* Right rotation: used when the left side is too heavy (LL case)
              y                x
             / \              / \
            x   C    ==>     A   y
           / \                  / \
          A   B                B   C
    */
    Node* rotateRight(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        x->right = y;
        updateHeight(y);
        updateHeight(x);
        return x;                          // new root of this subtree
    }

    /* Left rotation: used when the right side is too heavy (RR case)
            x                    y
           / \                  / \
          A   y      ==>       x   C
             / \              / \
            B   C            A   B
    */
    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        y->left = x;
        updateHeight(x);
        updateHeight(y);
        return y;                          // new root of this subtree
    }

    // ---------- rebalancing: picks one of the four rotation types ----------
    Node* rebalance(Node* n) {
        updateHeight(n);
        int bf = balanceFactor(n);

        if (bf > 1) {                                       // left heavy
            if (balanceFactor(n->left) >= 0) {
                // LL case -> single right rotation
                cout << "  [LL imbalance at " << n->data << "] Right rotation on " << n->data << "\n";
                return rotateRight(n);
            } else {
                // LR case -> left rotation on left child, then right rotation
                cout << "  [LR imbalance at " << n->data << "] Left rotation on " << n->left->data
                     << ", then Right rotation on " << n->data << "\n";
                n->left = rotateLeft(n->left);
                return rotateRight(n);
            }
        }
        if (bf < -1) {                                      // right heavy
            if (balanceFactor(n->right) <= 0) {
                // RR case -> single left rotation
                cout << "  [RR imbalance at " << n->data << "] Left rotation on " << n->data << "\n";
                return rotateLeft(n);
            } else {
                // RL case -> right rotation on right child, then left rotation
                cout << "  [RL imbalance at " << n->data << "] Right rotation on " << n->right->data
                     << ", then Left rotation on " << n->data << "\n";
                n->right = rotateRight(n->right);
                return rotateLeft(n);
            }
        }
        return n;                                           // already balanced
    }

    Node* insert(Node* n, int val, bool& added) {
        if (!n) { added = true; return new Node(val); }
        if (val < n->data)      n->left  = insert(n->left, val, added);
        else if (val > n->data) n->right = insert(n->right, val, added);
        else return n;                                      // duplicates are ignored
        return rebalance(n);
    }

    Node* findMin(Node* n) const {
        while (n->left) n = n->left;
        return n;
    }

    Node* remove(Node* n, int val, bool& found) {
        if (!n) return nullptr;
        if (val < n->data) {
            n->left = remove(n->left, val, found);
        } else if (val > n->data) {
            n->right = remove(n->right, val, found);
        } else {
            found = true;
            if (!n->left || !n->right) {                    // 0 or 1 child
                Node* child = n->left ? n->left : n->right;
                delete n;
                return child;                               // child may be nullptr
            }
            Node* succ = findMin(n->right);                 // 2 children: use successor
            n->data = succ->data;
            bool dummy = false;
            n->right = remove(n->right, succ->data, dummy);
        }
        return rebalance(n);
    }

    void inOrder(Node* n) const {
        if (!n) return;
        inOrder(n->left);
        cout << n->data << " ";
        inOrder(n->right);
    }

    // Sideways picture (right subtree on top); shows value and balance factor.
    void printTree(Node* n, int depth) const {
        if (!n) return;
        printTree(n->right, depth + 1);
        for (int i = 0; i < depth; i++) cout << "      ";
        cout << n->data << " (bf=" << balanceFactor(n) << ")\n";
        printTree(n->left, depth + 1);
    }

    void destroy(Node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

public:
    AVL() : root(nullptr) {}
    ~AVL() { destroy(root); }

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

    void clear() { destroy(root); root = nullptr; }
    void inOrder() const { inOrder(root); cout << endl; }
    void printTree() const { printTree(root, 0); }
};

int main() {
    AVL tree;
    int choice, val;

    do {
        cout << "\n--- AVL Tree: Rotations ---\n"
             << "1. Insert\n2. Delete\n3. Display (In Order)\n"
             << "4. Display tree shape (root at left, right subtree on top)\n"
             << "5. Clear tree\n0. Exit\nChoice: ";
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
            case 5:
                tree.clear();
                cout << "Tree cleared\n";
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
