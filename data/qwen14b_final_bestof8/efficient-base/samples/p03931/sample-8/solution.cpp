#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1000000007;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for(int &x : a) cin >> x;

    // dp[mask][xor_value] will store the number of subsequences
    // with xor_value formed by elements corresponding to bits set in mask
    vector<vector<ll>> dp(1<<n, vector<ll>(256, 0));

    // Base case: empty subsequence has xor value 0
    dp[0][0] = 1;

    for(int i = 0; i < n; ++i){
        for(int mask = 0; mask < (1<<n); ++mask){
            if(mask & (1<<i)){
                int new_mask = mask ^ (1<<i);
                int new_xor = dp[new_mask][a[i]] % MOD;
                dp[mask][new_xor] = (dp[mask][new_xor] + dp[new_mask][a[i]]) % MOD;
            }
        }
    }

    // The answer is the number of subsequences with xor value k
    cout << dp[(1<<n)-1][k] << '\n';

    return 0;
}
