#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, K;
    while (cin >> N >> K) {
        if (N == 0 && K == 0) break;
        
        vector<int> blood_in_fridge(K);
        for (int i = 0; i < K; ++i) {
            cin >> blood_in_fridge[i];
        }
        
        vector<vector<int>> vampire_needs(N, vector<int>(K));
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < K; ++j) {
                cin >> vampire_needs[i][j];
            }
        }
        
        vector<int> total_needed(K, 0);
        for (const auto& need : vampire_needs) {
            for (int j = 0; j < K; ++j) {
                total_needed[j] += need[j];
            }
        }
        
        bool can_prepare = true;
        for (int i = 0; i < K; ++i) {
            if (total_needed[i] > blood_in_fridge[i]) {
                can_prepare = false;
                break;
            }
        }
        
        cout << (can_prepare ? "Yes" : "No") << endl;
    }
    return 0;
}
