#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_set>

using namespace std;

// Function to normalize the dice by rotating it to the minimum possible configuration
vector<int> normalize_dice(const vector<int>& dice) {
    vector<int> sorted_dice = dice;
    sort(sorted_dice.begin(), sorted_dice.end());
    
    vector<int> min_config = dice;
    for (int i = 0; i < 6; ++i) {
        // Rotate the dice
        rotate(dice.begin(), dice.begin() + 1, dice.end());
        
        // Find the minimum configuration considering all rotations
        vector<int> current_config = dice;
        for (int j = 0; j < 3; ++j) {
            reverse(current_config.begin() + 1, current_config.begin() + 5);
            min_config = min(min_config, current_config);
        }
    }
    
    return min_config;
}

int main() {
    int n;
    cin >> n;
    vector<vector<int>> dices(n, vector<int>(6));
    
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < 6; ++j) {
            cin >> dices[i][j];
        }
    }
    
    unordered_set<string> unique_dices;
    
    for (const auto& dice : dices) {
        vector<int> normalized_dice = normalize_dice(dice);
        string key;
        for (int face : normalized_dice) {
            key += to_string(face) + ",";
        }
        if (unique_dices.find(key) != unique_dices.end()) {
            cout << "No" << endl;
            return 0;
        }
        unique_dices.insert(key);
    }
    
    cout << "Yes" << endl;
    return 0;
}
