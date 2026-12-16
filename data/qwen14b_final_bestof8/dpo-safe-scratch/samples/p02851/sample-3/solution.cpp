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
    for(auto &x : a){
        cin >> x;
    }
    
    ll sum = 0;
    vector<ll> cnt(k, 0);
    cnt[0] = 1;
    ll ans = 0;
    for(int i = 0; i < n; i++){
        sum += a[i];
        sum %= k;
        if(sum < 0){
            sum += k;
        }
        ans += cnt[sum];
        cnt[sum]++;
    }
    cout << ans;
}
