#include <iostream>
#include <cmath>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n > 0) {
        int max_cubic = cbrt(n);
        int max_tetrahedral = cbrt(n * 6 / 3);

        int result = 0;
        for (int i = 0; i <= max_cubic; ++i) {
            int cubic = i * i * i;
            int remaining = n - cubic;
            int j = 0;
            while (j <= max_tetrahedral && j * (j + 1) * (j + 2) / 6 <= remaining) {
                ++j;
            }
            --j;
            int tetrahedral = j * (j + 1) * (j + 2) / 6;
            result = max(result, cubic + tetrahedral);
        }

        cout << result << '\n';
    }

    return 0;
}
