#include <iostream>
#include <cmath>

int main() {
    int max_fuel = 151200;
    int max_cube_root = std::cbrt(max_fuel);
    int max_tetra_root = std::sqrt(3 * max_fuel);

    int cubes[max_cube_root + 1];
    int tetras[max_tetra_root + 1];

    for (int i = 0; i <= max_cube_root; ++i) {
        cubes[i] = i * i * i;
    }

    for (int i = 0; i <= max_tetra_root; ++i) {
        tetras[i] = i * (i + 1) * (i + 2) / 6;
    }

    int input;
    while (std::cin >> input && input != 0) {
        int result = 0;
        for (int i = max_cube_root; i >= 0; --i) {
            if (cubes[i] > input) continue;
            int remaining = input - cubes[i];
            for (int j = max_tetra_root; j >= 0; --j) {
                if (tetras[j] > remaining) continue;
                result = input;
                break;
            }
            if (result == input) break;
        }
        std::cout << result << '\n';
    }

    return 0;
}
