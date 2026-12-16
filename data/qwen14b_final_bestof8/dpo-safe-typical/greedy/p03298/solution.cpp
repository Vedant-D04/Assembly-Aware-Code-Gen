#include <bits/stdc++.h>
using namespace std;
typedef signed long long ll;

int N;
string S;
ll L[1 << 18][1 << 18];

void solve() {
    cin >> N >> S;
    int len = 2 * N;
    
    // First pass: Fill the L array
    for (int mask = 0; mask < (1 << N); ++mask) {
        string a, b;
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) a += S[i];
            else b += S[i];
        }
        int a_hash = 0, b_hash = 0;
        for (char c : a) a_hash = (a_hash * 26 + c - 'a') % (1 << 18);
        for (char c : b) b_hash = (b_hash * 26 + c - 'a') % (1 << 18);
        L[a_hash][b_hash]++;
    }
    
    ll ret = 0;
    // Second pass: Calculate the result
    for (int mask = 0; mask < (1 << N); ++mask) {
        string a, b;
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) a += S[len - 1 - i];
            else b += S[len - 1 - i];
        }
        int a_hash = 0, b_hash = 0;
        for (char c : a) a_hash = (a_hash * 26 + c - 'a') % (1 << 18);
        for (char c : b) b_hash = (b_hash * 26 + c - 'a') % (1 << 18);
        ret += L[a_hash][b_hash];
    }
    
    cout << ret << '\n';
}

int main(int argc, char** argv) {
    if (argc == 1) ios::sync_with_stdio(false), cin.tie(0);
    solve();
    return 0;
}
