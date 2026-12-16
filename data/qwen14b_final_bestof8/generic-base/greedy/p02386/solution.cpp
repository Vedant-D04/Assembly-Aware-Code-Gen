#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n;
    std::cin >> n;
    std::vector<std::vector<int>> dices(n, std::vector<int>(6));
    
    for (auto& dice : dices) {
        for (int& face : dice) {
            std::cin >> face;
        }
        std::sort(dice.begin(), dice.end());
    }
    
    std::sort(dices.begin(), dices.end());
    
    for (int i = 1; i < n; ++i) {
        if (dices[i] == dices[i - 1]) {
            std::cout << "No\n";
            return 0;
        }
    }
    
    std::cout << "Yes\n";
    return 0;
}
