#include <iostream>
#include <vector>
#include <algorithm>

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

    // Sort participants by height ascending, and by power descending if heights are equal
    sort(participants.begin(), participants.end(), [](const Participant &a, const Participant &b) {
        if (a.height == b.height) {
            return a.power > b.power;
        }
        return a.height < b.height;
    });

    long long stack_height = 0;
    int success_count = 0;

    for (const auto &participant : participants) {
        if (stack_height <= participant.height) {
            stack_height += participant.power;
            ++success_count;
        }
    }

    cout << success_count << '\n';

    return 0;
}
