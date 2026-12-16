#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Participant {
    int H;
    int P;
};

bool compare(const Participant& a, const Participant& b) {
    return a.H < b.H || (a.H == b.H && a.P > b.P);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<Participant> participants(N);
    for (int i = 0; i < N; ++i) {
        cin >> participants[i].H >> participants[i].P;
    }

    sort(participants.begin(), participants.end(), compare);

    long long current_height = 0;
    int count = 0;

    for (const auto& participant : participants) {
        if (current_height <= participant.H) {
            current_height += participant.P;
            ++count;
        }
    }

    cout << count << endl;

    return 0;
}
