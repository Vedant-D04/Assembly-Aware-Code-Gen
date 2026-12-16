#include <bits/stdc++.h>
using namespace std;
typedef signed long long ll;

int N;
string S;
ll L[65536][65536]; // Assuming N <= 18, 2^18 = 262144, but using 65536 for simplicity

void solve() {
    cin >> N >> S;
    int limit = 1 << N;
    memset(L, 0, sizeof(L));
    
    // Populate the L array
    for (int mask = 0; mask < limit; ++mask) {
        string a, b;
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) a += S[i];
            else b += S[i];
        }
        L[a.size()][b.size()]++;
    }
    
    ll ret = 0;
    // Calculate the result using the L array
    for (int mask = 0; mask < limit; ++mask) {
        string a, b;
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) a += S[2 * N - 1 - i];
            else b += S[2 * N - 1 - i];
        }
        ret += L[b.size()][a.size()];
    }
    
    cout << ret << '\n';
}

int main(int argc, char** argv) {
    if (argc == 1) ios::sync_with_stdio(false), cin.tie(0);
    solve();
    return 0;
}
