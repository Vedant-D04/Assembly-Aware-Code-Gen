#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    ll H, W, N;
    cin >> H >> W >> N;
    
    vector<pair<ll, ll>> painted(N);
    for(auto &p : painted){
        cin >> p.first >> p.second;
    }
    
    sort(painted.begin(), painted.end());
    
    vector<ll> ans(10, 0);
    
    for(ll i = 0; i < H-2; ++i){
        for(ll j = 0; j < W-2; ++j){
            ll cnt = 0;
            for(const auto &p : painted){
                if(p.first >= i+1 && p.first <= i+3 && p.second >= j+1 && p.second <= j+3){
                    ++cnt;
                }
            }
            ++ans[cnt];
        }
    }
    
    for(const auto &a : ans){
        cout << a << "\n";
    }
    
    return 0;
}
