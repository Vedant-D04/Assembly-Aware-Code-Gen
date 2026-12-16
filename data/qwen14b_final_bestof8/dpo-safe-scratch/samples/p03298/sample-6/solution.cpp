#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 18;
const int MAXM = (1 << MAXN);

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    string S;
    cin >> N >> S;
    
    int len = 2 * N;
    vector<vector<vector<ll>>> dp(len + 1, vector<vector<ll>>(MAXM, vector<ll>(MAXM, 0)));
    dp[0][0][0] = 1;
    
    for(int i = 0; i < len; ++i){
        for(int j = 0; j < MAXM; ++j){
            for(int k = 0; k < MAXM; ++k){
                if(dp[i][j][k] == 0) continue;
                
                // Try coloring the current character red
                if(i < N){
                    int new_j = j | (1 << i);
                    int new_k = k | (1 << (len - 1 - i));
                    if((j & (1 << i)) == 0 && (k & (1 << (len - 1 - i))) == 0){
                        dp[i + 1][new_j][new_k] += dp[i][j][k];
                    }
                } else {
                    if(((j & (1 << (i - N))) != 0) && ((k & (1 << (len - 1 - (i - N)))) != 0)){
                        dp[i + 1][j][k] += dp[i][j][k];
                    }
                }
                
                // Try coloring the current character blue
                if(i < N){
                    int new_j = j;
                    int new_k = k | (1 << (len - 1 - i));
                    if((k & (1 << (len - 1 - i))) == 0){
                        dp[i + 1][new_j][new_k] += dp[i][j][k];
                    }
                } else {
                    if(((j & (1 << (i - N))) == 0) && ((k & (1 << (len - 1 - (i - N)))) != 0)){
                        dp[i + 1][j][k] += dp[i][j][k];
                    }
                }
            }
        }
    }
    
    ll result = 0;
    for(int j = 0; j < MAXM; ++j){
        for(int k = 0; k < MAXM; ++k){
            if(dp[len][j][k] > 0){
                result += dp[len][j][k];
            }
        }
    }
    
    cout << result << "\n";
    return 0;
}
