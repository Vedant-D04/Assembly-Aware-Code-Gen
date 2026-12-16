#include <bits/stdc++.h>
using namespace std;

template<class T> inline bool chmax(T& a, T b) { if (a < b) { a = b; return 1; } return 0; }
template<class T> inline bool chmin(T& a, T b) { if (a > b) { a = b; return 1; } return 0; }

#define rep(i,cc,n) for(int i=cc;i<n;++i)
#define lrep(i,cc,n) for(long long i=cc;i<n;++i)
#define sqrep(i,cc,n) for(long long i=cc;i*i<=n;++i)
#define rrep(i,cc,n) for(long i=cc;i>n;--i)
#define pii pair<int, int>
#define pll pair<long long, long long>

using ll = long long;

const vector<int> dx = {1, 0, -1, 0};
const vector<int> dy = {0, 1, 0, -1};
const ll inf = 1001001001;
const ll e9  = 1000000000;
const ll mod = 1000000007;

inline ll gcd(ll x, ll y) {
    while (y != 0) {
        ll temp = y;
        y = x % y;
        x = temp;
    }
    return x;
}

inline ll lcm(ll x, ll y) {
    return (x / gcd(x, y)) * y;
}

int main() {
    ll n, m;
    string s, t;
    cin >> n >> m >> s >> t;
    ll l = lcm(n, m);
    ll g = gcd(n, m);
    bool j = true;
    lrep(i, 0, g) {
        if (s[i * l / m] != t[i * l / n]) {
            j = false;
            break;
        }
    }
    if (j) cout << l << '\n';
    else cout << -1 << '\n';
}
