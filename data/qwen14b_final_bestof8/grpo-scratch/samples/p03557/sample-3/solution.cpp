#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> A(N), B(N), C(N);
    for(int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    for(int i = 0; i < N; ++i) {
        cin >> B[i];
    }
    for(int i = 0; i < N; ++i) {
        cin >> C[i];
    }
    
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    sort(C.begin(), C.end());
    
    long long ans = 0;
    int j = 0, k = 0;
    
    for(int i = 0; i < N; ++i) {
        while(j < N && B[j] <= A[i]) {
            ++j;
        }
        while(k < N && C[k] <= B[i]) {
            ++k;
        }
        if(j < N && k < N) {
            ans += (long long)(N - k);
        }
    }
    
    cout << ans << endl;
    
    return 0;
}
