#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b;
    while(cin >> a >> b, a) {
        int c = 0, r = 0;
        int g = __gcd(a, b);
        a /= g;
        b /= g;
        while (r != a) {
            ++c;
            r = (r * 10 + a) % b;
        }
        int start = c;
        if (r == 0) {
            start = 0;
        } else {
            r = 0;
            c = 0;
            while (r != a) {
                ++c;
                r = (r * 10 + a) % b;
            }
        }
        cout << start << " " << c << "\n";
    }
}
