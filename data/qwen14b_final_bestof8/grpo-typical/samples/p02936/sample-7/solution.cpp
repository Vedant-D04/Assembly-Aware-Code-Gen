#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val = 0;
    vector<Node*> children;
};

void update(Node* node, int increment) {
    node->val += increment;
    for (auto child : node->children) {
        update(child, increment);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<Node> nodes(n);

    int a, b;
    for(int i = 0; i < n-1; ++i) {
        cin >> a >> b;
        --a; --b;
        nodes[a].children.push_back(&nodes[b]);
        nodes[b].children.push_back(&nodes[a]);
    }

    int p, x;
    for(int i = 0; i < q; ++i) {
        cin >> p >> x;
        --p;
        update(&nodes[p], x);
    }

    for(int i = 0; i < n; ++i) {
        cout << nodes[i].val << ' ';
    }
    cout << '\n';

    return 0;
}
