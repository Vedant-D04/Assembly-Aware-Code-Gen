#include <iostream>
#include <algorithm>
using namespace std;

long long L, n, i, st, dr, rez, A[200005], S[200005], dist[200005];

int main() {
    ios::sync_with_stdio(false);
    cin >> L >> n;
    for (i = 1; i <= n; i++) {
        cin >> A[i];
    }
    
    // Precompute distances
    for (i = 1; i <= n; i++) {
        dist[i] = A[i + 1] - A[i];
        if (i == n) dist[i] += L;
    }

    // Calculate prefix sums
    for (i = 1; i <= n; i++) {
        S[i] = S[i - 1] + A[i];
    }

    // First pass (counter-clockwise)
    for (i = 1; i <= n; i++) {
        st = i - 1;
        dr = n - i;
        if (dr >= st) {
            dr = st;
        } else {
            st = dr + 1;
        }
        rez = max(rez, 2LL * (S[i - 1] - S[i - st - 1]) + 2LL * (dr * L - (S[i + dr] - S[i])) + L - A[i]);
    }

    // Reflect the coordinates and sort
    for (i = 1; i <= n; i++) {
        A[i] = L - A[i];
    }
    for (i = 1; i <= n / 2; i++) {
        swap(A[i], A[n - i + 1]);
    }

    // Recalculate prefix sums
    for (i = 1; i <= n; i++) {
        S[i] = S[i - 1] + A[i];
    }

    // Second pass (clockwise)
    for (i = 1; i <= n; i++) {
        st = i - 1;
        dr = n - i;
        if (dr >= st) {
            dr = st;
        } else {
            st = dr + 1;
        }
        rez = max(rez, 2LL * (S[i - 1] - S[i - st - 1]) + 2LL * (dr * L - (S[i + dr] - S[i])) + L - A[i]);
    }

    cout << rez << "\n";
    return 0;
}
