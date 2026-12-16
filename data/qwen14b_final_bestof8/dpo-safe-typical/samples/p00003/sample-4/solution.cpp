#include <iostream>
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

        // Check the Pythagorean theorem: a^2 + b^2 == c^2
        // Since a <= b <= c, we only need to check a^2 + b^2 == c^2
        if (a * a + b * b == c * c) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }
    return 0;
}
