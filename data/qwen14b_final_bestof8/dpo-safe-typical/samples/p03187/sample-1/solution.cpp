#include<iostream>
using namespace std;

long long L, n, i, st, dr, rez = 0;
long long A[200005], S[200005];

int main() {
    ios::sync_with_stdio(false);
    cin >> L >> n;
    for(i = 0; i < n; i++) {
        cin >> A[i];
    }
    
    // Compute prefix sums
    S[0] = 0;
    for(i = 0; i < n; i++) {
        S[i + 1] = S[i] + A[i];
    }

    // Calculate the maximum distance for each direction
    for(i = 0; i < n; i++) {
        st = i;
        dr = n - 1 - i;
        if(dr >= st) {
            dr = st;
        } else {
            st = dr + 1;
        }
        long long dist = 2 * (S[i] - S[i - st]) + 2 * ((dr * L) - (S[i + dr + 1] - S[i + 1])) + L - A[i];
        rez = max(rez, dist);
    }

    // Reverse the array and repeat the process for the opposite direction
    for(i = 0; i < n / 2; i++) {
        swap(A[i], A[n - i - 1]);
    }

    // Recompute prefix sums for the reversed array
    S[0] = 0;
    for(i = 0; i < n; i++) {
        S[i + 1] = S[i] + A[i];
    }

    // Calculate the maximum distance for the reversed array
    for(i = 0; i < n; i++) {
        st = i;
        dr = n - 1 - i;
        if(dr >= st) {
            dr = st;
        } else {
            st = dr + 1;
        }
        long long dist = 2 * (S[i] - S[i - st]) + 2 * ((dr * L) - (S[i + dr + 1] - S[i + 1])) + L - A[i];
        rez = max(rez, dist);
    }

    cout << rez << "\n";
    return 0;
}
