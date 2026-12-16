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
    
    // Sort participants by H_i, and by P_i in descending order if H_i is the same
    sort(participants.begin(), participants.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
        if (a.first == b.first) {
            return a.second > b.second;
        }
        return a.first < b.first;
    });
    
    long long stack_size = 0;
    int count = 0;
    
    for (const auto& [H, P] : participants) {
        if (stack_size <= H) {
            stack_size += P;
            ++count;
        }
    }
    
    cout << count << endl;
    
    return 0;
}
