#include <bits/stdc++.h>
using namespace std;
typedef signed long long ll;

int N;
string S;
ll L[65536][65536], R[65536][65536];

void solve() {
    cin >> N >> S;
    for (int mask = 0; mask < (1 << N); ++mask) {
        char a[N + 1], b[N + 1];
        int ai = 0, bi = 0;
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) a[ai++] = S[i];
            else b[bi++] = S[i];
        }
        a[ai] = b[bi] = '\0';
        L[mask][hash<string>{}(a)]++;
    }
    ll ret = 0;
    for (int mask = 0; mask < (1 << N); ++mask) {
        char a[N + 1], b[N + 1];
        int ai = 0, bi = 0;
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) a[ai++] = S[2 * N - 1 - i];
            else b[bi++] = S[2 * N - 1 - i];
        }
        a[ai] = b[bi] = '\0';
        ret += L[mask][hash<string>{}(a)];
    }
    cout << ret << '\n';
}

int main(int argc, char** argv) {
    if (argc == 1) ios::sync_with_stdio(false), cin.tie(0);
    solve();
    return 0;
}
