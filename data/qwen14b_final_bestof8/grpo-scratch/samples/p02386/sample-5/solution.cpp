#include <iostream>
#include <vector>
#include <algorithm>

bool areAllDicesDifferent(const std::vector<std::vector<int>>& dices) {
    for (size_t i = 0; i < dices.size(); ++i) {
        for (size_t j = i + 1; j < dices.size(); ++j) {
            if (dices[i] == dices[j]) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    int n;
    std::cin >> n;
    std::vector<std::vector<int>> dices(n, std::vector<int>(6));
    
    for (auto& dice : dices) {
        for (auto& face : dice) {
            std::cin >> face;
        }
        std::sort(dice.begin(), dice.end());
    }
    
    if (areAllDicesDifferent(dices)) {
        std::cout << "Yes" << std::endl;
    } else {
        std::cout << "No" << std::endl;
    }
    
    return 0;
}
