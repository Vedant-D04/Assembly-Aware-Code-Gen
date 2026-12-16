#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<int> A(N), B(N), C(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    for (int i = 0; i < N; ++i) {
        cin >> B[i];
    }
    for (int i = 0; i < N; ++i) {
        cin >> C[i];
    }
    
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    sort(C.begin(), C.end());
    
    long long count = 0;
    for (int i = 0; i < N; ++i) {
        int upper = A[i];
        auto it_middle = lower_bound(B.begin(), B.end(), upper + 1);
        if (it_middle == B.end()) continue;
        
        int middle_index = it_middle - B.begin();
        auto it_lower = lower_bound(C.begin(), C.end(), B[middle_index] + 1);
        if (it_lower == C.end()) continue;
        
        int lower_index = it_lower - C.begin();
        count += (N - lower_index) * (N - middle_index);
    }
    
    cout << count << endl;
    
    return 0;
}
