#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> A(n), B(n), C(n);
    for (int i = 0; i < n; ++i) cin >> A[i];
    for (int i = 0; i < n; ++i) cin >> B[i];
    for (int i = 0; i < n; ++i) cin >> C[i];
    
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    sort(C.begin(), C.end());
    
    long long ret = 0;
    for (int i = 0; i < n; ++i) {
        int b = B[i];
        int a_cnt = 0;
        int c_cnt = 0;
        
        // Count valid A parts
        int j = 0;
        while (j < n && A[j] < b) {
            ++a_cnt;
            ++j;
        }
        
        // Count valid C parts
        j = n - 1;
        while (j >= 0 && C[j] > b) {
            ++c_cnt;
            --j;
        }
        
        ret += (long long)a_cnt * c_cnt;
    }
    
    cout << ret << '\n';
    return 0;
}
