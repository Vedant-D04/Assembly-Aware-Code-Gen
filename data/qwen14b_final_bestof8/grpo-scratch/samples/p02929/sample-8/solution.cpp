#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    string S;
    cin >> N >> S;
    
    vector<int> black_positions;
    for(int i = 0; i < 2 * N; ++i){
        if(S[i] == 'B'){
            black_positions.push_back(i);
        }
    }
    
    int M = black_positions.size();
    if(M != 2 * N - 2 * (N % 2)){
        cout << 0 << "\n";
        return 0;
    }
    
    vector<vector<int>> dp(N + 1, vector<int>(M + 1, 0));
    dp[0][0] = 1;
    
    for(int i = 1; i <= N; ++i){
        for(int j = i - 1; j <= M; ++j){
            if(j >= 1){
                dp[i][j] = (dp[i][j] + dp[i - 1][j - 1]) % MOD;
            }
            if(j + 1 <= M){
                dp[i][j] = (dp[i][j] + dp[i - 1][j + 1]) % MOD;
            }
        }
    }
    
    cout << dp[N][M] << "\n";
    return 0;
}
