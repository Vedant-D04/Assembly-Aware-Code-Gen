#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 18;
const int MOD = 1e9 + 7;

ll dp[1 << (2 * MAXN)];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    string S;
    cin >> N >> S;
    
    int len = 2 * N;
    
    // Initialize the dp array
    fill(dp, dp + (1 << len), 0);
    dp[0] = 1;
    
    // Iterate over all possible bitmasks
    for(int mask = 0; mask < (1 << len); ++mask){
        if(dp[mask] == 0) continue;
        
        // Count the number of red and blue characters
        int red_count = 0, blue_count = 0;
        for(int i = 0; i < len; ++i){
            if(mask & (1 << i)){
                if(S[i] == S[len - 1 - i]){
                    ++red_count;
                } else {
                    break;
                }
            } else {
                if(S[i] == S[len - 1 - i]){
                    ++blue_count;
                } else {
                    break;
                }
            }
        }
        
        // If the counts match, update the next state
        if(red_count == blue_count){
            dp[mask | (1 << len)] = (dp[mask | (1 << len)] + dp[mask]) % MOD;
        }
    }
    
    cout << dp[(1 << len) - 1] << '\n';
    
    return 0;
}
