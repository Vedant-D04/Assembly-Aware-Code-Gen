#include <bits/stdc++.h>
#define rep(i,a,b) for(int i=a; i< (int)(b); ++i)
#define ALL(x) (x).begin(),(x).end()
#define rALL(x) (x).rbegin(),(x).rend()
typedef long double ld;
using ll=long long;
using namespace std;
const int mod=1e9+7;
const ll inf = 1LL << 60;
const ld pi = (acos(-1));

ll gcd(ll a, ll b) {
    while (b != 0) {
        ll t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main(){
    cin.tie(0);
    ios::sync_with_stdio(false);
    cout << fixed << setprecision(20);

    ll a, b; cin >> a >> b;
    ll g = gcd(a, b);
    ll count = 0;

    for (ll p = 2; p * p <= g; ++p) {
        if (g % p == 0) {
            ++count;
            while (g % p == 0) {
                g /= p;
            }
        }
    }

    if (g > 1) {
        ++count;
    }

    cout << count + 1 << '\n';
}
