#include <iostream>
#include <algorithm>
#include <cstdio>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    while (N--) {
        int a, b, c;
        cin >> a >> b >> c;

        // Sort the sides to make the largest side always 'c'
        int max_side = max({a, b, c});
        if (max_side == a) swap(a, c);
        else if (max_side == b) swap(b, c);

        // Check the Pythagorean theorem
        if (a * a + b * b == c * c) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }

    return 0;
}
