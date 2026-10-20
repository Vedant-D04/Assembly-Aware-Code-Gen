#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool areAllDifferent(const vector<vector<int>>& dices) {
    for (size_t i = 0; i < dices.size(); ++i) {
        for (size_t j = i + 1; j < dices.size(); ++j) {
            if (dices[i] == dices[j]) {
                return false;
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
        sort(dices[i].begin(), dices[i].end());
    }
    
    if (areAllDifferent(dices)) {
        cout << "Yes" << endl;
    } else {
        cout << "No" << endl;
    }
    
    return 0;
}
