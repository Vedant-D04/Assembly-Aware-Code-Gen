#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

// Function to find the root of x using path compression
int find(vector<int> &parent, int x) {
    if (parent[x] != x)
        parent[x] = find(parent, parent[x]);
    return parent[x];
}

// Function to union sets of x and y
void unite(vector<int> &parent, vector<int> &rank, int x, int y) {
    x = find(parent, x);
    y = find(parent, y);
    if (x == y) return;
    if (rank[x] < rank[y])
        parent[x] = y;
    else if (rank[x] > rank[y])
        parent[y] = x;
    else {
        parent[y] = x;
        rank[x]++;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    while (cin >> N >> M && (N || M)) {
        vector<int> parent(N + 1);
        vector<int> rank(N + 1, 0);
        for (int i = 1; i <= N; ++i)
            parent[i] = i;

        for (int i = 0; i < M; ++i) {
            int a, b;
            cin >> a >> b;
            unite(parent, rank, a, b);
        }

        unordered_map<int, int> componentSize;
        for (int i = 1; i <= N; ++i)
            componentSize[find(parent, i)]++;

        long long result = 1;
        for (const auto &pair : componentSize) {
            result = result * (1LL << pair.second) % MOD;
        }

        cout << result << "\n";
    }

    return 0;
}
