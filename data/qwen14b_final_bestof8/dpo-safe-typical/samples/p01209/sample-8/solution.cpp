#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

typedef long long ll;

// Efficient prime factorization
void factorize(vector<int> &p, vector<int> &cnt, int base) {
    p.clear(); cnt.clear();
    if (base <= 1) return;

    // Check for smallest primes first
    for (int i = 2; i * i <= base; ++i) {
        if (base % i == 0) {
            p.push_back(i);
            cnt.push_back(0);
            while (base % i == 0) {
                cnt.back()++;
                base /= i;
            }
        }
    }
    if (base > 1) {
        p.push_back(base);
        cnt.push_back(1);
    }
}

// Convert string in base N to integer
unsigned long long str_to_int(const string &a, int base) {
    unsigned long long m = 0;
    for (char c : a) {
        m *= base;
        if (c <= '9') m += c - '0';
        else m += c - 'A' + 10;
    }
    return m;
}

// Count the maximum power of each prime factor in M!
vector<ll> count_powers(const vector<int> &p, unsigned long long m) {
    vector<ll> pp(p.size(), 0);
    for (size_t i = 0; i < p.size(); ++i) {
        ll n = p[i];
        while (n <= m) {
            pp[i] += m / n;
            n *= p[i];
        }
    }
    return pp;
}

int main() {
    int base;
    string a;
    while (cin >> base >> a, base) {
        unsigned long long m = str_to_int(a, base);

        vector<int> p, cnt;
        factorize(p, cnt, base);

        vector<ll> pp = count_powers(p, m);

        ll ans = 1ll << 62;
        for (size_t i = 0; i < p.size(); ++i) {
            ans = min(ans, pp[i] / cnt[i]);
        }
        cout << ans << '\n';
    }
}
