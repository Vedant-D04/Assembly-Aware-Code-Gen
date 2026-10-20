#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

vector<vector<int>> adj;
vector<int> depth;
vector<vector<int>> dp;

void dfs(int node, int parent) {
    depth[node] = depth[parent] + 1;
    for (int child : adj[node]) {
        if (child != parent) {
            dfs(child, node);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;
    adj.resize(N + 1);
    depth.resize(N + 1, 0);
    dp.resize(N + 1, vector<int>(N + 1, 0));

    for (int i = 0; i < N - 1; ++i) {
        int x, y;
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    dfs(1, 0);

    dp[0][0] = 1;
    for (int i = 1; i <= N; ++i) {
        for (int j = 0; j <= i; ++j) {
            if (j > 0) {
                dp[i][j] = dp[i - 1][j - 1];
            }
            if (j < i) {
                dp[i][j] = (dp[i][j] + dp[i - 1][j] * (i - j)) % MOD;
            }
        }
    }

    cout << dp[N][N / 2] << "\n";

    return 0;
}
