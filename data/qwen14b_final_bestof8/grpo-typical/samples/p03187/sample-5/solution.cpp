#include <iostream>
#include <algorithm>
using namespace std;

long long L, n, A[200005], S[200005];

int main() {
    ios::sync_with_stdio(false);
    cin >> L >> n;
    for (long long i = 0; i < n; ++i) {
        cin >> A[i];
    }
    for (long long i = 0; i < n; ++i) {
        S[i + 1] = S[i] + A[i];
    }

    long long rez = 0;
    for (long long i = 0; i < n; ++i) {
        long long st = i;
        long long dr = n - i - 1;
        if (dr >= st) {
            dr = st;
        } else {
            st = dr + 1;
        }
        long long dist = 2 * (S[i] - S[i - st]) + 2 * ((dr + 1) * L - (S[i + dr + 1] - S[i])) + L - A[i];
        rez = max(rez, dist);
    }

    for (long long i = 0; i < n; ++i) {
        A[i] = L - A[i];
    }
    reverse(A, A + n);

    for (long long i = 0; i < n; ++i) {
        S[i + 1] = S[i] + A[i];
    }

    for (long long i = 0; i < n; ++i) {
        long long st = i;
        long long dr = n - i - 1;
        if (dr >= st) {
            dr = st;
        } else {
            st = dr + 1;
        }
        long long dist = 2 * (S[i] - S[i - st]) + 2 * ((dr + 1) * L - (S[i + dr + 1] - S[i])) + L - A[i];
        rez = max(rez, dist);
    }

    cout << rez << "\n";
    return 0;
}
