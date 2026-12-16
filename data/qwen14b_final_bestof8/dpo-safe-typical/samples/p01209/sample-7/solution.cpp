#include <iostream>
#include <string>
#include <vector>
#include <cmath>
using namespace std;

typedef long long ll;

void factorize(vector<ll> &p, vector<int> &cnt, ll x) {
    p.clear(); cnt.clear();
    if(x <= 1) {
        p.push_back(1);
        cnt.push_back(1);
        return;
    }
    for(ll pp = 2; pp * pp <= x; ++pp) {
        if(x % pp == 0) {
            p.push_back(pp);
            cnt.push_back(0);
            while(x % pp == 0) {
                cnt.back()++;
                x /= pp;
            }
        }
    }
    if(x > 1) {
        p.push_back(x);
        cnt.push_back(1);
    }
}

int main() {
    int base;
    string a;
    while(cin >> base >> a, base) {
        ll m = 0;
        for(char c : a) {
            m *= base;
            m += c <= '9' ? c - '0' : c - 'A' + 10;
        }
        vector<ll> p;
        vector<int> cnt;
        factorize(p, cnt, base);
        vector<ll> pp(p.size());
        for(size_t i = 0; i < p.size(); ++i) {
            ll n = p[i];
            while(n <= m) {
                pp[i] += m / n;
                n *= p[i];
            }
        }
        ll ans = 1ull << 62;
        for(size_t i = 0; i < p.size(); ++i) {
            ans = min(ans, pp[i] / cnt[i]);
        }
        cout << ans << '\n';
    }
}
