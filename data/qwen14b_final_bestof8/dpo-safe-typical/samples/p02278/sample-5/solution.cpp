#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int VMAX = 10001;

int solve(const vector<int>& A) {
    int ans = 0;
    vector<int> B = A;
    sort(B.begin(), B.end());

    vector<int> T(VMAX + 1, -1);
    for (int i = 0; i < B.size(); ++i) {
        T[B[i]] = i;
    }

    vector<bool> visited(B.size(), false);

    for (int i = 0; i < B.size(); ++i) {
        if (visited[i]) continue;
        int an = 0;
        int m = VMAX;
        int cur = i;
        int s = 0;

        while (true) {
            an++;
            visited[cur] = true;
            int t = A[cur];
            m = min(m, t);
            s += t;
            cur = T[t];
            if (visited[cur]) break;
        }

        ans += min(s + (an - 2) * m, s + m + (an + 1) * VMAX);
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
    int ans = solve(A);
    cout << ans << '\n';
    return 0;
}
