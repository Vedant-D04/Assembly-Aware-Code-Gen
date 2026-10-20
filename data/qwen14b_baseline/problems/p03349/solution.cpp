#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 305;
const int MAXK = 305;
const int MOD = 1e9 + 7;

ll dp[MAXN][MAXK];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, K, M;
    cin >> N >> K >> M;
    
    // Initialize dp array
    for(int i = 0; i <= N; ++i){
        for(int j = 0; j <= K; ++j){
            dp[i][j] = 0;
        }
    }
    
    // Base case: There's one way to have an empty sequence
    dp[0][0] = 1;
    
    // Fill the dp table
    for(int i = 1; i <= N; ++i){
        for(int j = 1; j <= K; ++j){
            for(int k = 1; k <= j; ++k){
                dp[i][j] = (dp[i][j] + dp[i-1][k]) % M;
            }
        }
    }
    
    // Sum up all valid tuples
    ll result = 0;
    for(int j = 1; j <= K; ++j){
        result = (result + dp[N][j]) % M;
    }
    
    cout << result << "\n";
    
    return 0;
}
