#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 998244353;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    ll k;
    cin >> s >> k;
    int n = s.size();
    vector<vector<int>> dp(n + 1, vector<int>(n + 1));
    dp[0][0] = 1;
    for(int i = 0; i < n; ++i){
        int zeros = 0, ones = 0;
        for(int j = i; j >= 0; --j){
            if(s[j] == '0') ++zeros;
            else ++ones;
            if(zeros > ones) break;
            dp[i + 1][zeros] = (dp[i + 1][zeros] + dp[j][zeros - 1]) % MOD;
        }
    }
    int ans = 0;
    for(int i = 0; i <= n; ++i){
        ans = (ans + dp[n][i]) % MOD;
    }
    cout << ans << '\n';
}
