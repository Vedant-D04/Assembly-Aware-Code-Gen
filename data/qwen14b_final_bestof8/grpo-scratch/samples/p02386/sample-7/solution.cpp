#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Function to generate all possible rotations of a die
vector<vector<int>> generateRotations(const vector<int>& die) {
    vector<vector<int>> rotations;
    vector<int> current = die;
    
    // Generate all 24 rotations
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 6; ++j) {
            rotations.push_back(current);
            rotate(current.begin() + 1, current.begin() + 2, current.end());
        }
        rotate(current.begin(), current.begin() + 1, current.end());
    }
    
    return rotations;
}

int main() {
    int n;
    cin >> n;
    
    vector<vector<int>> dice(n, vector<int>(6));
    
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < 6; ++j) {
            cin >> dice[i][j];
        }
    }
    
    // Store all unique rotations of each die
    vector<vector<vector<int>>> allRotations(n);
    for (int i = 0; i < n; ++i) {
        allRotations[i] = generateRotations(dice[i]);
    }
    
    // Check if all dice are different
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            bool different = true;
            for (const auto& rotation1 : allRotations[i]) {
                for (const auto& rotation2 : allRotations[j]) {
                    if (rotation1 == rotation2) {
                        different = false;
                        break;
                    }
                }
                if (!different) break;
            }
            if (!different) {
                cout << "No" << endl;
                return 0;
            }
        }
    }
    
    cout << "Yes" << endl;
    return 0;
}
