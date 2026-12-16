using namespace std;
#include <bits/stdc++.h>

typedef long long ll;

const ll MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,k;
    cin >> n >> k;
    vector<int> a(n);
    for(auto &x : a){
        cin >> x;
    }
    vector<ll> dp(1 << n,0);
    dp[0] = 1;
    for(int mask = 0;mask < (1 << n);mask++){
        int val = 0;
        int cnt = 0;
        for(int i = 0;i < n;i++){
            if(mask & (1 << i)){
                val ^= a[i];
                cnt++;
            }
        }
        if(val == k){
            for(int i = 0;i < n;i++){
                if(mask & (1 << i)){
                    dp[mask ^ (1 << i)] += dp[mask];
                    dp[mask ^ (1 << i)] %= MOD;
                }
            }
        }
    }
    cout << dp[(1 << n) - 1] << "\n";
}
