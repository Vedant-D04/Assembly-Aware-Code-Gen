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
    }

    for (auto &dice : dices) {
        sort(dice.begin(), dice.end());
    }

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (dices[i] == dices[j]) {
                cout << "No\n";
                return 0;
            }
        }
    }

    cout << "Yes\n";
    return 0;
}
