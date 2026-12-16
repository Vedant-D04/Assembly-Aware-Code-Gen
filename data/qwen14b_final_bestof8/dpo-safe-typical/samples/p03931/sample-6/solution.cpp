#include <iostream>
using namespace std;

const int MOD = 1000000007;

int main(){
    int n, t;
    cin >> n >> t;
    int dp[2][256] = {0};
    dp[0][0] = 1;
    for(int i = 0; i < n; ++i){
        int x;
        cin >> x;
        for(int j = 0; j < 256; ++j){
            dp[(i+1)%2][j] = dp[i%2][j];
            if(dp[i%2][j]){
                dp[(i+1)%2][j^x]++;
                dp[(i+1)%2][j^x] %= MOD;
            }
        }
    }
    long long ans = 0;
    long long fact = 1;
    for(int i = 1; i <= n; ++i){
        fact = fact * i % MOD;
        if(dp[n%2][t])
            ans = (ans + (long long)dp[n%2][t] * fact % MOD) % MOD;
    }
    cout << ans;
}
