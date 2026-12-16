#include <iostream>
#include <vector>

using namespace std;

struct Node {
    int val;
    vector<Node*> children;
};

Node* buildTree(int n) {
    Node* root = new Node();
    for (int i = 1; i <= n; ++i) {
        root->children.push_back(nullptr);
    }
    return root;
}

void dfs(Node* node, int parent, int& sum) {
    if (!node) return;
    sum += node->val;
    for (auto child : node->children) {
        if (child != parent) {
            dfs(child, node->val, sum);
        }
    }
}

void updateCounter(Node* node, int parent, int x) {
    if (!node) return;
    node->val += x;
    for (auto child : node->children) {
        if (child != parent) {
            updateCounter(child, node->val, x);
        }
    }
}

void printCounters(Node* root) {
    if (!root) return;
    cout << root->val << " ";
    for (auto child : root->children) {
        printCounters(child);
    }
}

int main() {
    int n, q;
    cin >> n >> q;
    Node* root = buildTree(n);

    for (int i = 0; i < n - 1; ++i) {
        int a, b;
        cin >> a >> b;
        root->children[a - 1] = new Node();
        root->children[b - 1] = new Node();
        root->children[a - 1]->parent = root;
        root->children[b - 1]->parent = root;
    }

    while (q--) {
        int p, x;
        cin >> p >> x;
        updateCounter(root, 0, x);
    }

    printCounters(root);
    deleteTree(root);
    return 0;
}

void deleteTree(Node* root) {
    if (!root) return;
    for (auto child : root->children) {
        deleteTree(child);
    }
    delete root;
}
