#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    string S;
    cin >> N >> S;

    const int MAX = (1 << N);
    vector<vector<ll>> dp(N + 1, vector<ll>(MAX, 0));

    // Base case: no characters colored
    dp[0][0] = 1;

    for(int i = 0; i < N; ++i){
        for(int j = 0; j < MAX; ++j){
            if(dp[i][j] == 0) continue;
            for(int k = 0; k < N; ++k){
                int mask1 = (j & (1 << k));
                int mask2 = ((j >> k) & 1);
                if(mask1 == mask2){
                    dp[i + 1][j | (1 << k)] += dp[i][j];
                }
                else{
                    dp[i + 1][j] += dp[i][j];
                }
            }
        }
    }

    ll result = 0;
    for(int j = 0; j < MAX; ++j){
        bool valid = true;
        for(int k = 0; k < N; ++k){
            int mask1 = (j & (1 << k));
            int mask2 = ((j >> k) & 1);
            if(S[k] != S[2 * N - 1 - k]){
                if(mask1 != mask2){
                    valid = false;
                    break;
                }
            }
            else{
                if(mask1 != mask2){
                    valid = false;
                    break;
                }
            }
        }
        if(valid){
            result += dp[N][j];
        }
    }

    cout << result << "\n";
    return 0;
}
