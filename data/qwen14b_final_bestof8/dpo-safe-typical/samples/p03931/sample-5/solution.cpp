#include <iostream>
using namespace std;

const int MOD = 1000000007;

int main(){
    int n, k, x;
    cin >> n >> k;
    long long dp[2][256][101] = {};
    dp[0][0][0] = 1;
    for(int i = 0; i < n; ++i){
        cin >> x;
        for(int j = 0; j < 256; ++j){
            for(int l = 0; l <= i; ++l){
                long long &cur = dp[i%2][j][l];
                long long &next = dp[(i+1)%2][j][l];
                next += cur;
                next %= MOD;
                if(cur){
                    long long &next_xor = dp[(i+1)%2][j^x][l+1];
                    next_xor += cur;
                    next_xor %= MOD;
                }
                cur = 0;
            }
        }
    }
    long long ans = 0, f = 1;
    for(int i = 1; i <= n; ++i){
        f = (f * i) % MOD;
        ans += dp[n%2][k][i] * f;
        ans %= MOD;
    }
    cout << ans;
    return 0;
}
