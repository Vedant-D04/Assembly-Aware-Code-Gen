#include <bits/stdc++.h>
using namespace std;
typedef signed long long ll;

#define FOR(x, to) for(x = 0; x < (to); ++x)

int N;
string S;
map<pair<string, string>, int> L, R;

void solve() {
    int mask;
    string a, b;

    // Populate the map L with all possible red-blue splits
    for (mask = 0; mask < (1 << N); ++mask) {
        a.clear();
        b.clear();
        FOR(i, N) {
            if (mask & (1 << i)) {
                a += S[i];
            } else {
                b += S[2 * N - 1 - i];
            }
        }
        L[{a, b}]++;
    }

    ll ret = 0;
    // Count the valid splits using map L
    for (mask = 0; mask < (1 << N); ++mask) {
        a.clear();
        b.clear();
        FOR(i, N) {
            if (mask & (1 << i)) {
                a += S[i];
            } else {
                b += S[2 * N - 1 - i];
            }
        }
        ret += L[{a, b}];
    }

    cout << ret << '\n';
}

int main(int argc, char** argv) {
    if (argc == 1) {
        ios::sync_with_stdio(false);
        cin.tie(0);
    }

    cin >> N >> S;
    solve();
    return 0;
}
