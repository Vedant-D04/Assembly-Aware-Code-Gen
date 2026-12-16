#include <iostream>
#include <string>
#include <vector>
using namespace std;

typedef long long ll;

ll dp[19][19][2];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    string S;
    cin >> N >> S;
    
    dp[0][0][0] = 1;
    for(int i=0;i<N;i++){
        for(int j=0;j<=i;j++){
            for(int k=0;k<=j;k++){
                if(dp[i][j][k] == 0) continue;
                if(S[i] == S[N*2-1-i]){
                    dp[i+1][j][k] += dp[i][j][k];
                    dp[i+1][j+1][k] += dp[i][j][k];
                    dp[i+1][j][k+1] += dp[i][j][k];
                } else {
                    if(k == 0){
                        dp[i+1][j+1][k] += dp[i][j][k];
                    }
                    if(k == j){
                        dp[i+1][j][k+1] += dp[i][j][k];
                    }
                }
            }
        }
    }
    
    ll ans = 0;
    for(int j=0;j<=N;j++){
        ans += dp[N][j][j];
    }
    
    cout << ans << '\n';
}
