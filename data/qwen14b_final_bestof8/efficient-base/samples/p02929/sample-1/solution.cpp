#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    string S;
    cin >> S;

    int black_count = 0;
    for(char c : S){
        if(c == 'B') black_count++;
    }

    // If the number of black squares is odd, it's impossible to make all squares white
    if(black_count % 2 != 0){
        cout << "0\n";
        return 0;
    }

    // Initialize dp array
    vector<vector<ll>> dp(N+1, vector<ll>(black_count+1, 0));
    dp[0][0] = 1; // Base case: 1 way to have 0 black squares with 0 flips

    // Fill the dp table
    for(int i = 1; i <= N; ++i){
        for(int j = 0; j <= black_count; ++j){
            dp[i][j] = dp[i-1][j]; // No flip
            if(j >= 2){
                dp[i][j] = (dp[i][j] + dp[i-1][j-2]) % MOD; // Flip a pair with 2 black squares
            }
            if(j >= 1 && j < black_count){
                dp[i][j] = (dp[i][j] + dp[i-1][j-1] * (i - 1)) % MOD; // Flip a pair with 1 black square
            }
            if(j < black_count){
                dp[i][j] = (dp[i][j] + dp[i-1][j] * (i - 1)) % MOD; // Flip a pair with 0 black squares
            }
        }
    }

    cout << dp[N][0] << "\n";
}
