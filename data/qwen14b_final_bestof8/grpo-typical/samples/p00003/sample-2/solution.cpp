#include <iostream>
#include <iomanip>
using namespace std;

int main() {
    int N;
    cin >> N;
    int a, b, c;
    for (int i = 0; i < N; ++i) {
        cin >> a >> b >> c;
        // Ensure a <= b <= c
        if (a > b) swap(a, b);
        if (b > c) swap(b, c);
        if (a > b) swap(a, b);

        // Check triangle inequality
        if (a + b <= c) {
            cout << "NO\n";
            continue;
        }

        // Check Pythagorean theorem using bit shifts for squaring
        int a2 = a * a;
        int b2 = b * b;
        int c2 = c * c;

        if (a2 + b2 == c2) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }
    return 0;
}
