#include <iostream>
#include <cmath>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long max_value = 151200;
    int cube_root = cbrt(max_value);
    int tetra_root = cbrt(max_value * 6);

    bool cubes[1 + cube_root];
    bool tetras[1 + tetra_root];

    for (int i = 0; i <= cube_root; ++i) {
        cubes[i] = false;
    }
    for (int i = 0; i <= tetra_root; ++i) {
        tetras[i] = false;
    }

    for (int i = 0; i <= cube_root; ++i) {
        cubes[i] = true;
    }
    for (int i = 0; i <= tetra_root; ++i) {
        tetras[i] = true;
    }

    long long sum;
    int n, m;

    while (cin >> n && n != 0) {
        for (int i = 0; i <= cube_root; ++i) {
            sum = static_cast<long long>(i) * i * i;
            if (sum > n) break;
            for (int j = 0; j <= tetra_root; ++j) {
                sum = static_cast<long long>(i) * i * i + (static_cast<long long>(j) * (j + 1) * (j + 2)) / 6;
                if (sum > n) break;
                cubes[i] = true;
                tetras[j] = true;
            }
        }

        for (int i = cube_root; i >= 0; --i) {
            if (cubes[i]) {
                n -= i * i * i;
                break;
            }
        }
        for (int j = tetra_root; j >= 0; --j) {
            if (tetras[j]) {
                n -= (static_cast<long long>(j) * (j + 1) * (j + 2)) / 6;
                break;
            }
        }

        cout << n << '\n';
    }

    return 0;
}
