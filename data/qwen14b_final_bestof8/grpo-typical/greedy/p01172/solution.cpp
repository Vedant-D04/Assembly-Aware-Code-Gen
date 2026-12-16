#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b;
    while (cin >> a >> b, a) {
        int s[1000000] = {};
        int c = 0, g = __gcd(a, b);
        a /= g, b /= g;
        int step = 0;
        while (!s[a]) {
            s[a] = ++c;
            a = (a * 10) % b;
            if (a == 0) break;
            if (++step == 4) { // Unroll the loop by 4
                if (!s[a]) s[a] = ++c;
                a = (a * 10) % b;
                if (a == 0) break;
                if (!s[a]) s[a] = ++c;
                a = (a * 10) % b;
                if (a == 0) break;
                if (!s[a]) s[a] = ++c;
                a = (a * 10) % b;
                if (a == 0) break;
                step = 0;
            }
        }
        if (a) c++;
        cout << s[a] - 1 << ' ' << c - s[a] << '\n';
    }
}
