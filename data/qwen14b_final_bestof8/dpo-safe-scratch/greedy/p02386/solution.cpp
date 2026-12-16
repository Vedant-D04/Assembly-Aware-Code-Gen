#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Function to normalize the dice by rotating it to the minimum possible configuration
vector<int> normalize_dice(const vector<int>& dice) {
    vector<int> normalized = dice;
    sort(normalized.begin(), normalized.end());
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
    
    // Normalize each dice
    for (auto& dice : dices) {
        dice = normalize_dice(dice);
    }
    
    // Check for uniqueness
    sort(dices.begin(), dices.end());
    bool all_unique = true;
    for (int i = 1; i < n; ++i) {
        if (dices[i] == dices[i - 1]) {
            all_unique = false;
            break;
        }
    }
    
    if (all_unique) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    
    return 0;
}
