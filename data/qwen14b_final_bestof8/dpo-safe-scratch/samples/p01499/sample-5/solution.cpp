#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, T;
    cin >> N >> T;
    vector<int> D(N);
    for(auto &x : D) cin >> x;

    vector<long long> dp(N+1, 0);
    dp[0] = 1;
    for(int i=0; i<N; i++){
        for(int j=N-1; j>=0; j--){
            if(D[j] >= D[i] - T){
                dp[j+1] = (dp[j+1] + dp[j]) % MOD;
            }
        }
    }

    cout << dp[N] << "\n";
}
