#include <bits/stdc++.h>
using namespace std;
typedef signed long long ll;

int N;
string S;
ll count1[1 << 18], count2[1 << 18];

void solve() {
    cin >> N >> S;
    int n = 1 << N;
    
    // Count occurrences of each possible red-blue split
    for (int mask = 0; mask < n; ++mask) {
        char a[N + 1], b[N + 1];
        int ai = 0, bi = 0;
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) a[ai++] = S[i];
            else b[bi++] = S[i];
        }
        a[ai] = '\0';
        b[bi] = '\0';
        count1[mask]++;
    }
    
    ll ret = 0;
    // Check for matching splits from the end
    for (int mask = 0; mask < n; ++mask) {
        char a[N + 1], b[N + 1];
        int ai = 0, bi = 0;
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) a[ai++] = S[2 * N - 1 - i];
            else b[bi++] = S[2 * N - 1 - i];
        }
        a[ai] = '\0';
        b[bi] = '\0';
        ret += count1[mask];
    }
    
    cout << ret << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}
