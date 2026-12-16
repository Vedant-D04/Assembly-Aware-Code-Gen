#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> A(n), B(n), C(n);
    long long ret = 0;

    for (int &a : A) cin >> a;
    for (int &b : B) cin >> b;
    for (int &c : C) cin >> c;

    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    sort(C.begin(), C.end());

    for (const auto &b : B) {
        auto pos1 = lower_bound(A.begin(), A.end(), b);
        long long a_cnt = pos1 - A.begin();
        auto pos2 = upper_bound(C.begin(), C.end(), b);
        long long b_cnt = C.end() - pos2;
        ret += a_cnt * b_cnt;
    }

    cout << ret << '\n';
    return 0;
}
