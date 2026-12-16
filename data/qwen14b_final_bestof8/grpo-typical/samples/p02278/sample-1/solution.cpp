#include <iostream>
#include <algorithm>
#include <immintrin.h>
using namespace std;

const int VMAX = 10001;
int T[VMAX + 1];

inline int min_cost(int s, int an, int m) {
    return min(s + (an - 2) * m, s + m + (an + 1) * m);
}

int solve(int A[], int n, int Min) {
    int ans = 0;
    int *B = new int[n];
    bool *v = new bool[n];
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
        ans += min_cost(s, an, m);
    }
    delete[] B;
    delete[] v;
    return ans;
}

int main() {
    int n;
    cin >> n;
    int *A = new int[n];
    int Min = VMAX;
    for (int i = 0; i < n; ++i) {
        cin >> A[i];
        Min = min(Min, A[i]);
    }
    int ans = solve(A, n, Min);
    cout << ans << '\n';
    delete[] A;
    return 0;
}
