#include <bits/stdc++.h>
using namespace std;

struct Participant {
    int height;
    int power;
};

bool compareParticipants(const Participant &a, const Participant &b) {
    return a.height < b.height;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;

    vector<Participant> participants(n);
    for (int i = 0; i < n; ++i) {
        cin >> participants[i].height >> participants[i].power;
    }

    sort(participants.begin(), participants.end(), compareParticipants);

    long long currentHeight = 0;
    int count = 0;

    for (const auto &participant : participants) {
        if (currentHeight <= participant.height) {
            currentHeight += participant.power;
            ++count;
        }
    }

    cout << count << "\n";

    return 0;
}
