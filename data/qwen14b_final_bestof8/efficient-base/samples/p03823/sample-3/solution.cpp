#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n, a, b;
    cin >> n >> a >> b;
    vector<ll> s(n);
    for(auto &x : s) cin >> x;

    // Initialize DP table
    vector<ll> dp(n+1, 0);
    dp[0] = 1;

    // Iterate over each element in the set
    for(int i = 0; i < n; ++i){
        vector<ll> new_dp(n+1, 0);
        for(int j = 0; j <= n; ++j){
            new_dp[j] = dp[j];
            if(j > 0 && s[i] - s[i-j] >= a)
                new_dp[j] = (new_dp[j] + dp[j-1]) % MOD;
            if(j < n && s[i+j] - s[i] >= b)
                new_dp[j+1] = (new_dp[j+1] + dp[j]) % MOD;
        }
        dp = move(new_dp);
    }

    // Sum up all valid partitions
    ll result = 0;
    for(auto x : dp) result = (result + x) % MOD;

    cout << result << '\n';
}
