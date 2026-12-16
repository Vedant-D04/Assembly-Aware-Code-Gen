#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, Z, W;
    cin >> N >> Z >> W;
    vector<int> a(N);
    for(auto &x: a) cin >> x;

    if(N == 1){
        cout << abs(a[0] - Z) << "\n";
        return 0;
    }

    vector<vector<int>> dp(N+1, vector<int>(2, 0));
    dp[N-1][0] = abs(a[N-1] - W);
    dp[N-1][1] = abs(a[N-1] - Z);

    for(int i=N-2; i>=0; --i){
        dp[i][0] = max(abs(a[i] - W), dp[i+1][1]);
        dp[i][1] = min(dp[i+1][0], dp[i+2][1] + abs(a[i] - Z));
    }

    cout << dp[0][0] << "\n";
}
