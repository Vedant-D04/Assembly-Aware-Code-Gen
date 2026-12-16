#include <bits/stdc++.h>
using namespace std;

struct Participant {
    int h;
    int p;
};

bool compare(Participant a, Participant b) {
    if (a.p == b.p)
        return a.h > b.h;
    return a.p > b.p;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;
    vector<Participant> participants(n);

    for (int i = 0; i < n; i++) {
        cin >> participants[i].h >> participants[i].p;
    }

    sort(participants.begin(), participants.end(), compare);

    long long zabutons = 0;
    int count = 0;

    for (int i = 0; i < n; i++) {
        if (participants[i].h <= zabutons) {
            zabutons += participants[i].p;
            count++;
        }
    }

    cout << count << endl;

    return 0;
}
