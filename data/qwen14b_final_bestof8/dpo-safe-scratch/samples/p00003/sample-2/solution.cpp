#include <bits/stdc++.h>
using namespace std;

bool isRightTriangle(int a, int b, int c) {
    // Sort the sides to ensure c is the largest
    int sides[3] = {a, b, c};
    sort(sides, sides + 3);
    // Check the Pythagorean theorem: a^2 + b^2 = c^2
    return (sides[0] * sides[0] + sides[1] * sides[1] == sides[2] * sides[2]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;

    while (N--) {
        int a, b, c;
        cin >> a >> b >> c;
        if (isRightTriangle(a, b, c)) {
            cout << "YES\n";
        } else {
            cout << "NO\n";
        }
    }

    return 0;
}
