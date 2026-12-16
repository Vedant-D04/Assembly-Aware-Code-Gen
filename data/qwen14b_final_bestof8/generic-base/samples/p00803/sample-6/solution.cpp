#include <iostream>
#include <vector>

int main() {
    std::vector<int> cubes;
    std::vector<int> tetrahedrals;

    // Precompute all possible cubic numbers up to 151200
    for (int i = 0; ; ++i) {
        int cube = i * i * i;
        if (cube > 151200) break;
        cubes.push_back(cube);
    }

    // Precompute all possible tetrahedral numbers up to 151200
    for (int i = 0; ; ++i) {
        int tetrahedral = i * (i + 1) * (i + 2) / 6;
        if (tetrahedral > 151200) break;
        tetrahedrals.push_back(tetrahedral);
    }

    int n;
    while (std::cin >> n && n != 0) {
        int result = 0;
        for (auto cube : cubes) {
            auto it = std::upper_bound(tetrahedrals.begin(), tetrahedrals.end(), n - cube);
            if (it != tetrahedrals.begin()) {
                int tetrahedral = *(--it);
                int sum = cube + tetrahedral;
                if (sum > result) result = sum;
            }
        }
        std::cout << result << '\n';
    }

    return 0;
}
