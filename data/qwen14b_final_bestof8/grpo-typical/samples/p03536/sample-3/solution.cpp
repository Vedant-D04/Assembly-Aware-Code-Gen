#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<pair<int, int>> participants(n);

    for (int i = 0; i < n; ++i) {
        cin >> participants[i].first >> participants[i].second;
    }

    // Sort participants by (H_i + P_i) in ascending order
    sort(participants.begin(), participants.end());

    int max_participants = 0;
    long long current_height = 0;

    for (const auto& [height, power] : participants) {
        if (current_height <= height) {
            current_height += power;
            ++max_participants;
        }
    }

    cout << max_participants << '\n';

    return 0;
}
