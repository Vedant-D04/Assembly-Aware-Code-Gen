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
    
    // Sort participants by height (ascending) and then by power (descending)
    sort(participants.begin(), participants.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
        return a.first < b.first || (a.first == b.first && a.second > b.second);
    });
    
    long long current_height = 0;
    int count = 0;
    
    for (const auto& [height, power] : participants) {
        if (current_height <= height) {
            current_height += power;
            ++count;
        }
    }
    
    cout << count << endl;
    
    return 0;
}
