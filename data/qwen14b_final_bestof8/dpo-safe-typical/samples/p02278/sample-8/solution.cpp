#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

const int VMAX = 10001;
int T[VMAX + 1];

int solve(vector<int>& A, int n, int Min) {
    int ans = 0;
    vector<int> B = A;
    vector<bool> v(n, false);

    sort(begin(B), end(B));
    for (int i = 0; i < n; ++i) T[B[i]] = i;
    for (int i = 0; i < n; ++i) {
        if (v[i]) continue;
        int an = 0;
        int m = VMAX;
        int cur = i;
        int s = 0;
        while (true) {
            an++;
            v[cur] = true;
            int t = A[cur];
            m = min(m, t);
            s += t;
            cur = T[t];
            if (v[cur]) break;
        }
        ans += min(s + (an - 2) * m, s + m + (an + 1) * Min);
    }
    return ans;
}

int main() {
    int n;
    cin >> n;
    vector<int> A(n);
    int Min = VMAX;
    for (int i = 0; i < n; ++i) {
        cin >> A[i];
        Min = min(Min, A[i]);
    }
    int ans = solve(A, n, Min);
    cout << ans << '\n';
    return 0;
}
