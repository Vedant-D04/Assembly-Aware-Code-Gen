#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<pair<int, int>> participants(n);
    for (int i = 0; i < n; ++i) {
        cin >> participants[i].first >> participants[i].second;
    }

    // Sort participants by the sum of their height and power
    sort(participants.begin(), participants.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
        return a.first + a.second < b.first + b.second;
    });

    int max_participants = 0;
    int current_height = 0;

    for (const auto& participant : participants) {
        if (current_height <= participant.first) {
            current_height += participant.second;
            ++max_participants;
        }
    }

    cout << max_participants << '\n';

    return 0;
}
