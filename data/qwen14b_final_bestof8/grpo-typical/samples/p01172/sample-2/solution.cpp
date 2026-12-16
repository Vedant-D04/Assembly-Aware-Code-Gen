#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b;
    while (cin >> a >> b, a) {
        int s[1000001] = {}; // Array to track remainders
        int c = 0; // Counter for digits
        int g = __gcd(a, b); // Calculate GCD
        a /= g, b /= g; // Simplify fraction

        // Find the start of the recurring part
        while (!s[a]) {
            s[a] = ++c;
            a = (a * 10) % b;
        }

        // Output the result
        int start = s[a] - 1;
        int length = c - s[a];
        cout << start << ' ' << length << '\n';
    }
}
