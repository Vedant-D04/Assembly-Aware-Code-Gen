#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll dp[2005][2005];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    ll Z, W;
    cin >> N >> Z >> W;

    vector<ll> a(N);
    for(auto &x : a) cin >> x;

    // Initialize dp array with -1
    memset(dp, -1, sizeof(dp));

    function<ll(int, int)> solve = [&](int player, int idx){
        if(idx == N){
            if(player == 0) return -1e18; // Invalid state for player X
            else return abs(Z - W); // Final score for player Y
        }

        ll &ans = dp[player][idx];
        if(ans != -1) return ans;

        if(player == 0){
            ans = -1e18;
            for(int i = idx; i < N; ++i){
                ans = max(ans, solve(1, i + 1));
            }
        } else {
            ans = 1e18;
            for(int i = idx; i < N; ++i){
                if(player % 2 == 0){
                    ans = min(ans, abs(a[i] - W) + solve(0, i + 1));
                } else {
                    ans = min(ans, abs(a[i] - Z) + solve(1, i + 1));
                }
            }
        }
        return ans;
    };

    cout << solve(0, 0) << '\n';

    return 0;
}
