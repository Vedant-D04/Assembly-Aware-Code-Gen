#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    ll e, t;
    cin >> n >> e >> t;
    
    vector<ll> x(n + 1);
    for(int i = 1; i <= n; ++i)
        cin >> x[i];
    
    vector<ll> dp(n + 1, LLONG_MAX);
    dp[0] = 0;
    
    for(int i = 1; i <= n; ++i){
        for(int j = i - 1; j >= 0; --j){
            if(2 * (x[i] - x[j + 1]) >= t){
                dp[i] = min(dp[i], dp[j] - x[j] + x[i] + t);
            }else{
                dp[i] = min(dp[i], dp[j] - x[j] + x[i] + t);
                break;
            }
        }
    }
    
    cout << dp[n] + e - x[n] << '\n';
    
    return 0;
}
