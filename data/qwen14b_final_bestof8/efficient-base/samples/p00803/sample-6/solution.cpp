#include <iostream>
#include <cmath>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long max_value = 151200;
    long long max_cube_root = round(pow(max_value, 1.0 / 3.0));
    long long max_tetra_root = round((sqrt(24 * max_value + 1) - 1) / 6.0);

    long long cubes[max_cube_root + 1];
    long long tetras[max_tetra_root + 1];

    for (long long i = 0; i <= max_cube_root; ++i) {
        cubes[i] = i * i * i;
    }

    for (long long i = 0; i <= max_tetra_root; ++i) {
        tetras[i] = i * (i + 1) * (i + 2) / 6;
    }

    long long input;
    while (cin >> input && input != 0) {
        long long best_sum = 0;
        for (long long i = 0; i <= max_cube_root && cubes[i] <= input; ++i) {
            long long remaining = input - cubes[i];
            auto it = upper_bound(tetras, tetras + max_tetra_root + 1, remaining);
            if (it != tetras) {
                long long current_sum = cubes[i] + *(it - 1);
                if (current_sum > best_sum) {
                    best_sum = current_sum;
                }
            }
        }
        cout << best_sum << '\n';
    }

    return 0;
}
