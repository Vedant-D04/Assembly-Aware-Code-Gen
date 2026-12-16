#include <iostream>
#include <cmath>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n > 0) {
        int max_cubic = 0;
        int max_tetrahedral = 0;
        int result = 0;

        // Find the largest cubic number <= n
        for (int i = 0; i * i * i <= n; ++i) {
            max_cubic = i * i * i;
        }

        // Find the largest tetrahedral number <= n
        for (int i = 0; i * (i + 1) * (i + 2) / 6 <= n; ++i) {
            max_tetrahedral = i * (i + 1) * (i + 2) / 6;
        }

        // Check if we can use both cubic and tetrahedral numbers
        for (int i = 0; i * i * i <= n; ++i) {
            int cubic = i * i * i;
            int remaining = n - cubic;
            for (int j = 0; j * (j + 1) * (j + 2) / 6 <= remaining; ++j) {
                int tetrahedral = j * (j + 1) * (j + 2) / 6;
                result = max(result, cubic + tetrahedral);
            }
        }

        cout << result << '\n';
    }

    return 0;
}
