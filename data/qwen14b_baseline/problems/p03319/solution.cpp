#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, K;
    cin >> N >> K;
    
    vector<int> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    
    int operations = 0;
    for (int i = 0; i <= N - K; ++i) {
        int min_val = *min_element(A.begin() + i, A.begin() + i + K);
        fill(A.begin() + i, A.begin() + i + K, min_val);
        operations++;
    }
    
    // Check if the last segment needs an additional operation
    if (N % K != 0) {
        int min_val = *min_element(A.end() - (N % K), A.end());
        fill(A.end() - (N % K), A.end(), min_val);
        operations++;
    }
    
    cout << operations << endl;
    
    return 0;
}
