#include <bits/stdc++.h>
using namespace std;

struct Participant {
    int height;
    int power;
};

bool compare(Participant a, Participant b) {
    if (a.height == b.height) {
        return a.power > b.power;
    }
    return a.height < b.height;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;

    vector<Participant> participants(N);
    for (int i = 0; i < N; ++i) {
        cin >> participants[i].height >> participants[i].power;
    }

    sort(participants.begin(), participants.end(), compare);

    long long current_height = 0;
    int count = 0;

    for (int i = 0; i < N; ++i) {
        if (current_height <= participants[i].height) {
            current_height += participants[i].power;
            count++;
        }
    }

    cout << count << "\n";

    return 0;
}
