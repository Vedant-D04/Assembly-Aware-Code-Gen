#include <iostream>
#include <algorithm>
using namespace std;

const int VMAX = 10001;
int T[VMAX + 1];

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
        
        while (1) {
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
    
    delete[] B;
    delete[] v;
    return ans;
}

int main() {
    int n;
    int Min = VMAX;
    cin >> n;
    int *A = new int[n];
    
    for (int i = 0; i < n; ++i) {
        cin >> A[i];
        Min = min(Min, A[i]);
    }
    
    int ans = solve(A, n, Min);
    cout << ans << '\n';
    
    delete[] A;
    return 0;
}
