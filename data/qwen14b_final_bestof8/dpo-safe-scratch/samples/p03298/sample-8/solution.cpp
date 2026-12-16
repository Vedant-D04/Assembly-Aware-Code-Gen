#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 18;
const int MAXM = (1 << (2 * MAXN));

ll dp[2 * MAXN + 1][MAXM];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    string S;
    cin >> N >> S;
    
    int len = 2 * N;
    dp[0][0] = 1;
    
    for(int i = 0; i < len; i++){
        for(int mask = 0; mask < (1 << len); mask++){
            if(dp[i][mask] == 0) continue;
            
            for(int j = 0; j < len; j++){
                if(mask & (1 << j)) continue;
                
                int new_mask = mask | (1 << j);
                if(S[j] == S[len - 1 - i]){
                    dp[i + 1][new_mask] += dp[i][mask];
                }
            }
        }
    }
    
    ll ans = 0;
    for(int mask = 0; mask < (1 << len); mask++){
        bool valid = true;
        for(int i = 0; i < len / 2; i++){
            if((mask & (1 << i)) && !(mask & (1 << (len - 1 - i)))) valid = false;
            if(!(mask & (1 << i)) && (mask & (1 << (len - 1 - i)))) valid = false;
        }
        if(valid) ans += dp[len][mask];
    }
    
    cout << ans;
    
    return 0;
}
