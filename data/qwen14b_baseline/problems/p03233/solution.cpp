#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<int> A(N);
    vector<int> B(N);
    
    for(int i = 0; i < N; ++i) {
        cin >> A[i] >> B[i];
    }
    
    // Sort A and B arrays
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    
    // The minimum total weight of the cycle is the sum of the smallest N-1 elements of A and the smallest element of B
    long long min_weight = 0;
    for(int i = 0; i < N - 1; ++i) {
        min_weight += A[i];
    }
    min_weight += B[0];
    
    cout << min_weight << endl;
    
    return 0;
}
