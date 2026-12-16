#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Function to generate all possible orientations of a dice
vector<vector<int>> generate_orientations(const vector<int>& dice) {
    vector<vector<int>> orientations;
    vector<int> current = dice;
    
    // Generate all 24 possible orientations
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            orientations.push_back(current);
            rotate(current.begin() + 1, current.begin() + 5, current.end());
        }
        rotate(current.begin(), current.begin() + 1, current.end());
    }
    
    return orientations;
}

// Function to check if all dices are different
bool are_dices_different(const vector<vector<int>>& dices) {
    for (size_t i = 0; i < dices.size(); ++i) {
        for (size_t j = i + 1; j < dices.size(); ++j) {
            vector<vector<int>> ori_i = generate_orientations(dices[i]);
            vector<vector<int>> ori_j = generate_orientations(dices[j]);
            
            for (const auto& ori : ori_i) {
                if (find(ori_j.begin(), ori_j.end(), ori) != ori_j.end()) {
                    return false;
                }
            }
        }
    }
    return true;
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
    
    if (are_dices_different(dices)) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    
    return 0;
}
