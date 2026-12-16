#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<int> A(N), B(N), C(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    for (int i = 0; i < N; ++i) {
        cin >> B[i];
    }
    for (int i = 0; i < N; ++i) {
        cin >> C[i];
    }

    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    sort(C.begin(), C.end());

    long long ans = 0;
    int j = N - 1;
    int k = N - 1;

    for (int i = N - 1; i >= 0; --i) {
        while (j >= 0 && B[j] <= A[i]) {
            --j;
        }
        if (j < 0) break;

        while (k >= 0 && C[k] <= B[j]) {
            --k;
        }
        if (k < 0) break;

        ans += k + 1;
    }

    cout << ans << '\n';
    return 0;
}
