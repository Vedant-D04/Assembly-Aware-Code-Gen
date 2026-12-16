#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Node {
    int val;
    int cnt;
    Node *left, *right;
    Node(int v) : val(v), cnt(1), left(nullptr), right(nullptr) {}
};

int get_cnt(Node* node) {
    return node ? node->cnt : 0;
}

Node* update(Node* old_node, int pos, int val) {
    if (!old_node) return new Node(val);
    Node* new_node = new Node(old_node->val);
    new_node->left = old_node->left;
    new_node->right = old_node->right;
    new_node->cnt = old_node->cnt;
    if (pos < val) {
        new_node->right = update(old_node->right, pos, val);
    } else {
        new_node->left = update(old_node->left, pos, val);
    }
    new_node->cnt++;
    return new_node;
}

int query(Node* node, int k) {
    if (!node) return -1;
    if (k <= get_cnt(node->left)) {
        return query(node->left, k);
    } else if (k == get_cnt(node->left) + 1) {
        return node->val;
    } else {
        return query(node->right, k - get_cnt(node->left) - 1);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    vector<Node*> roots(N + 1);
    roots[0] = nullptr;

    for (int i = 0; i < N; ++i) {
        roots[i + 1] = update(roots[i], i + 1, a[i]);
    }

    vector<int> medians;
    for (int l = 0; l < N; ++l) {
        for (int r = l; r < N; ++r) {
            int len = r - l + 1;
            int median_pos = len / 2 + 1;
            int median = query(roots[r + 1], median_pos) - query(roots[l], median_pos);
            medians.push_back(median);
        }
    }

    int M = medians.size();
    sort(medians.begin(), medians.end());
    cout << medians[M / 2] << '\n';

    return 0;
}
