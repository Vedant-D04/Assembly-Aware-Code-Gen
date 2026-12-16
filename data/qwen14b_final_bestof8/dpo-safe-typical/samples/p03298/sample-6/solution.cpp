#include <bits/stdc++.h>
using namespace std;

typedef signed long long ll;

#define FOR(x, to) for (x = 0; x < (to); x++)
#define FORR(x, arr) for (auto &x : arr)

int N;
string S;
map<pair<int, int>, int> L, R;

void solve() {
    int mask;
    int a, b;
    int i;

    cin >> N >> S;

    // First pass: Populate map L with masks and their counts
    for (mask = 0; mask < (1 << N); mask++) {
        a = 0;
        b = 0;
        FOR(i, N) {
            if (mask & (1 << i)) a |= 1 << (S[i] - 'a');
            else b |= 1 << (S[i] - 'a');
        }
        L[{a, b}]++;
    }

    ll ret = 0;
    // Second pass: Calculate the result using map L
    for (mask = 0; mask < (1 << N); mask++) {
        a = 0;
        b = 0;
        FOR(i, N) {
            if (mask & (1 << i)) a |= 1 << (S[2 * N - 1 - i] - 'a');
            else b |= 1 << (S[2 * N - 1 - i] - 'a');
        }
        ret += L[{a, b}];
    }

    cout << ret << '\n';
}

int main(int argc, char **argv) {
    if (argc == 1) ios::sync_with_stdio(false), cin.tie(0);
    solve();
    return 0;
}
