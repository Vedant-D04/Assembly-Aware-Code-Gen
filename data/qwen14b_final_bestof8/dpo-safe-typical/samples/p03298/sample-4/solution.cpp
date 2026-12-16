#include <bits/stdc++.h>
using namespace std;
typedef signed long long ll;

#define FOR(x,to) for(x=0;x<(to);x++)
#define ALL(a) (a).begin(),(a).end()

int N;
string S;
map<pair<string,string>, int> L, R;

inline void processString(const string &S, map<pair<string,string>, int> &M, bool reverse = false) {
    for (int mask = 0; mask < 1 << N; mask++) {
        string a, b;
        for (int i = 0; i < N; i++) {
            if (reverse) {
                if (mask & (1 << i)) b += S[N - 1 - i];
                else a += S[N - 1 - i];
            } else {
                if (mask & (1 << i)) a += S[i];
                else b += S[i];
            }
        }
        M[{a, b}]++;
    }
}

void solve() {
    cin >> N >> S;
    processString(S, L);
    ll ret = 0;
    processString(S, R, true);
    for (const auto &p : R) {
        ret += L[p.first];
    }
    cout << ret << '\n';
}

int main(int argc, char** argv) {
    if (argc == 1) ios::sync_with_stdio(false), cin.tie(0);
    solve();
    return 0;
}
