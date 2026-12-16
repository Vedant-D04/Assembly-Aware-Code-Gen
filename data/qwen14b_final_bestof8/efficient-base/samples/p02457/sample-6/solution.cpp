#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    int cnt;
    Node *left, *right;
    Node(int v) : val(v), cnt(1), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int x) {
    if (!root) return new Node(x);
    if (x == root->val) {
        root->cnt++;
    } else if (x < root->val) {
        root->left = insert(root->left, x);
    } else {
        root->right = insert(root->right, x);
    }
    return root;
}

int find(Node* root, int x) {
    if (!root) return 0;
    if (x == root->val) return root->cnt;
    if (x < root->val) return find(root->left, x);
    return find(root->right, x);
}

Node* remove(Node* root, int x) {
    if (!root) return nullptr;
    if (x < root->val) {
        root->left = remove(root->left, x);
    } else if (x > root->val) {
        root->right = remove(root->right, x);
    } else {
        if (!root->left) {
            Node* tmp = root->right;
            delete root;
            return tmp;
        } else if (!root->right) {
            Node* tmp = root->left;
            delete root;
            return tmp;
        } else {
            Node* successor = root->right;
            while (successor->left) successor = successor->left;
            root->val = successor->val;
            root->right = remove(root->right, successor->val);
        }
    }
    return root;
}

void dump(Node* root, int L, int R) {
    if (!root) return;
    dump(root->left, L, R);
    if (root->val >= L && root->val <= R) {
        cout << root->val << '\n';
    }
    dump(root->right, L, R);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    Node* root = nullptr;

    for (int i = 0; i < q; ++i) {
        int op;
        cin >> op;
        if (op == 0) {
            int x;
            cin >> x;
            root = insert(root, x);
            cout << find(root, x) << '\n';
        } else if (op == 1) {
            int x;
            cin >> x;
            cout << find(root, x) << '\n';
        } else if (op == 2) {
            int x;
            cin >> x;
            root = remove(root, x);
        } else {
            int L, R;
            cin >> L >> R;
            dump(root, L, R);
        }
    }

    return 0;
}
