#include <iostream>
#include <vector>
#include <algorithm>
#include <array>

int main() {
    int n;
    std::cin >> n;
    
    std::vector<std::array<int, 6>> dices(n);
    for (auto& dice : dices) {
        for (int i = 0; i < 6; ++i) {
            std::cin >> dice[i];
        }
        std::sort(dice.begin(), dice.end());
    }
    
    std::sort(dices.begin(), dices.end());
    
    for (int i = 1; i < n; ++i) {
        if (dices[i] == dices[i-1]) {
            std::cout << "No\n";
            return 0;
        }
    }
    
    std::cout << "Yes\n";
    return 0;
}
