#include <iostream>
#include <cmath>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int input;
    while (cin >> input && input != 0) {
        int max_cubic = 0;
        int max_tetrahedral = 0;
        int max_sum = 0;

        for (int i = 0; i * i * i <= input; ++i) {
            max_cubic = i * i * i;
            for (int j = 0; j * (j + 1) * (j + 2) / 6 <= input - max_cubic; ++j) {
                max_tetrahedral = j * (j + 1) * (j + 2) / 6;
                max_sum = max(max_sum, max_cubic + max_tetrahedral);
            }
        }

        cout << max_sum << '\n';
    }

    return 0;
}
