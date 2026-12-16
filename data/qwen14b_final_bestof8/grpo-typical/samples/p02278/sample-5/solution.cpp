#include <iostream>
#include <algorithm>
using namespace std;

const int VMAX = 10001;
int T[VMAX + 1];

int solve(int A[], int n, int Min) {
    int ans = 0;
    int B[n];
    bool v[n];
    
    for (int i = 0; i < n; ++i) {
        B[i] = A[i];
        v[i] = false;
    }

    sort(B, B + n);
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
        int cost1 = s + (an - 2) * m;
        int cost2 = s + m + (an + 1) * Min;
        ans += min(cost1, cost2);
    }
    return ans;
}

int main() {
    int n;
    cin >> n;
    int A[n];
    int Min = VMAX;
    for (int i = 0; i < n; ++i) {
        cin >> A[i];
        Min = min(Min, A[i]);
    }
    int ans = solve(A, n, Min);
    cout << ans << '\n';
    return 0;
}
