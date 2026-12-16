#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    ll c,k;
    cin >> n >> c >> k;
    vector<ll> t(n);
    for(auto &x:t)cin >> x;
    sort(t.begin(),t.end());
    ll ans = 1;
    ll mx = t[0] + k;
    ll cc = 1;
    for(int i=1;i<n;++i){
        if(t[i] > mx || cc == c){
            ++ans;
            cc = 1;
            mx = t[i] + k;
        }else{
            ++cc;
        }
    }
    cout << ans << "\n";
}
