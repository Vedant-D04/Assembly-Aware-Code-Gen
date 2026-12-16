#include <iostream>
#include <string>
#include <vector>
#include <cmath>
using namespace std;

typedef long long ll;

void factorize(vector<ll>& p, vector<ll>& cnt, ll x) {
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
            while (x % pp == 0) {
                cnt.back()++;
                x /= pp;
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
        for (char c : a) {
            m *= base;
            if (c <= '9') m += c - '0';
            else m += c - 'A' + 10;
        }

        vector<ll> p, cnt;
        factorize(p, cnt, base);

        vector<ll> pp(p.size(), 0);
        for (size_t i = 0; i < p.size(); ++i) {
            ll n = p[i];
            while (n <= m) {
                pp[i] += m / n;
                n *= p[i];
            }
        }

        ll ans = 1LL << 62;
        for (size_t i = 0; i < p.size(); ++i) {
            if (cnt[i] != 0) {
                ans = min(ans, pp[i] / cnt[i]);
            }
        }
        cout << ans << '\n';
    }
}
