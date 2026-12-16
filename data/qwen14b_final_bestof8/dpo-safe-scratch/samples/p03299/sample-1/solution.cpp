#include <iostream>
#include <vector>
using namespace std;

const int MOD = 1e9 + 7;

int main(){
    int N;
    cin >> N;
    vector<int> h(N);
    for(int i=0;i<N;i++){
        cin >> h[i];
    }
    
    // dp[i][j] will store the number of ways to paint the first i columns
    // such that the i-th column has exactly j squares painted red at the top.
    vector<vector<long long>> dp(N+1, vector<long long>(10, 0));
    dp[0][0] = 1; // Base case: 1 way to paint 0 columns
    
    for(int i=1;i<=N;i++){
        for(int j=0;j<=min(9, h[i-1]);j++){
            for(int k=0;k<=min(9, h[i-1]);k++){
                if(j+k >= 1 && j+k <= 9){
                    dp[i][j] = (dp[i][j] + dp[i-1][k]) % MOD;
                }
            }
        }
    }
    
    long long result = 0;
    for(int j=0;j<=min(9, h[N-1]);j++){
        result = (result + dp[N][j]) % MOD;
    }
    
    cout << result << endl;
    return 0;
}
