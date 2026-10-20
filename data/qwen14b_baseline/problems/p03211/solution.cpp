#include <iostream>
#include <string>
#include <cmath>
#include <limits>

int main() {
    std::string S;
    std::cin >> S;

    int min_diff = std::numeric_limits<int>::max();
    const int target = 753;

    for (size_t i = 0; i <= S.length() - 3; ++i) {
        int X = std::stoi(S.substr(i, 3));
        int diff = std::abs(X - target);
        if (diff < min_diff) {
            min_diff = diff;
        }
    }

    std::cout << min_diff << std::endl;
    return 0;
}
