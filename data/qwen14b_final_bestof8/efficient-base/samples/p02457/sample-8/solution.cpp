#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Node {
    int key;
    Node *left, *right;
    int size;
    bool deleted;

    Node(int k) : key(k), left(nullptr), right(nullptr), size(1), deleted(false) {}
};

int getSize(Node* n) {
    return n ? n->size : 0;
}

void updateSize(Node* n) {
    if (n) n->size = getSize(n->left) + getSize(n->right) + (n->deleted ? 0 : 1);
}

Node* rotateRight(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;
    x->right = y;
    y->left = T2;
    updateSize(y);
    updateSize(x);
    return x;
}

Node* rotateLeft(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;
    y->left = x;
    x->right = T2;
    updateSize(x);
    updateSize(y);
    return y;
}

int getBalance(Node* n) {
    return n ? getSize(n->left) - getSize(n->right) : 0;
}

Node* insertNode(Node* node, int key) {
    if (!node) return new Node(key);

    if (key < node->key)
        node->left = insertNode(node->left, key);
    else if (key > node->key)
        node->right = insertNode(node->right, key);

    updateSize(node);

    int balance = getBalance(node);

    if (balance > 1 && key < node->left->key)
        return rotateRight(node);

    if (balance < -1 && key > node->right->key)
        return rotateLeft(node);

    if (balance > 1 && key > node->left->key) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    if (balance < -1 && key < node->right->key) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}

Node* findNode(Node* node, int key) {
    if (!node || node->key == key)
        return node;

    if (key < node->key)
        return findNode(node->left, key);

    return findNode(node->right, key);
}

Node* minValueNode(Node* node) {
    Node* current = node;
    while (current->left != nullptr)
        current = current->left;
    return current;
}

Node* deleteNode(Node* root, int key) {
    if (!root) return root;

    if (key < root->key)
        root->left = deleteNode(root->left, key);
    else if (key > root->key)
        root->right = deleteNode(root->right, key);
    else {
        root->deleted = true;
    }

    updateSize(root);

    int balance = getBalance(root);

    if (balance > 1 && getBalance(root->left) >= 0)
        return rotateRight(root);

    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }

    if (balance < -1 && getBalance(root->right) <= 0)
        return rotateLeft(root);

    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }

    return root;
}

void dump(Node* root, int L, int R) {
    if (!root) return;

    dump(root->left, L, R);
    if (!root->deleted && root->key >= L && root->key <= R)
        cout << root->key << '\n';
    dump(root->right, L, R);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    Node* root = nullptr;

    for (int i = 0; i < q; ++i) {
        int type;
        cin >> type;

        if (type == 0) {
            int x;
            cin >> x;
            root = insertNode(root, x);
            cout << getSize(root) << '\n';
        } else if (type == 1) {
            int x;
            cin >> x;
            Node* found = findNode(root, x);
            cout << (found && !found->deleted ? 1 : 0) << '\n';
        } else if (type == 2) {
            int x;
            cin >> x;
            root = deleteNode(root, x);
        } else if (type == 3) {
            int L, R;
            cin >> L >> R;
            dump(root, L, R);
        }
    }

    return 0;
}
