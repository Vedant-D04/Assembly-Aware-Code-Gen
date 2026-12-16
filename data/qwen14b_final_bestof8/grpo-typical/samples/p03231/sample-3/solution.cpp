#include <iostream>
#include <string>
using namespace std;

long long gcd(long long a, long long b) {
    return b ? gcd(b, a % b) : a;
}

int main() {
    long long n, m;
    cin >> n >> m;
    string s, t;
    cin >> s >> t;

    long long l = n / gcd(n, m) * m;
    long long g = gcd(n, m);

    bool isGood = true;
    for (long long i = 0; i < g; ++i) {
        if (s[i * l / m] != t[i * l / n]) {
            isGood = false;
            break;
        }
    }

    if (isGood) {
        cout << l << '\n';
    } else {
        cout << -1 << '\n';
    }

    return 0;
}
