#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b;
    while (cin >> a >> b, a) {
        int s[1000000] = {};
        int c = 0;
        
        // Simplified GCD calculation using Euclidean algorithm
        while (b != 0) {
            int temp = a % b;
            a = b;
            b = temp;
        }
        
        a /= a; // Set a to 1 if GCD is not 1
        b /= a;
        
        while (!s[a]) {
            s[a] = ++c;
            a = (a * 10) % b;
        }
        
        if (a) c++;
        cout << s[a] - 1 << ' ' << c - s[a] << '\n';
    }
}
