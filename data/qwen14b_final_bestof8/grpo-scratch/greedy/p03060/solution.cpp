#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<int> V(N);
    vector<int> C(N);
    
    for (int i = 0; i < N; ++i) {
        cin >> V[i];
    }
    for (int i = 0; i < N; ++i) {
        cin >> C[i];
    }
    
    const int MAX_MASK = 1 << N;
    int max_diff = 0;
    
    for (int mask = 0; mask < MAX_MASK; ++mask) {
        int X = 0;
        int Y = 0;
        
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) {
                X += V[i];
                Y += C[i];
            }
        }
        
        max_diff = max(max_diff, X - Y);
    }
    
    cout << max_diff << endl;
    
    return 0;
}
