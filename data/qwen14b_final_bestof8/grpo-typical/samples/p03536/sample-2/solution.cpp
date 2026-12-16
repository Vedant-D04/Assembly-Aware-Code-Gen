#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

#define int long long

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<pair<int, int>> participants(n);
    for (int i = 0; i < n; ++i) {
        cin >> participants[i].first >> participants[i].second;
    }

    // Sort participants by (height + power) in ascending order
    sort(participants.begin(), participants.end());

    int max_participants = 0;
    int current_height = 0;

    for (const auto& [height, power] : participants) {
        if (current_height <= height) {
            ++max_participants;
            current_height += power;
        }
    }

    cout << max_participants << '\n';

    return 0;
}
