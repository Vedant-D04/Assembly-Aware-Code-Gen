#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

typedef long long ll;

ll dp[19][19][1 << 18];

int main(){
    int N;
    cin >> N;
    string S;
    cin >> S;
    
    // Initialize dp array
    for(int i = 0; i <= N; ++i){
        for(int j = 0; j <= N; ++j){
            for(int k = 0; k < (1 << N); ++k){
                dp[i][j][k] = 0;
            }
        }
    }
    
    dp[0][0][0] = 1;
    
    for(int i = 0; i < N; ++i){
        for(int j = 0; j <= N; ++j){
            for(int k = 0; k < (1 << N); ++k){
                if(dp[i][j][k] == 0) continue;
                
                // Case 1: Color the i-th character red
                if(j < N){
                    dp[i + 1][j + 1][k | (1 << j)] += dp[i][j][k];
                }
                
                // Case 2: Color the i-th character blue
                if((k & (1 << (N - j - 1))) == 0){
                    dp[i + 1][j][k] += dp[i][j][k];
                }
            }
        }
    }
    
    ll ans = 0;
    for(int k = 0; k < (1 << N); ++k){
        ans += dp[N][N][k];
    }
    
    cout << ans << endl;
    
    return 0;
}
