#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Participant {
    int height;
    int power;
};

bool compare(const Participant &a, const Participant &b) {
    return a.power > b.power || (a.power == b.power && a.height < b.height);
}

int main() {
    int N;
    cin >> N;
    vector<Participant> participants(N);

    for (int i = 0; i < N; ++i) {
        cin >> participants[i].height >> participants[i].power;
    }

    // Sort participants based on the custom comparator
    sort(participants.begin(), participants.end(), compare);

    long long current_height = 0;
    int count = 0;

    for (const auto &participant : participants) {
        if (current_height <= participant.height) {
            current_height += participant.power;
            count++;
        }
    }

    cout << count << endl;

    return 0;
}
