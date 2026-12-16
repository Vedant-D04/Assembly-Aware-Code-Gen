#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 2005;
ll dp[MAXN][MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    ll Z, W;
    cin >> N >> Z >> W;
    
    vector<ll> cards(N + 1);
    for(int i = 1; i <= N; ++i)
        cin >> cards[i];
    
    // Initialize DP table
    for(int i = 1; i <= N; ++i)
        dp[i][1] = abs(cards[i] - W);
    
    for(int j = 2; j <= N; ++j) {
        for(int i = j; i >= 1; --i) {
            dp[i][j] = -1e18; // Initialize to a very small value
            for(int k = i; k <= j - 1; ++k) {
                dp[i][j] = max(dp[i][j], abs(cards[j] - dp[i][k]));
                if(k > 1)
                    dp[i][j] = max(dp[i][j], abs(cards[j] - dp[k+1][j]));
            }
        }
    }
    
    cout << dp[1][N] << "\n";
    
    return 0;
}
