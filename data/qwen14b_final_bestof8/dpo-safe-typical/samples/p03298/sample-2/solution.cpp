#include <bits/stdc++.h>
using namespace std;
typedef signed long long ll;

int N;
string S;
ll count[1 << 18][1 << 18];

void solve() {
    cin >> N >> S;
    memset(count, 0, sizeof(count));
    
    // First pass: Count occurrences of red/blue configurations
    for (int mask = 0; mask < (1 << N); ++mask) {
        int r_mask = 0, b_mask = 0;
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) {
                r_mask |= (S[i] << (i * 8));
            } else {
                b_mask |= (S[i] << ((N - 1 - i) * 8));
            }
        }
        count[r_mask][b_mask]++;
    }
    
    // Second pass: Calculate the result using the precomputed counts
    ll ret = 0;
    for (int mask = 0; mask < (1 << N); ++mask) {
        int r_mask = 0, b_mask = 0;
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) {
                r_mask |= (S[2 * N - 1 - i] << (i * 8));
            } else {
                b_mask |= (S[i] << ((N - 1 - i) * 8));
            }
        }
        ret += count[r_mask][b_mask];
    }
    
    cout << ret << '\n';
}

int main(int argc, char** argv) {
    if (argc == 1) ios::sync_with_stdio(false), cin.tie(0);
    solve();
    return 0;
}
