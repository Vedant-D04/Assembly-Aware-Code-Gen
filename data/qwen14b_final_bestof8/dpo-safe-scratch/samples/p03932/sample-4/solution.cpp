#include <bits/stdc++.h>
using namespace std;

int main(){
    int H, W;
    cin >> H >> W;
    vector<vector<long long>> A(H, vector<long long>(W));
    for(int i = 0; i<H; i++){
        for(int j = 0; j<W; j++){
            cin >> A[i][j];
        }
    }
    long long dp[H][W][H+W-1];
    memset(dp, 0LL, sizeof(dp));
    dp[0][0][0] = A[0][0];
    for(int k = 1; k<H+W-1; k++){
        for(int i = 0; i<H; i++){
            for(int j = 0; j<W; j++){
                if(i>0 && k-i-j>=0){
                    dp[i][j][k] = max(dp[i][j][k], dp[i-1][j][k-i-1]+A[i][j]);
                }
                if(j>0 && k-i-j>=0){
                    dp[i][j][k] = max(dp[i][j][k], dp[i][j-1][k-i-1]+A[i][j]);
                }
                if(i<H-1 && k-i-j>=0){
                    dp[i][j][k] = max(dp[i][j][k], dp[i+1][j][k-i-1]+A[i][j]);
                }
                if(j<W-1 && k-i-j>=0){
                    dp[i][j][k] = max(dp[i][j][k], dp[i][j+1][k-i-1]+A[i][j]);
                }
            }
        }
    }
    cout << dp[H-1][W-1][H+W-2] << endl;
}
