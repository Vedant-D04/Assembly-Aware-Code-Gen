#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Function to generate all possible orientations of a dice
vector<vector<int>> generate_orientations(const vector<int>& dice) {
    vector<vector<int>> orientations;
    vector<int> current = dice;
    
    // Generate all 24 possible rotations
    for (int i = 0; i < 4; ++i) {
        orientations.push_back(current);
        rotate(current.begin() + 1, current.begin() + 2, current.begin() + 6);
        orientations.push_back(current);
        reverse(current.begin() + 1, current.begin() + 6);
    }
    
    sort(current.begin(), current.end());
    rotate(current.begin(), find(current.begin(), current.end(), dice[0]), current.end());
    
    for (int i = 0; i < 4; ++i) {
        orientations.push_back(current);
        rotate(current.begin() + 1, current.begin() + 2, current.begin() + 6);
        orientations.push_back(current);
        reverse(current.begin() + 1, current.begin() + 6);
    }
    
    return orientations;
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
    
    vector<vector<vector<int>>> all_orientations(n);
    for (int i = 0; i < n; ++i) {
        all_orientations[i] = generate_orientations(dices[i]);
    }
    
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            bool different = true;
            for (const auto& orientation_i : all_orientations[i]) {
                if (find(all_orientations[j].begin(), all_orientations[j].end(), orientation_i) != all_orientations[j].end()) {
                    different = false;
                    break;
                }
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
