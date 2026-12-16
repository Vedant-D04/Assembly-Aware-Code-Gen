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
    for(auto &x: a) cin >> x;

    // dp[i][j] = max score X can achieve when playing optimally
    // starting from the i-th card, with j being the current player (0 for X, 1 for Y)
    vector<vector<ll>> dp(N + 1, vector<ll>(2, -1e18));

    // Base case: when there are no cards left, the score is 0
    dp[N][0] = 0;
    dp[N][1] = 0;

    // Fill the dp table
    for(int i = N - 1; i >= 0; --i){
        for(int j = 0; j < 2; ++j){
            if(j == 0){ // Player X's turn
                for(int k = 1; k <= N - i; ++k){
                    ll score = abs(a[i + k - 1] - W) + dp[i + k][1];
                    dp[i][j] = max(dp[i][j], score);
                }
            } else { // Player Y's turn
                for(int k = 1; k <= N - i; ++k){
                    ll score = abs(a[i + k - 1] - Z) + dp[i + k][0];
                    dp[i][j] = min(dp[i][j], score);
                }
            }
        }
    }

    cout << dp[0][0] << '\n';

    return 0;
}
