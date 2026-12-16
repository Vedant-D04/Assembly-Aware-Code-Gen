#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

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
    
    sort(dices.begin(), dices.end());
    
    bool allDifferent = true;
    for (int i = 1; i < n; ++i) {
        if (dices[i] == dices[i-1]) {
            allDifferent = false;
            break;
        }
    }
    
    cout << (allDifferent ? "Yes" : "No") << endl;
    
    return 0;
}
