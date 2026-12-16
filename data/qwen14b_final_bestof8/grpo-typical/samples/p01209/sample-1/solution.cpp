#include <iostream>
#include <string>
#include <vector>
#include <cmath>
using namespace std;

typedef long long ll;

void factorize(vector<ll> &p, vector<ll> &cnt, ll x) {
    p.clear(); cnt.clear();
    if(x <= 1) {
        p.push_back(1);
        cnt.push_back(1);
        return;
    }

    ll lim = (ll)sqrt(x);
    ll pp = 2;
    while(true) {
        if(x <= 1) break;
        if(pp > lim) {
            p.push_back(x);
            cnt.push_back(1);
            break;
        }
        if(x % pp == 0) {
            p.push_back(pp);
            cnt.push_back(0);
            while(x % pp == 0) {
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
    vector<ll> p, cnt, pp;
    
    while(cin >> base >> a, base) {
        unsigned long long m = 0;
        for(char ch : a) {
            m *= base;
            if(ch <= '9') m += ch - '0';
            else m += ch - 'A' + 10;
        }

        factorize(p, cnt, base);

        if(pp.size() < p.size()) pp.resize(p.size());

        for(size_t i = 0; i < p.size(); ++i) {
            ll n = p[i];
            pp[i] = 0;
            while(n <= m) {
                pp[i] += m / n;
                n *= p[i];
            }
        }

        ll ans = 1ull << 62;
        for(size_t i = 0; i < p.size(); ++i) ans = min(ans, pp[i] / cnt[i]);
        cout << ans << '\n';
    }
}
