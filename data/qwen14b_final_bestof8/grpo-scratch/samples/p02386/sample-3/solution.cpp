#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_set>

std::vector<int> normalize_dice(const std::vector<int>& dice) {
    std::vector<int> normalized = dice;
    std::sort(normalized.begin(), normalized.end());
    return normalized;
}

int main() {
    int n;
    std::cin >> n;
    
    std::unordered_set<std::string> unique_dices;
    
    for (int i = 0; i < n; ++i) {
        std::vector<int> dice(6);
        for (int j = 0; j < 6; ++j) {
            std::cin >> dice[j];
        }
        
        // Normalize the dice by sorting its faces
        std::vector<int> normalized = normalize_dice(dice);
        
        // Convert the normalized dice to a string representation
        std::string dice_str;
        for (int face : normalized) {
            dice_str += std::to_string(face) + " ";
        }
        
        // Check if this normalized dice configuration is already seen
        if (unique_dices.find(dice_str) != unique_dices.end()) {
            std::cout << "No" << std::endl;
            return 0;
        }
        
        // Add the new normalized dice configuration to the set
        unique_dices.insert(dice_str);
    }
    
    std::cout << "Yes" << std::endl;
    return 0;
}
