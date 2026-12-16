#include <iostream>
#include <string>
#include <vector>
#include <cmath>
using namespace std;

typedef long long ll;

ll convert_to_base10(const string& s, int base) {
    ll num = 0;
    for (char c : s) {
        if (c >= '0' && c <= '9') num = num * base + (c - '0');
        else num = num * base + (c - 'A' + 10);
    }
    return num;
}

ll count_factors(ll n, ll p) {
    ll count = 0;
    while (n >= p) {
        count += n / p;
        n /= p;
    }
    return count;
}

int main() {
    int base;
    string a;
    while (cin >> base >> a, base) {
        ll m = convert_to_base10(a, base);

        ll ans = LLONG_MAX;
        for (ll p = 2; p <= base; ++p) {
            ans = min(ans, count_factors(m, p));
        }
        cout << ans << '\n';
    }
}
