#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    long long H, W, N;
    cin >> H >> W >> N;
    long long sr, sc;
    cin >> sr >> sc;
    string S, T;
    cin >> S >> T;
    
    auto check = [&](long long x, long long y){
        return x >= 1 && x <= H && y >= 1 && y <= W;
    };
    
    vector<vector<long long>> dp(N+1, vector<long long>(4));
    
    for(long long i=0;i<4;i++){
        if(check(sr,sc)){
            dp[0][i] = 1;
        }
    }
    
    for(long long i=0;i<N;i++){
        for(long long j=0;j<4;j++){
            if(dp[i][j]){
                long long dx = 0, dy = 0;
                if(S[i] == 'U') dx = -1;
                else if(S[i] == 'D') dx = 1;
                else if(S[i] == 'L') dy = -1;
                else dy = 1;
                
                for(long long k=0;k<4;k++){
                    long long nx = sr + dx + (k==0?-1:0) + (k==1?1:0);
                    long long ny = sc + dy + (k==2?-1:0) + (k==3?1:0);
                    if(check(nx,ny)){
                        dp[i+1][k] = 1;
                    }
                }
            }
        }
        
        if(dp[i+1][0] || dp[i+1][1] || dp[i+1][2] || dp[i+1][3]){
            long long dx = 0, dy = 0;
            if(T[i] == 'U') dx = -1;
            else if(T[i] == 'D') dx = 1;
            else if(T[i] == 'L') dy = -1;
            else dy = 1;
            
            for(long long k=0;k<4;k++){
                long long nx = sr + dx + (k==0?-1:0) + (k==1?1:0);
                long long ny = sc + dy + (k==2?-1:0) + (k==3?1:0);
                if(check(nx,ny)){
                    dp[i+1][k] = 1;
                }
            }
        }
        
        if(dp[i+1][0] || dp[i+1][1] || dp[i+1][2] || dp[i+1][3]){
            sr += (dp[i+1][0]?-1:0) + (dp[i+1][1]?1:0);
            sc += (dp[i+1][2]?-1:0) + (dp[i+1][3]?1:0);
        }
    }
    
    if(check(sr,sc)){
        cout << "YES";
    }else{
        cout << "NO";
    }
}
