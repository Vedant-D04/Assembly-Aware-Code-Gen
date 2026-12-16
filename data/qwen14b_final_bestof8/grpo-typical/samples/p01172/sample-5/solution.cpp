#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b;
    while (cin >> a >> b && a) {
        int seen[1000000] = {};
        int pos = 0;
        int repeat_start = -1;
        int repeat_length = 0;
        
        // Normalize the fraction
        int gcd = __gcd(a, b);
        a /= gcd;
        b /= gcd;

        while (a != 0 && seen[a] == 0) {
            seen[a] = ++pos;
            a = (a * 10) % b;
            if (seen[a] != 0) {
                repeat_start = seen[a] - 1;
                repeat_length = pos - repeat_start;
            }
        }

        if (repeat_start == -1) {
            repeat_length = 0;
        }

        cout << repeat_start << ' ' << repeat_length << '\n';
    }
}
