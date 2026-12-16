#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for(auto &x : a) cin >> x;
    sort(a.begin(), a.end());
    vector<vector<int>> dp(1 << n, vector<int>(256));
    dp[0][0] = 1;
    for(int i = 0; i < (1 << n); ++i){
        for(int j = 0; j < n; ++j){
            if(i & (1 << j)) continue;
            int ni = i | (1 << j);
            for(int x = 0; x < 256; ++x){
                dp[ni][(x ^ a[j]) % MOD] += dp[i][x];
                dp[ni][(x ^ a[j]) % MOD] %= MOD;
            }
        }
    }
    cout << dp[(1 << n) - 1][k] << '\n';
}
