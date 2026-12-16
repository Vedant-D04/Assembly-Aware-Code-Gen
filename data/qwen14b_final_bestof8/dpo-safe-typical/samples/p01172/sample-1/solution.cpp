#include <bits/stdc++.h>
using namespace std;

int main() {
    int x, y;
    while (cin >> x >> y && x != 0) {
        int remainders[1000] = {};
        int length = 0, pos = 0;
        
        // Normalize the fraction
        int g = __gcd(x, y);
        x /= g;
        y /= g;
        
        // Simulate long division until a repeating cycle is detected or the fraction terminates
        while (remainders[x] == 0 && x != 0) {
            remainders[x] = ++pos;
            x = (x * 10) % y;
        }
        
        // Output the position of the start of the repeating cycle and its length
        if (x == 0) {
            cout << pos << " 0\n";
        } else {
            cout << remainders[x] - 1 << " " << pos - remainders[x] + 1 << "\n";
        }
    }
    return 0;
}
