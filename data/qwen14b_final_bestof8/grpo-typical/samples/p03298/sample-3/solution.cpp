#include <bits/stdc++.h>
using namespace std;
typedef signed long long ll;

int N;
string S;
ll countL[1 << 18][1 << 18];

void solve() {
    cin >> N >> S;
    
    // Populate countL with the number of ways to split S into two parts
    for (int mask = 0; mask < (1 << N); ++mask) {
        string a, b;
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) {
                a += S[i];
            } else {
                b += S[N + i];
            }
        }
        int hashA = 0, hashB = 0;
        for (char c : a) hashA = (hashA * 26 + c - 'a') % (1 << 18);
        for (char c : b) hashB = (hashB * 26 + c - 'a') % (1 << 18);
        countL[hashA][hashB]++;
    }
    
    ll ret = 0;
    // Count the valid splits
    for (int mask = 0; mask < (1 << N); ++mask) {
        string a, b;
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) {
                a += S[2 * N - 1 - i];
            } else {
                b += S[N - 1 - i];
            }
        }
        int hashA = 0, hashB = 0;
        for (char c : a) hashA = (hashA * 26 + c - 'a') % (1 << 18);
        for (char c : b) hashB = (hashB * 26 + c - 'a') % (1 << 18);
        ret += countL[hashA][hashB];
    }
    
    cout << ret << '\n';
}

int main(int argc, char** argv) {
    if (argc == 1) ios::sync_with_stdio(false), cin.tie(0);
    solve();
    return 0;
}
