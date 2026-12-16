#include <iostream>
#include <vector>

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
            int j = i + 1;
            while (j < N && p[j] == i + 1) {
                ++j;
            }
            
            // Perform the swap
            swap(p[i], p[j]);
            ++swaps;
        }
    }
    
    cout << swaps << endl;
    
    return 0;
}
