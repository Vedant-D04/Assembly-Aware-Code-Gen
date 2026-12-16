#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<int> A(N), B(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i] >> B[i];
    }
    
    // Sort both arrays in ascending order
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    
    int diff_count = 0;
    for (int i = 0; i < N; ++i) {
        if (A[i] != B[i]) {
            ++diff_count;
        }
    }
    
    cout << diff_count << endl;
    
    return 0;
}
