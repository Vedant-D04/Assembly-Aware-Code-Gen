#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n;
    cin >> n;
    
    vector<vector<int>> dice(n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < 6; ++j) {
            cin >> dice[i][j];
        }
    }

    bool allDifferent = true;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (dice[i] == dice[j]) {
                allDifferent = false;
                break;
            }
        }
        if (!allDifferent) {
            break;
        }
    }

    cout << (allDifferent ? "Yes" : "No") << endl;

    return 0;
}
