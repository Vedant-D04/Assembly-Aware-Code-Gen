#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<pair<int, int>> intervals(N);
    for (int i = 0; i < N; ++i) {
        cin >> intervals[i].first >> intervals[i].second;
    }
    
    vector<int> result(M, 0);
    
    for (int d = 1; d <= M; ++d) {
        vector<bool> available(M + 1, false);
        for (const auto& interval : intervals) {
            int start = (interval.first + d - 1) / d * d;
            for (int s = start; s <= interval.second; s += d) {
                available[s] = true;
            }
        }
        for (int s = 0; s <= M; s += d) {
            if (available[s]) {
                ++result[d - 1];
            }
        }
    }
    
    for (int i = 0; i < M; ++i) {
        cout << result[i] << "\n";
    }
    
    return 0;
}
