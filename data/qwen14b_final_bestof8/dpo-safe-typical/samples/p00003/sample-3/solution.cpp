#include <iostream>
using namespace std;

int main() {
    int N;
    cin >> N;
    int a, b, c;
    for (int i = 0; i < N; ++i) {
        cin >> a >> b >> c;
        // Ensure a <= b <= c to avoid redundant calculations
        if (a > b) swap(a, b);
        if (b > c) swap(b, c);
        if (a > b) swap(a, b);

        // Calculate squares once
        int a2 = a * a;
        int b2 = b * b;
        int c2 = c * c;

        // Check if it forms a right triangle
        if (a + b > c && a2 + b2 == c2) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }
    return 0;
}
