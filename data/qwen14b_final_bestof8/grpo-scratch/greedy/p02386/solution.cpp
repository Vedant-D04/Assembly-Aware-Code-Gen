#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Function to normalize the dice by rotating it to the minimum possible configuration
vector<int> normalize(const vector<int>& dice) {
    vector<int> normalized = dice;
    sort(normalized.begin(), normalized.end());
    
    // Try all 24 possible rotations and choose the lexicographically smallest one
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 3; ++j) {
            vector<int> rotated = {normalized[0], normalized[1], normalized[2], normalized[3], normalized[4], normalized[5]};
            for (int k = 0; k < j; ++k) {
                rotate(rotated.begin() + 1, rotated.begin() + 2, rotated.begin() + 3);
            }
            for (int k = 0; k < i; ++k) {
                rotate(rotated.begin(), rotated.begin() + 1, rotated.begin() + 4);
            }
            normalized = min(normalized, rotated);
        }
        rotate(normalized.begin() + 1, normalized.begin() + 2, normalized.begin() + 3);
    }
    return normalized;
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
    
    vector<vector<int>> normalized_dices;
    for (const auto& dice : dices) {
        normalized_dices.push_back(normalize(dice));
    }
    
    sort(normalized_dices.begin(), normalized_dices.end());
    
    bool all_different = true;
    for (int i = 1; i < n; ++i) {
        if (normalized_dices[i] == normalized_dices[i - 1]) {
            all_different = false;
            break;
        }
    }
    
    cout << (all_different ? "Yes" : "No") << endl;
    
    return 0;
}
