#include <iostream>
#include <vector>

int main() {
    std::vector<int> inputs;
    int num;
    while (std::cin >> num && num != 0) {
        inputs.push_back(num);
    }

    const int max_val = 151200;
    std::vector<int> cubes(max_val + 1, 0);
    std::vector<int> tetrahedrals(max_val + 1, 0);

    for (int i = 0; i * i * i <= max_val; ++i) {
        cubes[i * i * i] = 1;
    }

    for (int i = 0; i * (i + 1) * (i + 2) / 6 <= max_val; ++i) {
        tetrahedrals[i * (i + 1) * (i + 2) / 6] = 1;
    }

    std::vector<int> dp(max_val + 1, 0);
    for (int i = 1; i <= max_val; ++i) {
        for (int j = 0; j <= i; ++j) {
            if (cubes[j] && tetrahedrals[i - j]) {
                dp[i] = i;
                break;
            }
        }
    }

    for (int input : inputs) {
        std::cout << dp[input] << '\n';
    }

    return 0;
}
