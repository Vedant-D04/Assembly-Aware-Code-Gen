#include <iostream>
#include <vector>

int main() {
    std::vector<int> inputs;
    int n;
    while (std::cin >> n && n != 0) {
        inputs.push_back(n);
    }

    const int max_input = 151200;
    std::vector<int> cubes;
    std::vector<int> tetrahedrals;

    for (int i = 0; i * i * i <= max_input; ++i) {
        cubes.push_back(i * i * i);
    }

    for (int i = 0; i * (i + 1) * (i + 2) / 6 <= max_input; ++i) {
        tetrahedrals.push_back(i * (i + 1) * (i + 2) / 6);
    }

    for (int num : inputs) {
        int result = 0;
        for (int cube : cubes) {
            if (cube > num) break;
            for (int tetrahedral : tetrahedrals) {
                if (cube + tetrahedral > num) break;
                result = std::max(result, cube + tetrahedral);
            }
        }
        std::cout << result << '\n';
    }

    return 0;
}
