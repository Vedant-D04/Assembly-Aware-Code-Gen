#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N, T;
    cin >> N >> T;
    vector<int> D(N);
    for(auto &x : D) cin >> x;
    
    vector<ll> dp(N, 0);
    dp[0] = 1;
    
    for(int i=1; i<N; ++i){
        for(int j=i-T; j<i; ++j){
            if(j >= 0 && D[j] > D[i]){
                dp[i] = (dp[i] + dp[j]) % MOD;
            }
        }
        dp[i] = (dp[i] + dp[i-1]) % MOD;
    }
    
    cout << dp[N-1] << '\n';
}
