#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1e9 + 7;

vector<vector<int>> multiply(const vector<vector<int>>& A, const vector<vector<int>>& B, int N) {
    vector<vector<int>> C(N, vector<int>(N, 0));
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            for (int k = 0; k < N; ++k) {
                C[i][j] = (C[i][j] + (ll)A[i][k] * B[k][j]) % MOD;
            }
        }
    }
    return C;
}

vector<vector<int>> power(vector<vector<int>>& A, ll K, int N) {
    vector<vector<int>> result(N, vector<int>(N, 0));
    for (int i = 0; i < N; ++i) {
        result[i][i] = 1;
    }
    while (K > 0) {
        if (K & 1) {
            result = multiply(result, A, N);
        }
        A = multiply(A, A, N);
        K >>= 1;
    }
    return result;
}

int main() {
    int N;
    ll K;
    cin >> N >> K;
    vector<vector<int>> adj(N, vector<int>(N));
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            cin >> adj[i][j];
        }
    }
    vector<vector<int>> result = power(adj, K, N);
    int ans = 0;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            ans = (ans + result[i][j]) % MOD;
        }
    }
    cout << ans << endl;
    return 0;
}
