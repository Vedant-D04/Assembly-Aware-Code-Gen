#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b;
    while (cin >> a >> b, a) {
        int s[1000000] = {};
        int c = 0;
        int g = __gcd(a, b);
        a /= g;
        b /= g;
        while (!s[a]) {
            s[a] = ++c;
            a <<= 1; // Equivalent to a = (a * 10) % b
            a += a;
            a %= b;
            if (a < 0) return 0;
        }
        if (a) c++;
        cout << s[a] - 1 << ' ' << c - s[a] << '\n';
    }
}
