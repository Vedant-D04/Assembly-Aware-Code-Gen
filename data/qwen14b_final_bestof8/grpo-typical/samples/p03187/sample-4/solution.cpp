#include <iostream>
using namespace std;

long long L, n, i, rez, A[200005], S[200005];

inline void calculate_max_distance(long long start, long long end) {
    for (i = start; i <= end; ++i) {
        long long dist = 2 * (S[i - 1] - S[i - start - 1]) + 2 * ((n - i) * L - (S[i + (n - i)] - S[i])) + L - A[i];
        rez = max(rez, dist);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin >> L >> n;
    for (i = 1; i <= n; ++i)
        cin >> A[i];
    for (i = 1; i <= n; ++i)
        S[i] = S[i - 1] + A[i];
    
    calculate_max_distance(1, n);
    
    for (i = 1; i <= n; ++i)
        A[i] = L - A[i];
    for (i = 1; i <= n / 2; ++i)
        swap(A[i], A[n - i + 1]);
    for (i = 1; i <= n; ++i)
        S[i] = S[i - 1] + A[i];
    
    calculate_max_distance(1, n);
    
    cout << rez << "\n";
    return 0;
}
