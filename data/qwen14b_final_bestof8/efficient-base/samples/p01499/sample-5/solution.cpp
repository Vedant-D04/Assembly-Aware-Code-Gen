#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N, T;
    cin >> N >> T;
    
    vector<int> D(N);
    for(int &d : D) cin >> d;
    
    vector<long long> dp(N+1, 0);
    dp[0] = 1;
    
    for(int i = 1; i <= N; ++i){
        for(int j = 1; j <= T+1; ++j){
            if(i - j >= 0 && D[i-1] >= D[i-j-1]){
                dp[i] += dp[i-j];
                dp[i] %= MOD;
            }
        }
    }
    
    cout << dp[N] << '\n';
    
    return 0;
}
