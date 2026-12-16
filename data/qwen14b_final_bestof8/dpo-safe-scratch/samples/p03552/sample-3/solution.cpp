#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

ll dp[2005][2005];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    ll z, w;
    cin >> n >> z >> w;
    vector<ll> a(n);
    for(auto &x : a) cin >> x;
    
    memset(dp, 0, sizeof(dp));
    if(n == 1){
        cout << abs(a[0] - w);
        return 0;
    }
    if(n == 2){
        cout << max(abs(a[0] - w), abs(a[1] - z));
        return 0;
    }
    for(int i = n-2; i >= 0; --i){
        for(int j = n-1; j > i; --j){
            dp[i][j] = max(abs(a[i] - w) + dp[i+1][j], abs(a[j] - z) + dp[i][j-1]);
        }
    }
    cout << dp[0][n-1];
}
