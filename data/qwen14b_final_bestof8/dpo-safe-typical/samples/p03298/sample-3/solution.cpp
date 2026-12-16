#include <bits/stdc++.h>
using namespace std;
typedef signed long long ll;

int N;
char S[37]; // Maximum size for N = 18, 2*N + 1 for null terminator
int L[65536][26][26], R[65536][26][26];

void solve() {
    cin >> N;
    cin >> S;
    
    for (int mask = 0; mask < (1 << N); ++mask) {
        int a[26] = {0}, b[26] = {0};
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) a[S[i] - 'a']++;
            else b[S[i] - 'a']++;
        }
        int idx = 0;
        for (int i = 0; i < 26; ++i) idx = idx * 27 + a[i];
        for (int i = 0; i < 26; ++i) idx = idx * 27 + b[i];
        L[mask][a[S[N] - 'a']][b[S[N] - 'a']]++;
    }
    
    ll ret = 0;
    for (int mask = 0; mask < (1 << N); ++mask) {
        int a[26] = {0}, b[26] = {0};
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) a[S[2 * N - 1 - i] - 'a']++;
            else b[S[2 * N - 1 - i] - 'a']++;
        }
        int idx = 0;
        for (int i = 0; i < 26; ++i) idx = idx * 27 + a[i];
        for (int i = 0; i < 26; ++i) idx = idx * 27 + b[i];
        ret += L[mask][a[S[N] - 'a']][b[S[N] - 'a']];
    }
    
    cout << ret << '\n';
}

int main(int argc, char** argv) {
    if (argc == 1) ios::sync_with_stdio(false), cin.tie(0);
    solve();
    return 0;
}
