#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Participant {
    long long H;
    long long P;
};

bool compareParticipants(const Participant& p1, const Participant& p2) {
    if (p1.H == p2.H) {
        return p1.P > p2.P; // Descending order of power if heights are the same
    }
    return p1.H < p2.H; // Ascending order of height
}

int main() {
    int N;
    cin >> N;
    
    vector<Participant> participants(N);
    for (int i = 0; i < N; ++i) {
        cin >> participants[i].H >> participants[i].P;
    }
    
    // Sort participants based on the custom comparator
    sort(participants.begin(), participants.end(), compareParticipants);
    
    long long stackHeight = 0;
    int count = 0;
    
    for (const auto& participant : participants) {
        if (stackHeight <= participant.H) {
            stackHeight += participant.P;
            ++count;
        }
    }
    
    cout << count << endl;
    
    return 0;
}
