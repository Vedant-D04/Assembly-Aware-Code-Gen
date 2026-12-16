#include <bits/stdc++.h>
using namespace std;
typedef signed long long ll;

#define FOR(x,to) for(x=0;x<(to);x++)
#define FORR(x,arr) for(auto& x:arr)

int N;
string S;
ll L[65536][65536], R[65536][65536];

void solve() {
    int mask, i, j, k, l, r, x, y; string s;
    cin >> N >> S;
    for(mask = 0; mask < (1 << N); mask++) {
        int a = 0, b = 0;
        FOR(i, N) {
            if(mask & (1 << i)) a = (a * 26 + S[i] - 'a') % 65536;
            else b = (b * 26 + S[i] - 'a') % 65536;
        }
        L[a][b]++;
    }
    ll ret = 0;
    for(mask = 0; mask < (1 << N); mask++) {
        int a = 0, b = 0;
        FOR(i, N) {
            if(mask & (1 << i)) a = (a * 26 + S[2 * N - 1 - i] - 'a') % 65536;
            else b = (b * 26 + S[2 * N - 1 - i] - 'a') % 65536;
        }
        ret += L[a][b];
    }
    cout << ret << '\n';
}

int main(int argc, char** argv) {
    string s; int i;
    if(argc == 1) ios::sync_with_stdio(false), cin.tie(0);
    FOR(i, argc - 1) s += argv[i + 1], s += '\n'; FOR(i, s.size()) ungetc(s[s.size() - 1 - i], stdin);
    cout.tie(0); solve(); return 0;
}
