#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1e9 + 7;

ll dp[101][101];

int main(){
    int N;
    cin >> N;
    vector<int> h(N);
    for(int i = 0; i < N; ++i){
        cin >> h[i];
    }

    // Initialize dp
    memset(dp, 0, sizeof(dp));
    dp[0][0] = 1;

    for(int i = 0; i < N; ++i){
        ll sum = 0;
        for(int j = 0; j <= h[i]; ++j){
            sum = (sum + dp[i][j]) % MOD;
        }
        for(int j = 0; j <= h[i]; ++j){
            dp[i+1][j] = (sum * ((1LL << (h[i] - j)) % MOD)) % MOD;
            if(i > 0){
                dp[i+1][j] = (dp[i+1][j] - (dp[i][j] * ((1LL << (h[i] - j)) % MOD)) % MOD + MOD) % MOD;
                if(j > 0){
                    dp[i+1][j] = (dp[i+1][j] + (dp[i][j-1] * ((1LL << (h[i] - j + 1)) % MOD)) % MOD) % MOD;
                }
            }
        }
    }

    ll result = 0;
    for(int j = 0; j <= h[N-1]; ++j){
        result = (result + dp[N][j]) % MOD;
    }
    cout << result << endl;
}
