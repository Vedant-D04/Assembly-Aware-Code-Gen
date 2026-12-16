#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    ll A, B;
    cin >> n >> A >> B;

    vector<ll> S(n);
    for(auto &x : S) cin >> x;

    // dp[i][j] = number of ways to partition S[0:i] into X and Y
    // j = 0: last element was added to X
    // j = 1: last element was added to Y
    vector<vector<ll>> dp(n+1, vector<ll>(2, 0));

    // Base case: there's one way to partition an empty set (do nothing)
    dp[0][0] = 1;
    dp[0][1] = 1;

    for(int i=1; i<=n; ++i){
        ll x = S[i-1];
        // If we add x to X, the previous element must have been at most x-A
        // Find the largest index j such that S[j] <= x-A
        int j = lower_bound(S.begin(), S.begin()+i-1, x-A) - S.begin();
        dp[i][0] = (dp[i][0] + dp[j+1][1]) % MOD;

        // If we add x to Y, the previous element must have been at most x-B
        // Find the largest index j such that S[j] <= x-B
        j = lower_bound(S.begin(), S.begin()+i-1, x-B) - S.begin();
        dp[i][1] = (dp[i][1] + dp[j+1][0]) % MOD;
    }

    // The answer is the sum of ways to partition S[0:n] with the last element in either X or Y
    cout << (dp[n][0] + dp[n][1]) % MOD << "\n";

    return 0;
}
