#include <iostream>
#include <vector>
#include <unordered_map>
#include <map>
#include <numeric>

using namespace std;

struct Node {
    int val;
    unordered_map<int, Node*> children;
};

void dfs(Node* node, map<int, int>& result, vector<bool>& visited) {
    visited[node->val] = true;
    result[node->val] = node->val;
    for (auto& child : node->children) {
        if (!visited[child.first]) {
            dfs(child.second, result, visited);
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

    map<int, int> result;
    vector<bool> visited(N + 1, false);

    dfs(nodes[1], result, visited);

    for (int i = 0; i < Q; ++i) {
        int p, x;
        cin >> p >> x;
        result[p] += x;
    }

    for (int i = 1; i <= N; ++i) {
        cout << result[i] << " ";
    }
    cout << endl;

    // Clean up memory
    for (auto& node : nodes) {
        delete node.second;
    }

    return 0;
}
