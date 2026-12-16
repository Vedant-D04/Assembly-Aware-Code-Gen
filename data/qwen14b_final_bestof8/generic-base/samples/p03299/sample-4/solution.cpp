#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N;
    cin >> N;
    vector<int> h(N);
    for(auto &x:h) cin >> x;
    
    vector<ll> dp(N, 1);
    for(int i=1; i<N; ++i){
        int common = min(h[i], h[i-1]) - 1;
        if(common < 0){
            cout << 0;
            return 0;
        }
        dp[i] = (dp[i-1] * (1LL << (common * 2))) % MOD;
    }
    cout << dp[N-1];
}
