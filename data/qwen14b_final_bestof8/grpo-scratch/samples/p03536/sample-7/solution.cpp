#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;

    vector<pair<int, int>> participants(N);
    for (int i = 0; i < N; ++i) {
        cin >> participants[i].first >> participants[i].second;
    }

    // Sort participants by their height in ascending order
    // If heights are equal, sort by power in descending order
    sort(participants.begin(), participants.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
        if (a.first == b.first) {
            return a.second > b.second;
        }
        return a.first < b.first;
    });

    long long current_height = 0;
    int count = 0;

    for (const auto& participant : participants) {
        if (current_height <= participant.first) {
            current_height += participant.second;
            ++count;
        }
    }

    cout << count << endl;

    return 0;
}
