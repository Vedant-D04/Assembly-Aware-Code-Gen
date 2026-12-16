#include <bits/stdc++.h>
using namespace std;
typedef signed long long ll;

int N;
string S;
ll dp[65536][65536]; // dp[mask1][mask2] to store the count of valid ways

void solve() {
    cin >> N >> S;
    memset(dp, 0, sizeof(dp));
    
    // Count the number of ways to split the first half
    for (int mask1 = 0; mask1 < (1 << N); mask1++) {
        string a, b;
        for (int i = 0; i < N; i++) {
            if (mask1 & (1 << i)) a += S[i];
            else b += S[i];
        }
        int hash_a = 0, hash_b = 0;
        for (char c : a) hash_a = (hash_a * 26 + c - 'a') % 65536;
        for (char c : b) hash_b = (hash_b * 26 + c - 'a') % 65536;
        dp[hash_a][hash_b]++;
    }
    
    ll ret = 0;
    // Count the number of ways to split the second half
    for (int mask2 = 0; mask2 < (1 << N); mask2++) {
        string a, b;
        for (int i = 0; i < N; i++) {
            if (mask2 & (1 << i)) a += S[2 * N - 1 - i];
            else b += S[2 * N - 1 - i];
        }
        int hash_a = 0, hash_b = 0;
        for (char c : a) hash_a = (hash_a * 26 + c - 'a') % 65536;
        for (char c : b) hash_b = (hash_b * 26 + c - 'a') % 65536;
        ret += dp[hash_b][hash_a];
    }
    
    cout << ret << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}
