#include <cstring>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int dp[101][4][2];

int solve(const string &num, int pos, int k, bool tight) {
    if (pos == num.size()) {
        return k == 0;
    }
    if (dp[pos][k][tight] != -1) {
        return dp[pos][k][tight];
    }
    int limit = tight ? (num[pos] - '0') : 9;
    int ans = 0;
    for (int d = 0; d <= limit; ++d) {
        if (d == 0) {
            ans += solve(num, pos + 1, k, tight && (d == limit));
        } else {
            ans += solve(num, pos + 1, k - 1, tight && (d == limit));
        }
    }
    return dp[pos][k][tight] = ans;
}

int main() {
    string N;
    int K;
    cin >> N >> K;
    memset(dp, -1, sizeof(dp));
    cout << solve(N, 0, K, true) << endl;
    return 0;
}
