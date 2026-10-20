#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> D(N);
    for (int i = 0; i < N; ++i) {
        cin >> D[i];
    }
    
    // Add Takahashi's time gap which is 0
    D.push_back(0);
    
    int max_s = 0;
    
    // Calculate the minimum time gap for each pair
    for (int i = 0; i < D.size(); ++i) {
        for (int j = i + 1; j < D.size(); ++j) {
            int gap = abs(D[i] - D[j]);
            int min_gap = min(gap, 24 - gap);
            max_s = max(max_s, min_gap);
        }
    }
    
    cout << max_s << endl;
    
    return 0;
}
