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

    // Calculate maximum distance for counter-clockwise walks
    for (i = 1; i <= n; i++) {
        st = i - 1;
        dr = n - i;
        if (dr >= st) {
            dr = st;
        } else {
            st = dr + 1;
        }
        rez = max(rez, 2 * (S[i - 1] - S[i - st - 1]) + 2 * (dr * L - (S[i + dr] - S[i])) + L - A[i]);
    }

    // Prepare for clockwise walks
    for (i = 1; i <= n; i++) {
        A[i] = L - A[i];
    }
    for (i = 1; i <= n / 2; i++) {
        swap(A[i], A[n - i + 1]);
    }

    // Calculate prefix sums for reversed array
    S[0] = 0;
    for (i = 1; i <= n; i++) {
        S[i] = S[i - 1] + A[i];
    }

    // Calculate maximum distance for clockwise walks
    for (i = 1; i <= n; i++) {
        st = i - 1;
        dr = n - i;
        if (dr >= st) {
            dr = st;
        } else {
            st = dr + 1;
        }
        rez = max(rez, 2 * (S[i - 1] - S[i - st - 1]) + 2 * (dr * L - (S[i + dr] - S[i])) + L - A[i]);
    }

    cout << rez << "\n";
    return 0;
}
