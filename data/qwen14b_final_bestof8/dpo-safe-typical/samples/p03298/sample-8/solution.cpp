#include <bits/stdc++.h>
using namespace std;
typedef signed long long ll;

int N;
string S;
ll L[1 << 18][1 << 18];

void solve() {
    cin >> N >> S;
    memset(L, 0, sizeof(L));
    for(int mask = 0; mask < (1 << N); mask++) {
        string a, b;
        for(int i = 0; i < N; i++) {
            if(mask & (1 << i)) a += S[i];
            else b += S[i];
        }
        int h1 = 0, h2 = 0;
        for(auto ch : a) h1 = h1 * 256 + ch;
        for(auto ch : b) h2 = h2 * 256 + ch;
        L[h1][h2]++;
    }
    ll ret = 0;
    for(int mask = 0; mask < (1 << N); mask++) {
        string a, b;
        for(int i = 0; i < N; i++) {
            if(mask & (1 << i)) a += S[2 * N - 1 - i];
            else b += S[2 * N - 1 - i];
        }
        int h1 = 0, h2 = 0;
        for(auto ch : a) h1 = h1 * 256 + ch;
        for(auto ch : b) h2 = h2 * 256 + ch;
        ret += L[h1][h2];
    }
    cout << ret << '\n';
}

int main(int argc, char** argv) {
    string s; int i;
    if(argc == 1) ios::sync_with_stdio(false), cin.tie(0);
    FOR(i, argc - 1) s += argv[i + 1], s += '\n'; FOR(i, s.size()) ungetc(s[s.size() - 1 - i], stdin);
    cout.tie(0); solve(); return 0;
}
