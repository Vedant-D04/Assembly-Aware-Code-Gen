#include <bits/stdc++.h>
using namespace std;

struct Participant {
    int height;
    int power;
};

bool compare(const Participant &a, const Participant &b) {
    return a.height * b.power < b.height * a.power;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<Participant> participants(N);
    for (int i = 0; i < N; ++i) {
        cin >> participants[i].height >> participants[i].power;
    }

    sort(participants.begin(), participants.end(), compare);

    long long current_height = 0;
    int count = 0;

    for (const auto &p : participants) {
        if (current_height <= p.height) {
            current_height += p.power;
            ++count;
        }
    }

    cout << count << '\n';

    return 0;
}
