#include <bits/stdc++.h>
using namespace std;

struct Participant {
    int height;
    int power;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<Participant> participants(N);
    for (int i = 0; i < N; ++i) {
        cin >> participants[i].height >> participants[i].power;
    }

    // Sort participants by height in ascending order, by power in descending order if heights are equal
    sort(participants.begin(), participants.end(), [](const Participant &a, const Participant &b) {
        if (a.height == b.height) {
            return a.power > b.power;
        }
        return a.height < b.height;
    });

    long long current_height = 0;
    int successful_participants = 0;

    for (const auto &participant : participants) {
        if (current_height <= participant.height) {
            current_height += participant.power;
            ++successful_participants;
        }
    }

    cout << successful_participants << '\n';

    return 0;
}
