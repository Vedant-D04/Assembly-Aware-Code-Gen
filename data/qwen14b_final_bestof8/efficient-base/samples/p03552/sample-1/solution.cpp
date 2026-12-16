#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Z, W;
    cin >> N >> Z >> W;

    vector<int> a(N);
    for(auto &x : a) cin >> x;

    // If there's only one card, the final score is |Z - a[0]| or |W - a[0]|
    if(N == 1){
        cout << abs(Z - a[0]) << "\n";
        return 0;
    }

    // Initialize dp table
    vector<vector<pair<int,int>>> dp(N+1, vector<pair<int,int>>(2));

    // Base case
    dp[0][0] = {Z, Z}; // X's turn, initial value
    dp[0][1] = {W, W}; // Y's turn, initial value

    for(int i = 1; i <= N; ++i){
        int val = a[i-1];

        // X's turn
        dp[i][0].first = max(dp[i-1][1].second, max(abs(val - Z), abs(val - dp[i-1][0].first)));
        dp[i][0].second = max(dp[i-1][1].second, max(abs(val - W), abs(val - dp[i-1][0].first)));

        // Y's turn
        dp[i][1].first = min(dp[i-1][0].second, min(abs(val - Z), abs(val - dp[i-1][1].first)));
        dp[i][1].second = min(dp[i-1][0].second, min(abs(val - W), abs(val - dp[i-1][1].first)));
    }

    // The final score is the maximum possible score for X
    cout << max(dp[N][0].first, dp[N][0].second) << "\n";

    return 0;
}
