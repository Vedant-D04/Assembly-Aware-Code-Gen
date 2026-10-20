#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canCollectAllTreasures(int n, vector<pair<int, int>>& islands) {
    // Sort islands based on the maximum amount they can take
    sort(islands.begin(), islands.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
        return a.second < b.second;
    });

    int totalTreasures = 0;
    for (int i = 0; i < n; ++i) {
        totalTreasures += islands[i].first;
        if (totalTreasures > islands[i].second) {
            return false;
        }
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n != 0) {
        vector<pair<int, int>> islands(n);
        for (int i = 0; i < n; ++i) {
            cin >> islands[i].first >> islands[i].second;
        }
        if (canCollectAllTreasures(n, islands)) {
            cout << "Yes\n";
        } else {
            cout << "No\n";
        }
    }

    return 0;
}
