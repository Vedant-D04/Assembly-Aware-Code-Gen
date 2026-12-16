#include <iostream>
#include <cmath>
using namespace std;

inline int max_cubic(int x) {
    return (int)cbrt(x);
}

inline int max_tetrahedral(int x) {
    return (int)((sqrt(24 * x + 1) - 1) / 6);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n > 0) {
        int result = 0;
        for (int i = max_cubic(n); i >= 0; --i) {
            int cubic = i * i * i;
            int remaining = n - cubic;
            int j = max_tetrahedral(remaining);
            int tetrahedral = j * (j + 1) * (j + 2) / 6;
            result = max(result, cubic + tetrahedral);
            if (result == n) break;
        }
        cout << result << '\n';
    }
    return 0;
}
