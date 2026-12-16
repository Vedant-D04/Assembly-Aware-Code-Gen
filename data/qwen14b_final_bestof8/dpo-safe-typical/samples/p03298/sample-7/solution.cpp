#include <bits/stdc++.h>
using namespace std;
typedef signed long long ll;

int N;
string S;
map<pair<string, string>, int> L, R;

void solve() {
    cin >> N >> S;
    for (int mask = 0; mask < (1 << N); ++mask) {
        string a, b;
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) a += S[i];
            else b += S[i];
        }
        L[{a, b}]++;
    }
    ll ret = 0;
    for (int mask = 0; mask < (1 << N); ++mask) {
        string a, b;
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) a += S[2 * N - 1 - i];
            else b += S[2 * N - 1 - i];
        }
        ret += L[{a, b}];
    }
    cout << ret << '\n';
}

int main(int argc, char** argv) {
    if (argc == 1) ios::sync_with_stdio(false), cin.tie(0);
    solve();
    return 0;
}
