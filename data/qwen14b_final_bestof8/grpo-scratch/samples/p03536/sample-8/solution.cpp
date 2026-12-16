#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    cin >> N;
    vector<pair<int, int>> participants(N);
    for (int i = 0; i < N; ++i) {
        cin >> participants[i].first >> participants[i].second;
    }

    // Sort participants based on their height in ascending order
    sort(participants.begin(), participants.end());

    long long zabuton_count = 0;
    int result = 0;

    for (const auto& participant : participants) {
        int height = participant.first;
        int power = participant.second;
        if (zabuton_count <= height) {
            zabuton_count += power;
            ++result;
        }
    }

    cout << result << endl;
    return 0;
}
