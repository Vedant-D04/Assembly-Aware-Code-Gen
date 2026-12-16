#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

long long gcd(long long a, long long b) {
    return b == 0 ? a : gcd(b, a % b);
}

int main() {
    long long n, m;
    cin >> n >> m;
    string s, t;
    cin >> s >> t;

    long long lcm = (n / gcd(n, m)) * m;
    long long g = gcd(n, m);

    bool is_good = true;
    for (long long i = 0; i < g; ++i) {
        if (s[i * lcm / m] != t[i * lcm / n]) {
            is_good = false;
            break;
        }
    }

    if (is_good) {
        cout << lcm << '\n';
    } else {
        cout << -1 << '\n';
    }

    return 0;
}
