#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_set>

using namespace std;

bool areAllDicesDifferent(const vector<vector<int>>& dices) {
    unordered_set<string> uniqueDices;
    
    for (const auto& dice : dices) {
        // Sort the dice to normalize its orientation
        vector<int> sortedDice = dice;
        sort(sortedDice.begin(), sortedDice.end());
        
        // Convert sorted dice to string to store in the set
        string diceStr;
        for (int num : sortedDice) {
            diceStr += to_string(num) + ",";
        }
        
        // Check if this normalized dice configuration already exists
        if (uniqueDices.find(diceStr) != uniqueDices.end()) {
            return false; // Found a duplicate
        }
        
        // Insert the new unique dice configuration
        uniqueDices.insert(diceStr);
    }
    
    return true; // All dices are different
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
    
    if (areAllDicesDifferent(dices)) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    
    return 0;
}
