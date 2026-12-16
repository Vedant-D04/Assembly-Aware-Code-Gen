#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> A(n), B(n), C(n);
    long long ret = 0;

    for (int i = 0; i < n; ++i) cin >> A[i];
    for (int i = 0; i < n; ++i) cin >> B[i];
    for (int i = 0; i < n; ++i) cin >> C[i];

    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    sort(C.begin(), C.end());

    for (int i = 0; i < n; ++i) {
        auto pos1 = lower_bound(A.begin(), A.end(), B[i]);
        long long a_cnt = distance(A.begin(), pos1);
        auto pos2 = upper_bound(C.begin(), C.end(), B[i]);
        long long b_cnt = distance(pos2, C.end());
        ret += a_cnt * b_cnt;
    }

    cout << ret << '\n';
    return 0;
}
