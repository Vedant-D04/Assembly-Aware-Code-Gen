#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b;
    while (cin >> a >> b, a) {
        int s[1000000] = {};
        int c = 0, g = __gcd(a, b);
        a /= g, b /= g;
        while (!s[a]) {
            s[a] = (++c);
            a = ((a << 3) + (a << 1)) % b; // Replace division by 10 with shift and add
            if (a < 0) return 0;
        }
        if (a) c++;
        cout << s[a] - 1 << ' ' << c - s[a] << '\n';
    }
}
