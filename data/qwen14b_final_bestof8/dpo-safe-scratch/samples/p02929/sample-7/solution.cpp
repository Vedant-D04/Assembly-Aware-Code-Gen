#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    string S;
    cin >> N >> S;
    
    // If the initial configuration is already all 'W', return 0
    bool all_white = true;
    for(char c : S){
        if(c == 'B'){
            all_white = false;
            break;
        }
    }
    if(all_white){
        cout << 0 << endl;
        return 0;
    }
    
    // dp[i][j] will store the number of ways to make the first i segments all 'W'
    // where the last segment ends at position j
    vector<vector<ll>> dp(N+1, vector<ll>(2*N+1, 0));
    
    // Base case: There's one way to have zero segments made all 'W'
    dp[0][0] = 1;
    
    // Fill the DP table
    for(int i = 1; i <= N; ++i){
        for(int j = 1; j <= 2*N; ++j){
            // Try to end the i-th segment at position j
            // The previous segment must end at a position k such that 1 <= k < j
            for(int k = 1; k < j; ++k){
                // Check if the segment from k to j can be inverted to all 'W'
                bool can_invert = true;
                for(int l = k; l <= j; ++l){
                    if(S[l-1] == 'W'){
                        can_invert = false;
                        break;
                    }
                }
                if(can_invert){
                    dp[i][j] = (dp[i][j] + dp[i-1][k]) % MOD;
                }
            }
        }
    }
    
    // Sum up all ways to make N segments all 'W'
    ll ans = 0;
    for(int j = 1; j <= 2*N; ++j){
        ans = (ans + dp[N][j]) % MOD;
    }
    
    cout << ans << endl;
}
