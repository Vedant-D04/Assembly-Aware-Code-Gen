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

    vector<vector<int>> dice(n, vector<int>(6));
    for (auto &d : dice) {
        for (auto &face : d) {
            cin >> face;
        }
        sort(d.begin(), d.end());
    }

    unordered_set<string> seen;
    for (const auto &d : dice) {
        string key;
        for (int face : d) {
            key += char(face + '0');
        }
        if (seen.find(key) != seen.end()) {
            cout << "No\n";
            return 0;
        }
        seen.insert(key);
    }

    cout << "Yes\n";
    return 0;
}
