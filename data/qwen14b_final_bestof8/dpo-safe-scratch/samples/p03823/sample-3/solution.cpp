#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    ll n, a, b;
    cin >> n >> a >> b;
    vector<ll> s(n);
    for(int i=0;i<n;++i) cin >> s[i];
    ll ans = 0;
    for(int i=0;i<(1<<n);++i){
        vector<ll> x, y;
        for(int j=0;j<n;++j){
            if((i>>j)&1){
                x.push_back(s[j]);
            }
            else{
                y.push_back(s[j]);
            }
        }
        bool valid = true;
        if(!x.empty()){
            for(int j=1;j<x.size();++j){
                if(x[j] - x[j-1] < a){
                    valid = false;
                    break;
                }
            }
        }
        if(!y.empty()){
            for(int j=1;j<y.size();++j){
                if(y[j] - y[j-1] < b){
                    valid = false;
                    break;
                }
            }
        }
        if(valid){
            ans = (ans + 1) % MOD;
        }
    }
    cout << ans;
}
