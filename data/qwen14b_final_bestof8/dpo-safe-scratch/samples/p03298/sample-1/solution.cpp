#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 18;
const int MAXK = (1 << MAXN);

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    string S;
    cin >> N >> S;
    
    int len = 2 * N;
    
    // dp[i][j][k] -> number of ways to color the first i chars and last j chars
    // such that the red characters form a palindrome and blue characters form a palindrome
    vector<vector<vector<ll>>> dp(N + 1, vector<vector<ll>>(N + 1, vector<ll>(MAXK, 0)));
    
    dp[0][0][0] = 1;
    
    for(int i = 0; i <= N; i++){
        for(int j = 0; j <= N; j++){
            for(int k = 0; k < MAXK; k++){
                if(dp[i][j][k] == 0) continue;
                
                if(i < N){
                    int nextk = k | (1 << i);
                    // Both red
                    if(S[i] == S[len - 1 - j]){
                        dp[i + 1][j][nextk] += dp[i][j][k];
                    }
                    // Both blue
                    dp[i + 1][j][k] += dp[i][j][k];
                }
                
                if(j < N){
                    // Both red
                    if(S[i] == S[len - 1 - j]){
                        dp[i][j + 1][k] += dp[i][j][k];
                    }
                    // Both blue
                    dp[i][j + 1][k] += dp[i][j][k];
                }
            }
        }
    }
    
    ll ans = 0;
    for(int k = 0; k < MAXK; k++){
        bool valid = true;
        for(int i = 0; i < N; i++){
            if(((k >> i) & 1) && (S[i] != S[len - 1 - i])){
                valid = false;
                break;
            }
        }
        if(valid){
            ans += dp[N][N][k];
        }
    }
    
    cout << ans << "\n";
    
    return 0;
}
