#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<int>> dices(n, vector<int>(6));
    for (auto &dice : dices) {
        for (auto &face : dice) {
            cin >> face;
        }
        sort(dice.begin(), dice.end());
    }

    sort(dices.begin(), dices.end());

    bool allDifferent = true;
    for (int i = 1; i < n; ++i) {
        if (dices[i] == dices[i - 1]) {
            allDifferent = false;
            break;
        }
    }

    cout << (allDifferent ? "Yes" : "No") << '\n';

    return 0;
}
