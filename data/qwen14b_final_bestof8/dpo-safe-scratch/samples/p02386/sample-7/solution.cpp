#include <bits/stdc++.h>
using namespace std;

// Function to sort the faces of a die in a canonical form
void normalize(vector<int>& die) {
    vector<vector<int>> rotations = {
        {0, 1, 2, 3, 4, 5}, // Original
        {1, 5, 2, 4, 0, 3}, // Rotate 90 degrees
        {5, 3, 2, 0, 1, 4}, // Rotate 180 degrees
        {3, 4, 2, 0, 5, 1}, // Rotate 270 degrees
        {4, 0, 3, 1, 5, 2}, // Flip along the horizontal axis
        {0, 2, 3, 1, 4, 5}  // Flip along the vertical axis
    };
    
    vector<int> min_die = die;
    for (const auto& rotation : rotations) {
        vector<int> rotated_die(6);
        for (int i = 0; i < 6; ++i) {
            rotated_die[i] = die[rotation[i]];
        }
        if (rotated_die < min_die) {
            min_die = rotated_die;
        }
    }
    die = min_die;
}

int main() {
    int n;
    cin >> n;
    vector<vector<int>> dice(n, vector<int>(6));
    
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < 6; ++j) {
            cin >> dice[i][j];
        }
        normalize(dice[i]);
    }
    
    set<vector<int>> unique_dice(dice.begin(), dice.end());
    
    if (unique_dice.size() == n) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    
    return 0;
}
