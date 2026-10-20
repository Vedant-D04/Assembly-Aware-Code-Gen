#include <iostream>
#include <vector>
#include <queue>

using namespace std;

struct Node {
    int weight;
    bool isBlack;
};

bool dfs(int node, int parent, const vector<vector<int>>& tree, const vector<int>& X, vector<Node>& nodes) {
    if (X[node] == 0) {
        nodes[node].weight = 0;
        nodes[node].isBlack = false;
        return true;
    }

    int blackSum = 0;
    int whiteSum = 0;
    bool canBeBlack = false;
    bool canBeWhite = false;

    for (int child : tree[node]) {
        if (child == parent) continue;
        if (!dfs(child, node, tree, X, nodes)) return false;

        if (nodes[child].isBlack) {
            blackSum += nodes[child].weight;
        } else {
            whiteSum += nodes[child].weight;
        }
    }

    if (blackSum <= X[node]) {
        nodes[node].weight = X[node] - blackSum;
        nodes[node].isBlack = true;
        canBeBlack = true;
    }

    if (whiteSum <= X[node]) {
        nodes[node].weight = X[node] - whiteSum;
        nodes[node].isBlack = false;
        canBeWhite = true;
    }

    return canBeBlack || canBeWhite;
}

int main() {
    int N;
    cin >> N;

    vector<vector<int>> tree(N);
    for (int i = 1; i < N; ++i) {
        int P;
        cin >> P;
        tree[P-1].push_back(i);
    }

    vector<int> X(N);
    for (int i = 0; i < N; ++i) {
        cin >> X[i];
    }

    vector<Node> nodes(N);

    if (dfs(0, -1, tree, X, nodes)) {
        cout << "POSSIBLE" << endl;
    } else {
        cout << "IMPOSSIBLE" << endl;
    }

    return 0;
}
