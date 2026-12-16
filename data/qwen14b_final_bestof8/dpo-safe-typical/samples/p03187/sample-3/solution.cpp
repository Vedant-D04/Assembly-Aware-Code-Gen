#include <iostream>
using namespace std;

long long L, n, i, st, dr, rez, A[200005], S[200005];

int main() {
    ios::sync_with_stdio(false);
    cin >> L >> n;
    for (i = 1; i <= n; ++i) cin >> A[i];
    
    S[0] = 0;
    for (i = 1; i <= n; ++i) S[i] = S[i - 1] + A[i];
    
    for (i = 1; i <= n; ++i) {
        st = i - 1;
        dr = n - i;
        if (dr >= st) dr = st;
        else st = dr + 1;
        
        long long d1 = 2LL * (S[i - 1] - S[i - st - 1]) + 2LL * (dr * L - (S[i + dr] - S[i])) + L - A[i];
        rez = max(rez, d1);
    }
    
    for (i = 1; i <= n; ++i) A[i] = L - A[i];
    for (i = 1; i <= n / 2; ++i) swap(A[i], A[n - i + 1]);
    
    S[0] = 0;
    for (i = 1; i <= n; ++i) S[i] = S[i - 1] + A[i];
    
    for (i = 1; i <= n; ++i) {
        st = i - 1;
        dr = n - i;
        if (dr >= st) dr = st;
        else st = dr + 1;
        
        long long d2 = 2LL * (S[i - 1] - S[i - st - 1]) + 2LL * (dr * L - (S[i + dr] - S[i])) + L - A[i];
        rez = max(rez, d2);
    }
    
    cout << rez << "\n";
    return 0;
}
