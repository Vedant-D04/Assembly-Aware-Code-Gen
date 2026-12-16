#include <iostream>
#include <cmath>

int main() {
    long long max_val = 151200;
    long long cubes[54];
    long long tetrahedrons[96];

    for (int i = 0; i < 54; ++i) {
        cubes[i] = i * i * i;
    }

    for (int i = 0; i < 96; ++i) {
        tetrahedrons[i] = i * (i + 1) * (i + 2) / 6;
    }

    long long input;
    while (std::cin >> input && input != 0) {
        long long result = 0;
        for (int i = 53; i >= 0; --i) {
            if (cubes[i] > input) continue;
            for (int j = 95; j >= 0; --j) {
                if (tetrahedrons[j] > input - cubes[i]) continue;
                result = std::max(result, cubes[i] + tetrahedrons[j]);
                break;
            }
            if (result == input) break;
        }
        std::cout << result << '\n';
    }
    return 0;
}
