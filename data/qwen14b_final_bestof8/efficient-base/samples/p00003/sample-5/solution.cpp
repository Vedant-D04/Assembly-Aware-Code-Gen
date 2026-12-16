#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    while (N--) {
        int a, b, c;
        cin >> a >> b >> c;

        // Sort the sides to ensure a <= b <= c
        int x = min({a, b, c});
        int z = max({a, b, c});
        int y = a + b + c - x - z;

        // Check the Pythagorean theorem
        if (x * x + y * y == z * z) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }

    return 0;
}
