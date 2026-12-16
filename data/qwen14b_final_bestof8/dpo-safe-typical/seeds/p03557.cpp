#include<bits/stdc++.h>
using namespace std;

int main() {
    int n, i, j;
    cin >> n;
    vector<int> A(n), B(n), C(n);
    long long ret = 0;
    for (i = 0; i < n; ++i) cin >> A[i];
    for (i = 0; i < n; ++i) cin >> B[i];
    for (i = 0; i < n; ++i) cin >> C[i];
    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    sort(C.begin(), C.end());

    for (i = 0; i < n; ++i) {
        auto pos1 = lower_bound(A.begin(), A.end(), B[i]);
        long long a_cnt = pos1 - A.begin();
        //printf("%d\n", a_cnt);
        auto pos2 = upper_bound(C.begin(), C.end(), B[i]);
        long long b_cnt = C.end() - pos2;
        //printf("%d\n", b_cnt);
        ret += a_cnt*b_cnt;
    }
    
    cout << ret << '\n';
    return 0;
}