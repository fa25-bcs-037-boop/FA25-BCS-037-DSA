#include <iostream>
using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;
    int height;
};

Node* newNode(int key) {
    Node* n = new Node;
    n->key = key;
    n->left = NULL;
    n->right = NULL;
    n->height = 1;
    return n;
}

int maxOf(int a, int b) { return a > b ? a : b; }

int height(Node* n) {
    if (n == NULL) return 0;
    return n->height;
}


int getBalance(Node* n) {
    if (n == NULL) return 0;
    return height(n->left) - height(n->right);
}


Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* b = x->right;
    x->right = y;
    y->left = b;
    y->height = 1 + maxOf(height(y->left), height(y->right));
    x->height = 1 + maxOf(height(x->left), height(x->right));
    return x;
}


Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* b = y->left;
    y->left = x;
    x->right = b;
    x->height = 1 + maxOf(height(x->left), height(x->right));
    y->height = 1 + maxOf(height(y->left), height(y->right));
    return y;
}

Node* insert(Node* root, int key) {

    if (root == NULL) return newNode(key);
    if (key < root->key) root->left = insert(root->left, key);
    else if (key > root->key) root->right = insert(root->right, key);
    else return root;

   
    root->height = 1 + maxOf(height(root->left), height(root->right));
    int bal = getBalance(root);

    
    if (bal > 1 && key < root->left->key) {          
        cout << "   LL case at " << root->key << " (balance " << bal << ")\n";
        return rightRotate(root);
    }
    if (bal < -1 && key > root->right->key) {        
        cout << "   RR case at " << root->key << " (balance " << bal << ")\n";
        return leftRotate(root);
    }
    if (bal > 1 && key > root->left->key) {          
        cout << "   LR case at " << root->key << " (balance " << bal << ")\n";
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (bal < -1 && key < root->right->key) {        
        cout << "   RL case at " << root->key << " (balance " << bal << ")\n";
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
}

void preorder(Node* root) {
    if (root == NULL) return;
    cout << root->key << " ";
    preorder(root->left);
    preorder(root->right);
}

void inorder(Node* root) {
    if (root == NULL) return;
    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

int main() {
    int keys[] = {90, 30, 80, 70, 50, 60, 40, 100, 120, 20, 10, 110};
    Node* root = NULL;

    for (int i = 0; i < 12; i++) {
        cout << "Insert " << keys[i] << "\n";
        root = insert(root, keys[i]);
    }

    cout << "\nPreorder: ";
    preorder(root);
    cout << "\nInorder : ";
    inorder(root);
    cout << "\nRoot = " << root->key << ", tree height = " << root->height << "\n";
    return 0;
}
