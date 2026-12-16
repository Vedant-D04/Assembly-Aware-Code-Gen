#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<int> A(N), B(N), C(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i] >> B[i] >> C[i];
    }
    
    // Sort the arrays to make it easier to find combinations
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    sort(C.begin(), C.end());
    
    long long ans = 0;
    
    // Iterate through all possible combinations of upper, middle, and lower parts
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            if (B[j] <= A[i]) continue;
            for (int k = j + 1; k < N; ++k) {
                if (C[k] <= B[j]) continue;
                ans += 1;
            }
        }
    }
    
    cout << ans << endl;
    
    return 0;
}
