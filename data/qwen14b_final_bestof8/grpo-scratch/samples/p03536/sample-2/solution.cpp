#include <bits/stdc++.h>
using namespace std;

struct Participant {
    int height;
    int power;
};

bool compare(const Participant& p1, const Participant& p2) {
    if (p1.power == p2.power) {
        return p1.height < p2.height;
    }
    return p1.power > p2.power;
}

int main() {
    int N;
    cin >> N;
    vector<Participant> participants(N);
    
    for (int i = 0; i < N; ++i) {
        cin >> participants[i].height >> participants[i].power;
    }
    
    sort(participants.begin(), participants.end(), compare);
    
    long long current_height = 0;
    int count = 0;
    
    for (const auto& participant : participants) {
        if (current_height <= participant.height) {
            current_height += participant.power;
            ++count;
        }
    }
    
    cout << count << endl;
    
    return 0;
}
