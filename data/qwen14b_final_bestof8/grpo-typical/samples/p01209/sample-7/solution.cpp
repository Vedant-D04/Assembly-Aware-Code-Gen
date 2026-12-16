#include <iostream>
#include <string>
#include <vector>
#include <cmath>
using namespace std;

typedef long long ll;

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
        ll x = base;
        while (true) {
            if (x <= 1) break;
            ll pp = 2;
            bool found = false;
            while (pp * pp <= x) {
                if (x % pp == 0) {
                    p.push_back(pp);
                    cnt.push_back(0);
                    while (x % pp == 0) {
                        cnt.back()++;
                        x /= pp;
                    }
                    found = true;
                    break;
                }
                pp++;
            }
            if (!found) {
                p.push_back(x);
                cnt.push_back(1);
                break;
            }
        }

        vector<ll> pp(p.size(), 0);
        for (int i = 0; i < p.size(); ++i) {
            ll n = p[i];
            while (n <= m) {
                pp[i] += m / n;
                n *= p[i];
            }
        }

        ll ans = 1LL << 62;
        for (int i = 0; i < p.size(); ++i) {
            ans = min(ans, pp[i] / cnt[i]);
        }
        cout << ans << '\n';
    }
}
