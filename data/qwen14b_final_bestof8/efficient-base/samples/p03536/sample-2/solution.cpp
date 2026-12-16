#include <bits/stdc++.h>
using namespace std;

struct Participant {
    int H;
    int P;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<Participant> participants(N);
    for (int i = 0; i < N; ++i) {
        cin >> participants[i].H >> participants[i].P;
    }

    sort(participants.begin(), participants.end(), [](const Participant &a, const Participant &b) {
        return a.H < b.H || (a.H == b.H && a.P > b.P);
    });

    long long current_height = 0;
    int result = 0;

    for (const auto &p : participants) {
        if (current_height <= p.H) {
            current_height += p.P;
            ++result;
        }
    }

    cout << result << '\n';
    return 0;
}
