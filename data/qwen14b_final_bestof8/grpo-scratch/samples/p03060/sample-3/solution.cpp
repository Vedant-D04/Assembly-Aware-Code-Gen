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
    
    int max_value = 0;
    int total_items = 1 << N; // 2^N
    
    for (int mask = 0; mask < total_items; ++mask) {
        int X = 0;
        int Y = 0;
        
        for (int j = 0; j < N; ++j) {
            if (mask & (1 << j)) {
                X += V[j];
                Y += C[j];
            }
        }
        
        max_value = max(max_value, X - Y);
    }
    
    cout << max_value << endl;
    
    return 0;
}
