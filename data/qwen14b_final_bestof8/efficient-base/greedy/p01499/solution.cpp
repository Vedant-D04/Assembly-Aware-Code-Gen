#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, T;
    cin >> N >> T;

    vector<int> D(N);
    for(int &d : D) cin >> d;

    vector<ll> dp(N, 0);
    dp[0] = 1;

    for(int i = 1; i < N; ++i){
        for(int j = 0; j <= T && i - j >= 0; ++j){
            if(D[i] >= D[i - j]){
                dp[i] = (dp[i] + dp[i - j]) % MOD;
            }
        }
    }

    cout << dp[N - 1] << '\n';

    return 0;
}
