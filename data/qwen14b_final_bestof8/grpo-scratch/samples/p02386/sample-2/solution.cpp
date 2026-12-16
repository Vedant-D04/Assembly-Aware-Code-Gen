#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_set>

std::vector<int> normalize_dice(const std::vector<int>& dice) {
    std::vector<int> normalized = dice;
    std::sort(normalized.begin(), normalized.end());
    
    // Find the minimum value
    int min_value = normalized[0];
    
    // Rotate the dice so that the smallest face is at the front
    for (int i = 0; i < 6; ++i) {
        if (normalized[i] == min_value) {
            std::rotate(normalized.begin(), normalized.begin() + i, normalized.end());
            break;
        }
    }
    
    // Check all possible rotations of the dice
    std::vector<std::vector<int>> rotations;
    for (int i = 0; i < 4; ++i) {
        rotations.push_back(normalized);
        std::rotate(normalized.begin() + 1, normalized.begin() + 5, normalized.end());
    }
    
    // Find the lexicographically smallest rotation
    return *std::min_element(rotations.begin(), rotations.end());
}

int main() {
    int n;
    std::cin >> n;
    
    std::unordered_set<std::vector<int>> unique_dices;
    
    for (int i = 0; i < n; ++i) {
        std::vector<int> dice(6);
        for (int j = 0; j < 6; ++j) {
            std::cin >> dice[j];
        }
        
        auto normalized_dice = normalize_dice(dice);
        
        if (!unique_dices.insert(normalized_dice).second) {
            std::cout << "No\n";
            return 0;
        }
    }
    
    std::cout << "Yes\n";
    return 0;
}
