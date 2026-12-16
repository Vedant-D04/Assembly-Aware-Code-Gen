#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    unordered_set<vector<int>> unique_dices;

    for (int i = 0; i < n; ++i) {
        vector<int> dice(6);
        for (int &face : dice) {
            cin >> face;
        }
        sort(dice.begin(), dice.end());
        if (!unique_dices.insert(dice).second) {
            cout << "No\n";
            return 0;
        }
    }

    cout << "Yes\n";
    return 0;
}
