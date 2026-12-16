#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<int> h(N);
    for(auto &x : h) cin >> x;
    
    // dp[i] = number of ways to paint the first i columns
    vector<long long> dp(N + 1);
    dp[0] = 1;
    
    for(int i = 1; i <= N; ++i){
        dp[i] = (dp[i - 1] * 4) % MOD;
        if(i > 1){
            int diff = min(h[i - 1], h[i - 2]) - 1;
            if(diff > 0){
                dp[i] = (dp[i] - dp[i - 2] + MOD) % MOD;
            }
        }
    }
    
    cout << dp[N] << '\n';
    return 0;
}
