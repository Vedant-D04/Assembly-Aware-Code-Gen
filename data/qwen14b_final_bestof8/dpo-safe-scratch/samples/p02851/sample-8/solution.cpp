#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int maxn = 2e5 + 10;

ll n, k, a[maxn], s[maxn], ans;
map<ll, ll> mp;

int main(){
    scanf("%lld%lld", &n, &k);
    for(int i = 1; i <= n; ++i){
        scanf("%lld", &a[i]);
        s[i] = (s[i - 1] + a[i]) % k;
        if(s[i] == i % k) ans++;
        if(mp.count((s[i] - i % k + k) % k)) ans += mp[(s[i] - i % k + k) % k];
        mp[s[i]]++;
    }
    printf("%lld\n", ans);
}
