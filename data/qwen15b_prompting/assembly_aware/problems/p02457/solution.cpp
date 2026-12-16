#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Node {
    int val;
    int cnt;
    Node* left;
    Node* right;
};

Node* newNode(int val) {
    Node* node = new Node();
    node->val = val;
    node->cnt = 1;
    node->left = nullptr;
    node->right = nullptr;
    return node;
}

void insert(Node*& root, int val) {
    if (!root) {
        root = newNode(val);
        return;
    }
    if (val == root->val) {
        root->cnt++;
        return;
    }
    if (val < root->val) {
        insert(root->left, val);
    } else {
        insert(root->right, val);
    }
}

int find(Node* root, int val) {
    if (!root) return 0;
    if (val == root->val) return root->cnt;
    if (val < root->val) return find(root->left, val);
    return find(root->right, val);
}

void deleteNode(Node*& root, int val) {
    if (!root) return;
    if (val < root->val) deleteNode(root->left, val);
    else if (val > root->val) deleteNode(root->right, val);
    else {
        if (root->cnt > 1) {
            root->cnt--;
        } else {
            if (!root->left && !root->right) {
                delete root;
                root = nullptr;
            } else if (!root->left) {
                Node* temp = root;
                root = root->right;
                delete temp;
            } else if (!root->right) {
                Node* temp = root;
                root = root->left;
                delete temp;
            } else {
                Node* minRight = root->right;
                while (minRight->left) minRight = minRight->left;
                root->val = minRight->val;
                deleteNode(root->right, minRight->val);
            }
        }
    }
}

void dump(Node* root, int L, int R) {
    if (!root) return;
    if (root->val >= L && root->val <= R) cout << root->val << endl;
    dump(root->left, L, R);
    dump(root->right, L, R);
}

int main() {
    int q;
    cin >> q;
    vector<Node*> tree(1000005);
    for (int i = 0; i < q; ++i) {
        int type, x, L, R;
        cin >> type;
        switch (type) {
            case 0:
                insert(tree[x], x);
                break;
            case 1:
                cout << find(tree[x], x) << endl;
                break;
            case 2:
                deleteNode(tree[x], x);
                break;
            case 3:
                dump(tree[0], L, R);
                break;
        }
    }
    return 0;
}
