#include <iostream>
#include <string>
#include <vector>
#include <cmath>
using namespace std;

typedef long long ll;

inline void factorize(vector<ll> &p, vector<ll> &cnt, ll x) {
    p.clear(); cnt.clear();
    if (x <= 1) {
        p.push_back(1);
        cnt.push_back(1);
        return;
    }

    ll lim = (ll)sqrt(x);
    for (ll pp = 2; pp <= lim; ++pp) {
        if (x % pp == 0) {
            p.push_back(pp);
            cnt.push_back(0);
            while (x % pp == 0) {
                cnt.back()++;
                x /= pp;
            }
        }
    }
    if (x > 1) {
        p.push_back(x);
        cnt.push_back(1);
    }
}

int main() {
    int base;
    string a;
    while (cin >> base >> a, base) {
        unsigned long long m = 0;
        for (char ch : a) {
            m *= base;
            m += (ch <= '9') ? ch - '0' : ch - 'A' + 10;
        }

        vector<ll> p, cnt;
        factorize(p, cnt, m);

        vector<ll> pp(p.size(), 0);
        for (size_t i = 0; i < p.size(); ++i) {
            ll n = p[i];
            for (ll k = 1; n <= m; k *= p[i]) {
                pp[i] += m / n;
                n *= p[i];
            }
        }

        ll ans = 1ull << 62;
        for (size_t i = 0; i < p.size(); ++i) {
            ans = min(ans, pp[i] / cnt[i]);
        }
        cout << ans << '\n';
    }
}
