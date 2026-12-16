#include <bits/stdc++.h>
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

    int a_idx = 0, c_idx = n - 1;
    for (i = 0; i < n; ++i) {
        while (a_idx < n && A[a_idx] >= B[i]) ++a_idx;
        while (c_idx >= 0 && C[c_idx] <= B[i]) --c_idx;
        if (a_idx < n && c_idx >= 0) ret += (c_idx - a_idx + 1);
    }

    cout << ret << '\n';
    return 0;
}
