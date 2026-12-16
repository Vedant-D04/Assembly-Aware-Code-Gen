#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

typedef long long ll;

struct Participant {
    ll height;
    ll power;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<Participant> participants(n);
    for (int i = 0; i < n; ++i) {
        cin >> participants[i].height >> participants[i].power;
    }

    // Sort participants based on height + power in descending order
    sort(participants.begin(), participants.end(), [](const Participant &a, const Participant &b) {
        return (a.height + a.power) > (b.height + b.power);
    });

    ll current_stack_height = 0;
    int count = 0;

    for (const auto &participant : participants) {
        if (current_stack_height <= participant.height) {
            current_stack_height += participant.power;
            ++count;
        }
    }

    cout << count << '\n';

    return 0;
}
