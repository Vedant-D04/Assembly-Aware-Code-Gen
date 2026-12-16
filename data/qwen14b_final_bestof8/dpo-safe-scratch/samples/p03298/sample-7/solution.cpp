#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MAXN = 18;

int N;
string S;
ll dp[MAXN][MAXN];

void solve() {
    for (int i = 0; i < N; i++) {
        dp[i][i] = 1;
    }
    for (int len = 2; len <= N; len++) {
        for (int i = 0; i + len - 1 < N; i++) {
            int j = i + len - 1;
            if (S[i] == S[j]) {
                dp[i][j] = dp[i+1][j-1] + 2 * dp[i+1][j];
            } else {
                dp[i][j] = 2 * dp[i+1][j];
            }
        }
    }
    cout << dp[0][N-1] << endl;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> N >> S;
    solve();
}
