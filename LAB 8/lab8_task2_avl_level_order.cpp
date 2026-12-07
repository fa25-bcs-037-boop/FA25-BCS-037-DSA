#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int data;
    int height;
    Node* left;
    Node* right;
    Node(int d) : data(d), height(1), left(nullptr), right(nullptr) {}
};

int height(Node* n) { return n ? n->height : 0; }
int balanceFactor(Node* n) { return n ? height(n->left) - height(n->right) : 0; }
void updateHeight(Node* n) { n->height = 1 + max(height(n->left), height(n->right)); }

// ---------- dynamic queue of tree nodes (used for level order) ----------
struct QNode {
    Node* tree;
    QNode* next;
    QNode(Node* t) : tree(t), next(nullptr) {}
};

class Queue {
    QNode* frontPtr;
    QNode* rearPtr;
    int count;
public:
    Queue() : frontPtr(nullptr), rearPtr(nullptr), count(0) {}
    ~Queue() { while (!isEmpty()) dequeue(); }
    bool isEmpty() const { return frontPtr == nullptr; }
    int size() const { return count; }
    void enqueue(Node* t) {
        QNode* q = new QNode(t);
        if (isEmpty()) frontPtr = rearPtr = q;
        else { rearPtr->next = q; rearPtr = q; }
        count++;
    }
    Node* dequeue() {
        QNode* q = frontPtr;
        Node* t = q->tree;
        frontPtr = q->next;
        if (!frontPtr) rearPtr = nullptr;
        delete q;
        count--;
        return t;
    }
};

class AVL {
    Node* root;

    Node* rotateRight(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        x->right = y;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        y->left = x;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    Node* rebalance(Node* n) {
        updateHeight(n);
        int bf = balanceFactor(n);

        if (bf > 1) {
            if (balanceFactor(n->left) < 0)                 // LR case
                n->left = rotateLeft(n->left);
            return rotateRight(n);                          // LL case (or second step of LR)
        }
        if (bf < -1) {
            if (balanceFactor(n->right) > 0)                // RL case
                n->right = rotateRight(n->right);
            return rotateLeft(n);                           // RR case (or second step of RL)
        }
        return n;
    }

    Node* insert(Node* n, int val, bool& added) {
        if (!n) { added = true; return new Node(val); }
        if (val < n->data)      n->left  = insert(n->left, val, added);
        else if (val > n->data) n->right = insert(n->right, val, added);
        else return n;                                      // duplicates are ignored
        return rebalance(n);
    }

    // Sideways picture (right subtree on top).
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
    AVL() : root(nullptr) {}
    ~AVL() { destroy(root); }

    bool isEmpty() const { return root == nullptr; }

    bool insert(int val) {
        bool added = false;
        root = insert(root, val, added);
        return added;
    }

    // Level order (breadth-first) traversal: visits the tree level by level,
    // left to right, using a queue. Prints each level on its own line.
    void levelOrder() const {
        if (!root) { cout << "Tree is empty\n"; return; }

        Queue q;
        q.enqueue(root);
        int level = 0;

        while (!q.isEmpty()) {
            int nodesInLevel = q.size();                    // everything now in the queue is one level
            cout << "Level " << level << ": ";
            for (int i = 0; i < nodesInLevel; i++) {
                Node* cur = q.dequeue();
                cout << cur->data << " ";
                if (cur->left)  q.enqueue(cur->left);
                if (cur->right) q.enqueue(cur->right);
            }
            cout << "\n";
            level++;
        }
    }

    // Same traversal, printed on a single line.
    void levelOrderFlat() const {
        if (!root) { cout << "Tree is empty\n"; return; }

        Queue q;
        q.enqueue(root);
        while (!q.isEmpty()) {
            Node* cur = q.dequeue();
            cout << cur->data << " ";
            if (cur->left)  q.enqueue(cur->left);
            if (cur->right) q.enqueue(cur->right);
        }
        cout << "\n";
    }

    void printTree() const { printTree(root, 0); }
};

int main() {
    AVL tree;
    int choice, val;

    do {
        cout << "\n--- AVL Tree: Level Order Traversal ---\n"
             << "1. Insert\n2. Level order (one line)\n3. Level order (level by level)\n"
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
                cout << "Level order: ";
                tree.levelOrderFlat();
                break;
            case 3:
                tree.levelOrder();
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
