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

    // dp[i][j] = max score if it's player j's turn with i cards left in the deck
    vector<vector<ll>> dp(N+1, vector<ll>(2, -1e18));
    dp[0][0] = 0; // base case: no cards left, score is 0

    // Fill the DP table
    for(int i = 1; i <= N; ++i){
        for(int j = 0; j < 2; ++j){
            ll best = -1e18;
            for(int k = 1; k <= i; ++k){
                ll gain = abs(a[i-k] - (j ? Z : W));
                if(j == 0){ // X's turn
                    best = max(best, gain - dp[i-k][1]);
                } else { // Y's turn
                    best = min(best, -gain + dp[i-k][0]);
                }
            }
            dp[i][j] = best;
        }
    }

    cout << dp[N][0] << '\n';

    return 0;
}
