#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Z, W;
    cin >> N >> Z >> W;

    vector<int> a(N);
    for(auto &x: a) cin >> x;

    if(N == 1){
        cout << abs(a[0] - W) << '\n';
        return 0;
    }

    int dp[N+1][2];
    dp[1][0] = abs(a[0] - W);
    dp[1][1] = abs(a[0] - Z);

    for(int i = 2; i <= N; ++i){
        dp[i][0] = max(dp[i-1][1], abs(a[i-1] - W));
        dp[i][1] = max(dp[i-1][0], abs(a[i-1] - Z));
    }

    cout << dp[N][0] << '\n';

    return 0;
}
