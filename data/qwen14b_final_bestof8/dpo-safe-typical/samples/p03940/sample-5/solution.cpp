#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false); cin.tie(0);
    int n; ll e, t;
    cin >> n >> e >> t;
    vector<ll> x(n);
    for(auto &xi:x) cin >> xi;
    
    vector<ll> dp(n+1, LLONG_MAX);
    dp[0] = 0;
    for(int i = 0; i < n; ++i){
        for(int j = 0; j <= i; ++j){
            if(2*(x[i]-x[j]) >= t){
                if(dp[j] - x[j] + x[i] + t < dp[i]){
                    dp[i] = dp[j] - x[j] + x[i] + t;
                }
            }else{
                if(dp[j] - x[j] - 2*x[j+1] < dp[i]){
                    dp[i] = dp[j] - x[j] - 2*x[j+1];
                }
            }
        }
    }
    cout << dp[n] + e - x.back() << "\n";
}
