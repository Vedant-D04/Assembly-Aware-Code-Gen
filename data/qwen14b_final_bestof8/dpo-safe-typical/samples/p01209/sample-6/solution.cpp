#include <iostream>
#include <string>
#include <vector>
#include <cmath>
using namespace std;

typedef long long ll;

void factorize(vector<ll> &p, vector<ll> &cnt, ll x) {
    p.clear(); cnt.clear();
    if (x <= 1) {
        p.push_back(1);
        cnt.push_back(1);
        return;
    }

    ll lim = (ll)sqrt(x);
    ll pp = 2;
    while (true) {
        if (x <= 1) break;
        if (pp > lim) {
            p.push_back(x);
            cnt.push_back(1);
            break;
        }
        if (x % pp == 0) {
            p.push_back(pp);
            cnt.push_back(0);
            ll k = x;
            while (k % pp == 0) {
                cnt.back()++;
                k /= pp;
            }
        }
        pp++;
    }
}

int main() {
    int base;
    string a;
    while (cin >> base >> a, base) {
        unsigned long long m = 0;
        for (int i = 0; i < a.length(); ++i) {
            m *= base;
            if (a[i] <= '9') m += a[i] - '0';
            else m += a[i] - 'A' + 10;
        }

        vector<ll> p, cnt;
        factorize(p, cnt, m);

        vector<ll> pp(p.size(), 0);
        for (int i = 0; i < p.size(); ++i) {
            ll n = p[i];
            while (n <= m) {
                pp[i] += m / n;
                n *= p[i];
            }
        }

        ll ans = 1ll << 62;
        for (int i = 0; i < p.size(); ++i) ans = min(ans, pp[i] / cnt[i]);
        cout << ans << '\n';
    }
}
