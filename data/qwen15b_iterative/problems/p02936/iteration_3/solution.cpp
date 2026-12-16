#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <algorithm>

using namespace std;

struct Node {
    int val;
    unordered_map<int, Node*> children;
};

void dfs(Node* node, unordered_map<int, int>& result, queue<Node*>& q) {
    result[node->val]++;
    q.push(node);
    for (auto& child : node->children) {
        if (!result.count(child.first)) {
            dfs(child.second, result, q);
            result[node->val] += result[child.first];
        }
    }
}

int main() {
    int N, Q;
    cin >> N >> Q;

    unordered_map<int, Node*> nodes;
    for (int i = 1; i <= N; ++i) {
        nodes[i] = new Node();
    }

    for (int i = 1; i < N; ++i) {
        int a, b;
        cin >> a >> b;
        nodes[a]->children[b] = nodes[b];
        nodes[b]->children[a] = nodes[a];
    }

    unordered_map<int, int> result;
    queue<Node*> q;

    dfs(nodes[1], result, q);

    for (int i = 0; i < Q; ++i) {
        int p, x;
        cin >> p >> x;
        result[p] += x;
    }

    while (!q.empty()) {
        Node* node = q.front();
        q.pop();
        cout << result[node->val] << " ";
    }
    cout << endl;

    // Clean up memory
    for (auto& node : nodes) {
        delete node.second;
    }

    return 0;
}
