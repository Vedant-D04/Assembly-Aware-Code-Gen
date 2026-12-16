#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

bool areAllDifferent(const vector<vector<int>>& dice) {
    unordered_map<int, int> faceCount;
    
    for (const auto& die : dice) {
        for (int face : die) {
            faceCount[face]++;
            if (faceCount[face] > 1) {
                return false; // Duplicate face found
            }
        }
    }
    
    return true; // All faces are unique
}

int main() {
    int n;
    cin >> n;
    
    vector<vector<int>> dice(n);
    
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < 6; ++j) {
            cin >> dice[i][j];
        }
    }
    
    if (areAllDifferent(dice)) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    
    return 0;
}
