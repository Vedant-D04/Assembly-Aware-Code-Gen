#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    ll Z, W;
    cin >> N >> Z >> W;

    vector<ll> a(N);
    for(auto &x : a) cin >> x;

    vector<vector<ll>> dp(N+1, vector<ll>(2));
    dp[0][0] = Z;
    dp[0][1] = W;

    for(int i = 1; i <= N; ++i){
        dp[i][0] = max(dp[i-1][1] + abs(a[i-1] - dp[i-1][0]), dp[i-1][0]);
        dp[i][1] = min(dp[i-1][0] + abs(a[i-1] - dp[i-1][1]), dp[i-1][1]);
    }

    cout << abs(dp[N][0] - dp[N][1]) << '\n';

    return 0;
}
