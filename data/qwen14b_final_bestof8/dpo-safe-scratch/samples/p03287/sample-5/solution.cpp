#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    ll m;
    cin >> n >> m;

    vector<ll> a(n);
    for(int i=0;i<n;i++){
        cin >> a[i];
    }

    vector<ll> prefix(n+1,0);
    for(int i=0;i<n;i++){
        prefix[i+1] = prefix[i] + a[i];
    }

    unordered_map<ll,ll> cnt;
    cnt[0]++;
    ll ans = 0;

    for(int i=1;i<=n;i++){
        ll cur = prefix[i] % m;
        if(cnt.find(cur) != cnt.end()){
            ans += cnt[cur];
        }
        cnt[cur]++;
    }

    cout << ans << endl;

    return 0;
}
