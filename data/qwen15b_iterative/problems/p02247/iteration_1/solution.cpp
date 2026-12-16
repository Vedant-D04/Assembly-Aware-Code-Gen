#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::string T;
    std::string P;

    std::cin >> T >> P;

    std::vector<int> positions;

    for (size_t i = 0; i <= T.length() - P.length(); ++i) {
        if (std::equal(P.begin(), P.end(), T.begin() + i)) {
            positions.push_back(i);
        }
    }

    if (positions.empty()) {
        std::cout << "The output should be empty." << std::endl;
    } else {
        std::sort(positions.begin(), positions.end());
        for (const auto& pos : positions) {
            std::cout << pos << std::endl;
        }
    }

    return 0;
}
