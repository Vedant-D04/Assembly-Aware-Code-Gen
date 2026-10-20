#include <iostream>
#include <vector>
#include <bitset>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<vector<pair<int, int>>> testimonies(N);
    
    for (int i = 0; i < N; ++i) {
        int A;
        cin >> A;
        testimonies[i].resize(A);
        for (int j = 0; j < A; ++j) {
            cin >> testimonies[i][j].first >> testimonies[i][j].second;
        }
    }
    
    int maxHonest = 0;
    
    // Try all possible subsets of people being honest
    for (int mask = 0; mask < (1 << N); ++mask) {
        bool consistent = true;
        for (int i = 0; i < N; ++i) {
            if ((mask & (1 << i)) == 0) continue; // Skip if person i is not honest
            for (const auto& [x, y] : testimonies[i]) {
                if (((mask & (1 << (x - 1))) != 0) != y) {
                    consistent = false;
                    break;
                }
            }
            if (!consistent) break;
        }
        if (consistent) {
            maxHonest = max(maxHonest, __builtin_popcount(mask));
        }
    }
    
    cout << maxHonest << endl;
    
    return 0;
}
