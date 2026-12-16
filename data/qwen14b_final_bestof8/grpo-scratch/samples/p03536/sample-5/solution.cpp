#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<pair<int, int>> participants(N);
    for (int i = 0; i < N; ++i) {
        cin >> participants[i].first >> participants[i].second;
    }
    
    // Sort participants by height in ascending order
    sort(participants.begin(), participants.end());
    
    long long current_height = 0;
    int count = 0;
    
    for (const auto& participant : participants) {
        if (current_height <= participant.first) {
            current_height += participant.second;
            count++;
        }
    }
    
    cout << count << endl;
    
    return 0;
}
