#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    ll z, w;
    cin >> n >> z >> w;
    vector<ll> a(n);
    for(auto &x: a) cin >> x;
    vector<vector<ll>> dp(n+1, vector<ll>(2));
    dp[0][0] = z;
    dp[0][1] = w;
    for(int i=1;i<=n;i++){
        dp[i][0] = max(dp[i-1][1] + abs(a[i-1] - dp[i-1][0]), dp[i-1][0]);
        dp[i][1] = min(dp[i-1][0] + abs(a[i-1] - dp[i-1][1]), dp[i-1][1]);
    }
    cout << abs(dp[n][0] - dp[n][1]) << "\n";
}
