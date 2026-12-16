#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll N, A, B;
    cin >> N >> A >> B;

    vector<ll> S(N);
    for(int i=0;i<N;++i) cin >> S[i];

    ll ans = 0;
    ll dp[2][N+1] = {0};
    dp[0][0] = dp[1][0] = 1;

    for(int i=1;i<=N;++i){
        int cur = i&1, prev = cur^1;
        dp[cur][i] = (dp[prev][i-1] + dp[cur][i-1]) % MOD;
        if(i > 1 && S[i-1] - S[i-2] >= A){
            dp[cur][i] = (dp[cur][i] + dp[prev][i-2]) % MOD;
        }
        if(i > 1 && S[i-1] - S[i-2] >= B){
            dp[cur][i] = (dp[cur][i] + dp[cur][i-2]) % MOD;
        }
    }

    for(int i=0;i<=N;++i){
        ans = (ans + dp[N&1][i]) % MOD;
    }

    cout << ans << '\n';
}
