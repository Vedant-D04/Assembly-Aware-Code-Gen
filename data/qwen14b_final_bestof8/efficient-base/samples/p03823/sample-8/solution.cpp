#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long a, b;
    cin >> n >> a >> b;

    vector<long long> s(n);
    for(auto &x: s) cin >> x;

    vector<int> dp(n+1);
    dp[0] = 1;

    for(int i=0; i<n; ++i){
        vector<int> new_dp(n+1, 0);
        for(int j=0; j<=n; ++j){
            if(dp[j] == 0) continue;
            if(j+1 <= n && s[i] - s[j] >= a)
                new_dp[j+1] = (new_dp[j+1] + dp[j]) % MOD;
            if(s[i] - s[max(0, j-1)] >= b)
                new_dp[j] = (new_dp[j] + dp[j]) % MOD;
        }
        swap(dp, new_dp);
    }

    cout << dp[n] << '\n';
}
