#include <bits/stdc++.h>
using namespace std;

vector<int> adj[100001];
int subtreeSize[100001];

int dfs(int node, int parent) {
    int size = 1;
    for (int child : adj[node]) {
        if (child != parent) {
            size += dfs(child, node);
        }
    }
    return subtreeSize[node] = size - 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    for (int i = 0; i < N - 1; ++i) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    dfs(1, -1);

    if (subtreeSize[1] % 2 == 0) {
        cout << "Bob\n";
    } else {
        cout << "Alice\n";
    }

    return 0;
}
