#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    cin >> N;
    vector<int> h(N);
    for(auto &x : h) cin >> x;
    
    vector<ll> dp(1 << 2, 1);
    for(int i = 0; i < N - 1; ++i){
        vector<ll> ndp(1 << 2, 0);
        for(int j = 0; j < (1 << 2); ++j){
            for(int k = 0; k < (1 << 2); ++k){
                bool valid = true;
                for(int l = 0; l < 2 && valid; ++l){
                    if(j & (1 << l) && k & (1 << l)){
                        valid = false;
                    }
                    if(!(j & (1 << l)) && !(k & (1 << l))){
                        valid = false;
                    }
                }
                if(valid){
                    ndp[k] = (ndp[k] + dp[j]) % MOD;
                }
            }
        }
        dp = move(ndp);
    }
    
    ll result = 0;
    for(int i = 0; i < (1 << 2); ++i){
        result = (result + dp[i]) % MOD;
    }
    
    cout << result << '\n';
    
    return 0;
}
