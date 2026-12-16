#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<int> p(N);
    for (int i = 0; i < N; ++i) {
        cin >> p[i];
    }
    
    int swaps = 0;
    for (int i = 0; i < N - 1; ++i) {
        if (p[i] != i + 1) {
            // Find the next element that should be at position i
            auto it = upper_bound(p.begin() + i + 1, p.end(), i + 1);
            
            // Perform the swap
            swap(*it, p[i]);
            ++swaps;
        }
    }
    
    cout << swaps << endl;
    
    return 0;
}
