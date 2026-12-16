#include <bits/stdc++.h>
using namespace std;

typedef signed long long ll;

const int MAX_N = 18;
const int MAX_HALF_SIZE = (1 << MAX_N);

int N;
string S;
ll L[MAX_HALF_SIZE], R[MAX_HALF_SIZE];

void solve() {
    cin >> N >> S;
    
    for (int mask = 0; mask < (1 << N); ++mask) {
        int idx = 0;
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) {
                idx |= (S[i] << (2 * i));
            } else {
                idx |= (S[N + i] << (2 * i));
            }
        }
        L[idx]++;
    }
    
    ll ret = 0;
    for (int mask = 0; mask < (1 << N); ++mask) {
        int idx = 0;
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) {
                idx |= (S[N - 1 - i] << (2 * i));
            } else {
                idx |= (S[2 * N - 1 - i] << (2 * i));
            }
        }
        ret += L[idx];
    }
    
    cout << ret << '\n';
}

int main(int argc, char** argv) {
    if (argc == 1) ios::sync_with_stdio(false), cin.tie(0);
    solve();
    return 0;
}
