#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Node {
    int val;
    vector<int> children;
};

void dfs(Node* node, int parent) {
    node->val = 0;
    for (int child : node->children) {
        if (child != parent) {
            dfs(node->children[child], node->val);
            node->val += node->children[child]->val;
        }
    }
}

int main() {
    int N, Q;
    cin >> N >> Q;

    vector<Node> nodes(N + 1);
    for (int i = 1; i < N; ++i) {
        int a, b;
        cin >> a >> b;
        nodes[a].children.push_back(b);
        nodes[b].children.push_back(a);
    }

    dfs(&nodes[1], 0);

    for (int i = 0; i < Q; ++i) {
        int p, x;
        cin >> p >> x;
        nodes[p].val += x;
    }

    for (int i = 1; i <= N; ++i) {
        cout << nodes[i].val << " ";
    }
    cout << endl;

    return 0;
}
