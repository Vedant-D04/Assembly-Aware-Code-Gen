#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long L, n;
    cin >> L >> n;

    vector<long long> A(n);
    for (int i = 0; i < n; ++i) {
        cin >> A[i];
    }

    vector<long long> S(n + 1);
    for (int i = 0; i < n; ++i) {
        S[i + 1] = S[i] + A[i];
    }

    long long rez = 0;

    for (int i = 0; i < n; ++i) {
        int st = i;
        int dr = n - i - 1;
        if (dr >= st) {
            dr = st;
        } else {
            st = dr + 1;
        }
        rez = max(rez, 2LL * (S[i] - S[i - st]) + 2LL * (dr * L - (S[i + dr + 1] - S[i + 1])) + L - A[i]);
    }

    for (int i = 0; i < n; ++i) {
        A[i] = L - A[i];
    }
    reverse(A.begin(), A.end());

    for (int i = 0; i < n; ++i) {
        S[i + 1] = S[i] + A[i];
    }

    for (int i = 0; i < n; ++i) {
        int st = i;
        int dr = n - i - 1;
        if (dr >= st) {
            dr = st;
        } else {
            st = dr + 1;
        }
        rez = max(rez, 2LL * (S[i] - S[i - st]) + 2LL * (dr * L - (S[i + dr + 1] - S[i + 1])) + L - A[i]);
    }

    cout << rez << "\n";
    return 0;
}
