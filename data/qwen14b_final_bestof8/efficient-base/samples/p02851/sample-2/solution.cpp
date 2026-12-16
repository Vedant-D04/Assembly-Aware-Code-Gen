#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    ll k;
    cin >> n >> k;

    vector<ll> a(n);
    for(auto &x: a){
        cin >> x;
        x %= k;
    }

    ll sum = 0;
    map<ll, ll> freq;
    freq[0] = 1;
    ll ans = 0;

    for(int i=0; i<n; ++i){
        sum += a[i];
        sum %= k;
        if(freq.find((sum - i - 1 + k) % k) != freq.end()){
            ans += freq[(sum - i - 1 + k) % k];
        }
        freq[sum]++;
    }

    cout << ans << '\n';

    return 0;
}
