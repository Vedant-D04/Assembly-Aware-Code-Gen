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
    for(auto &x:D) cin >> x;
    sort(D.begin(), D.end());
    vector<vector<ll>> dp(N+1, vector<ll>(T+1, 0));
    dp[0][0] = 1;
    for(int i=1;i<=N;++i){
        for(int j=0;j<=T;++j){
            dp[i][j] = dp[i-1][j];
            if(j > 0) dp[i][j] = (dp[i][j] + dp[i-1][j-1]) % MOD;
            if(i > 1 && D[i-1] - D[i-2] <= T) dp[i][j] = (dp[i][j] + dp[i-2][j]) % MOD;
        }
    }
    cout << dp[N][T] << endl;
}
