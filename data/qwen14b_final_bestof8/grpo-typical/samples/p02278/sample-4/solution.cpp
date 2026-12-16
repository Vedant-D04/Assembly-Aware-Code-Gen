#include <iostream>
#include <algorithm>

const int VMAX = 10001;
int T[VMAX + 1];

inline int solve(int A[], int n, int Min) {
    int ans = 0;
    int B[n], v[n];
    
    for (int i = 0; i < n; ++i) {
        B[i] = A[i];
        v[i] = false;
    }

    std::sort(B, B + n);
    for (int i = 0; i < n; ++i) T[B[i]] = i;
    
    for (int i = 0; i < n; ++i) {
        if (v[i]) continue;
        int an = 0;
        int m = VMAX;
        int cur = i;
        int s = 0;
        
        do {
            an++;
            v[cur] = true;
            int t = A[cur];
            m = std::min(m, t);
            s += t;
            cur = T[t];
        } while (!v[cur]);

        ans += std::min(s + (an - 2) * m, s + m + (an + 1) * Min);
    }
    
    return ans;
}

int main() {
    int n;
    int Min = VMAX;
    std::cin >> n;
    
    int A[n];
    for (int i = 0; i < n; ++i) {
        std::cin >> A[i];
        Min = std::min(Min, A[i]);
    }
    
    int ans = solve(A, n, Min);
    std::cout << ans << '\n';
    return 0;
}
