#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_set>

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

    unordered_set<string> unique_dices;
    for (const auto &dice : dices) {
        string key;
        for (int face : dice) {
            key += to_string(face) + ",";
        }
        if (!unique_dices.insert(key).second) {
            cout << "No\n";
            return 0;
        }
    }

    cout << "Yes\n";
    return 0;
}
