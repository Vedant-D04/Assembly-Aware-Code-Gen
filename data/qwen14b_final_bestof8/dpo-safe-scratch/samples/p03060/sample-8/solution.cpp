#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> V(N);
    vector<int> C(N);
    
    for(int i = 0; i < N; ++i) {
        cin >> V[i];
    }
    for(int i = 0; i < N; ++i) {
        cin >> C[i];
    }
    
    int maxDiff = 0;
    // Iterate over all possible subsets of gems
    for(int mask = 0; mask < (1 << N); ++mask) {
        int X = 0, Y = 0;
        for(int i = 0; i < N; ++i) {
            if(mask & (1 << i)) {
                X += V[i];
                Y += C[i];
            }
        }
        maxDiff = max(maxDiff, X - Y);
    }
    
    cout << maxDiff << endl;
    
    return 0;
}
