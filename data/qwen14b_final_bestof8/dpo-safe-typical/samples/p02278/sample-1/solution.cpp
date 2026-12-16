#include <iostream>
#include <algorithm>

using namespace std;

const int VMAX = 10001;
int T[VMAX + 1];

int solve(int A[], int n) {
    int ans = 0;
    int B[n], v[n];
    for (int i = 0; i < n; ++i) {
        B[i] = A[i];
        v[i] = false;
    }
    sort(B, B + n);
    for (int i = 0; i <= VMAX; ++i) T[i] = -1;
    for (int i = 0; i < n; ++i) T[B[i]] = i;

    for (int i = 0; i < n; ++i) {
        if (v[i]) continue;
        int an = 0, m = VMAX, cur = i, s = 0;
        while (1) {
            an++;
            v[cur] = true;
            int t = A[cur];
            m = min(m, t);
            s += t;
            cur = T[t];
            if (v[cur]) break;
        }
        ans += min(s + (an - 2) * m, s + m + (an + 1) * m);
    }
    return ans;
}

int main() {
    int n;
    cin >> n;
    int A[n];
    for (int i = 0; i < n; ++i) cin >> A[i];
    int ans = solve(A, n);
    cout << ans << '\n';
    return 0;
}
