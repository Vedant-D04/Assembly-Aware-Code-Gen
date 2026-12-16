#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> h(N);
    for(auto &x : h) cin >> x;

    vector<ll> dp(1 << 4, 0);
    dp[0] = 1;
    for(int i = 0; i < N - 1; ++i){
        vector<ll> ndp(1 << 4, 0);
        for(int mask = 0; mask < (1 << 4); ++mask){
            if(dp[mask] == 0) continue;
            for(int mask2 = 0; mask2 < (1 << 4); ++mask2){
                bool valid = true;
                for(int k = 0; k < 4; ++k){
                    if(mask & (1 << k) && mask2 & (1 << k)) valid = false;
                }
                if(valid){
                    ndp[mask2] = (ndp[mask2] + dp[mask]) % MOD;
                }
            }
        }
        dp = ndp;
    }

    ll ans = 0;
    for(int i = 0; i < N; ++i){
        ans = (ans * ((1LL << (min(h[i], h[i+1]) - 1)) % MOD)) % MOD;
    }
    for(int mask = 0; mask < (1 << 4); ++mask){
        ans = (ans * dp[mask]) % MOD;
    }

    cout << ans << '\n';

    return 0;
}
