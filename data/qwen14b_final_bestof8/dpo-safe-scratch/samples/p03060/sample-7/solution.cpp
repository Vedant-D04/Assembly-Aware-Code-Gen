#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<int> V(N), C(N);
    for (int i = 0; i < N; ++i) {
        cin >> V[i];
    }
    for (int i = 0; i < N; ++i) {
        cin >> C[i];
    }
    
    const int MAX = 1 << N;
    int max_diff = -1000; // Initialize to a small number since all values are positive
    
    for (int mask = 0; mask < MAX; ++mask) {
        int X = 0, Y = 0;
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
