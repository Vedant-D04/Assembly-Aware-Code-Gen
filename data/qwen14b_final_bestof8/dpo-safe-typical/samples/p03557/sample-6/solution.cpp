#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> A(n), B(n), C(n);
    for (int i = 0; i < n; ++i) cin >> A[i];
    for (int i = 0; i < n; ++i) cin >> B[i];
    for (int i = 0; i < n; ++i) cin >> C[i];

    sort(begin(A), end(A));
    sort(begin(B), end(B));
    sort(begin(C), end(C));

    long long ret = 0;
    for (int i = 0; i < n; ++i) {
        auto it1 = lower_bound(begin(A), end(A), B[i]);
        long long a_cnt = it1 - begin(A);
        auto it2 = upper_bound(begin(C), end(C), B[i]);
        long long b_cnt = end(C) - it2;
        ret += a_cnt * b_cnt;
    }

    cout << ret << '\n';
    return 0;
}
