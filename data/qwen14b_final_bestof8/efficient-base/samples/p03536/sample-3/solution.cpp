#include <bits/stdc++.h>
using namespace std;

struct Participant {
    int h;
    int p;
};

bool compare(Participant a, Participant b) {
    if (a.p == b.p)
        return a.h < b.h;
    return a.p > b.p;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<Participant> participants(N);
    for (int i = 0; i < N; ++i) {
        cin >> participants[i].h >> participants[i].p;
    }

    sort(participants.begin(), participants.end(), compare);

    long long current_height = 0;
    int count = 0;

    for (int i = 0; i < N; ++i) {
        if (current_height <= participants[i].h) {
            current_height += participants[i].p;
            ++count;
        }
    }

    cout << count << '\n';

    return 0;
}
