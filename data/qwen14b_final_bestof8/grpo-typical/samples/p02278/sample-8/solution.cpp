#include <iostream>
#include <algorithm>
#include <vector>

using namespace std;

const int VMAX = 10001;
int T[VMAX + 1];

inline int min3(int a, int b, int c) {
    return min(a, min(b, c));
}

int solve(const vector<int>& A, int n, int Min) {
    int ans = 0;
    vector<int> B(A);
    vector<bool> v(n, false);

    sort(B.begin(), B.end());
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
            m = min(m, t);
            s += t;
            cur = T[t];
        } while (!v[cur]);
        
        ans += min3(s + (an - 2) * m, s + m + (an + 1) * Min, s + an * Min);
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
