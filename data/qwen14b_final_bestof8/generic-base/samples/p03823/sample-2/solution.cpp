#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

ll power(ll x, ll y) {
    if (y == 0) return 1;
    ll p = power(x, y / 2);
    p = (p * p) % MOD;
    if (y % 2) p = (p * x) % MOD;
    return p;
}

ll inv(ll x) {
    return power(x, MOD - 2);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    ll A, B;
    cin >> N >> A >> B;
    
    vector<ll> S(N);
    for(auto &s : S) cin >> s;
    
    // Transform S[i] to S'[i] = (S[i] - S[0]) / A
    for(int i = 0; i < N; ++i){
        S[i] = (S[i] - S[0]) / A;
    }
    
    // Find the maximum value in S'
    ll max_val = *max_element(S.begin(), S.end());
    
    // DP array to store the number of ways to partition up to max_val
    vector<ll> dp(max_val + 1, 0);
    dp[0] = 1;
    
    for(int i = 0; i < N; ++i){
        vector<ll> new_dp(max_val + 1, 0);
        for(ll j = 0; j <= max_val; ++j){
            if(j + S[i] <= max_val){
                new_dp[j + S[i]] = (new_dp[j + S[i]] + dp[j]) % MOD;
            }
        }
        dp.swap(new_dp);
    }
    
    // Calculate the total number of valid partitions
    ll total_partitions = 0;
    for(ll i = 0; i <= max_val; ++i){
        total_partitions = (total_partitions + dp[i]) % MOD;
    }
    
    // Subtract the invalid partitions where elements are too close
    for(int i = 0; i < N; ++i){
        for(int j = i + 1; j < N; ++j){
            if(S[j] - S[i] < B){
                ll diff = S[j] - S[i];
                ll x = (S[j] + S[i] + B - 1) / B;
                total_partitions = (total_partitions - dp[x]) % MOD;
                if(total_partitions < 0) total_partitions += MOD;
            }
        }
    }
    
    cout << total_partitions << '\n';
}
