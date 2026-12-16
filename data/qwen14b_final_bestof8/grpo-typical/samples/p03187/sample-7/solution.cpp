#include <iostream>
using namespace std;

long long L, n, i, st, dr, rez, A[200005], S[200005];

int main() {
    ios::sync_with_stdio(false);
    cin >> L >> n;
    for (i = 0; i < n; ++i) {
        cin >> A[i];
    }
    
    // Calculate prefix sums
    S[0] = 0;
    for (i = 0; i < n; ++i) {
        S[i + 1] = S[i] + A[i];
    }
    
    // First pass (counter-clockwise)
    for (i = 0; i < n; ++i) {
        st = i - 1;
        dr = n - i - 1;
        if (dr >= st) {
            dr = st;
        } else {
            st = dr + 1;
        }
        rez = max(rez, 2LL * (S[i] - S[i - st - 1]) + 2LL * (dr * L - (S[i + dr + 1] - S[i + 1])) + L - A[i]);
    }
    
    // Reverse the array and recalculate distances (clockwise)
    for (i = 0; i < n / 2; ++i) {
        swap(A[i], A[n - i - 1]);
    }
    
    // Calculate prefix sums for the reversed array
    S[0] = 0;
    for (i = 0; i < n; ++i) {
        S[i + 1] = S[i] + A[i];
    }
    
    // Second pass (clockwise)
    for (i = 0; i < n; ++i) {
        st = i - 1;
        dr = n - i - 1;
        if (dr >= st) {
            dr = st;
        } else {
            st = dr + 1;
        }
        rez = max(rez, 2LL * (S[i] - S[i - st - 1]) + 2LL * (dr * L - (S[i + dr + 1] - S[i + 1])) + L - A[i]);
    }
    
    cout << rez << "\n";
    return 0;
}
