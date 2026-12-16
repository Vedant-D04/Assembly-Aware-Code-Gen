#include <iostream>
#include <string>
#include <vector>
#include <cmath>
using namespace std;

typedef unsigned long long ull;

void factorize(vector<ull> &p, vector<ull> &cnt, ull x) {
    p.clear(); cnt.clear();
    if(x <= 1) {
        p.push_back(1);
        cnt.push_back(1);
        return;
    }

    ull lim = (ull)sqrt(x);
    ull pp = 2;
    while (true) {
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
                cnt[cnt.size()-1]++;
                x /= pp;
            }
        }
        pp++;
    }
}

int main() {
    int base;
    string a;
    while(cin >> base >> a, base) {
        ull m = 0;
        for(char c : a) {
            m *= base;
            if(c <= '9') m += c - '0';
            else m += c - 'A' + 10;
        }

        vector<ull> p, cnt;
        factorize(p, cnt, base);

        vector<ull> pp(p.size(), 0);
        for(size_t i = 0; i < p.size(); ++i) {
            ull n = p[i];
            while(n <= m) {
                pp[i] += m / n;
                n *= p[i];
            }
        }

        ull ans = ULLONG_MAX;
        for(size_t i = 0; i < p.size(); ++i) ans = min(ans, pp[i] / cnt[i]);
        cout << ans << '\n';
    }
}
