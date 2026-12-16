#include <iostream>
using namespace std;

long long L, n, i, st, dr, rez, A[200005], S[200005];

int main() {
    ios::sync_with_stdio(false);
    cin >> L >> n;
    for (i = 1; i <= n; i++) {
        cin >> A[i];
    }

    // Calculate prefix sums
    S[0] = 0;
    for (i = 1; i <= n; i++) {
        S[i] = S[i - 1] + A[i];
    }

    // Calculate max distance for both directions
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

    // Transform array to simulate walking in the opposite direction
    for (i = 1; i <= n; i++) {
        A[i] = L - A[i];
    }

    // Recalculate prefix sums for the transformed array
    S[0] = 0;
    for (i = 1; i <= n; i++) {
        S[i] = S[i - 1] + A[i];
    }

    // Calculate max distance for the transformed array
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
