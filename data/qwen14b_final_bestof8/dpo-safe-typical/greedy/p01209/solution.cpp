#include <iostream>
#include <string>
#include <cmath>
using namespace std;

typedef long long ll;

void factorize(ll x, ll p[], ll cnt[]) {
    if (x <= 1) {
        p[0] = 1;
        cnt[0] = 1;
        return;
    }

    ll lim = (ll)sqrt(x);
    ll pp = 2;
    int idx = 0;
    while (true) {
        if (x <= 1) break;
        if (pp > lim) {
            p[idx] = x;
            cnt[idx] = 1;
            break;
        }
        if (x % pp == 0) {
            p[idx] = pp;
            cnt[idx] = 0;
            while (x % pp == 0) {
                cnt[idx]++;
                x /= pp;
            }
            idx++;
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

        ll p[100], cnt[100];
        factorize(base, p, cnt);

        ll pp[100] = {0};
        for (int i = 0; p[i] != 0; ++i) {
            ll n = p[i];
            while (n <= m) {
                pp[i] += m / n;
                n *= p[i];
            }
        }

        ll ans = 1LL << 62;
        for (int i = 0; p[i] != 0; ++i) ans = min(ans, pp[i] / cnt[i]);
        cout << ans << '\n';
    }
}
