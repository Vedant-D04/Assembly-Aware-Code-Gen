#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll k,a,b;
    cin >> k >> a >> b;

    ll ans = k;
    if(b > a + 1){
        ll t = k / (a + 1);
        ans += t * b - t * a;
        k %= (a + 1);
    }
    ans += k;

    cout << ans << "\n";

    return 0;
}
