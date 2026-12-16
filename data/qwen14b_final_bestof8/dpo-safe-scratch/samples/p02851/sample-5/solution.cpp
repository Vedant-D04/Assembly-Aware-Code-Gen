#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    ll k;
    cin >> n >> k;
    vector<ll> a(n);
    for(auto &x:a){
        cin >> x;
    }
    vector<ll> prefix_sum(n+1,0);
    for(int i=1;i<=n;i++){
        prefix_sum[i] = prefix_sum[i-1] + a[i-1];
    }
    map<ll,ll> mp;
    ll ans = 0;
    for(int i=0;i<=n;i++){
        ll rem = (prefix_sum[i] - i)%k;
        if(rem<0)rem+=k;
        if(mp.find(rem)!=mp.end()){
            ans += mp[rem];
        }
        mp[rem]++;
    }
    cout << ans << "\n";
}
