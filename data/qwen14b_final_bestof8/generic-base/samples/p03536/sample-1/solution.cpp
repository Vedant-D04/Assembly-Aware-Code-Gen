#include <bits/stdc++.h>
using namespace std;

struct Participant {
    int height;
    int power;
};

bool cmp(const Participant &a, const Participant &b) {
    return a.height + a.power < b.height + b.power;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<Participant> participants(N);

    for (auto &p : participants) {
        cin >> p.height >> p.power;
    }

    sort(participants.begin(), participants.end(), cmp);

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
