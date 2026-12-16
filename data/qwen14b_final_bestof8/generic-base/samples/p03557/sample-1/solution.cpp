#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<int> A(N), B(N), C(N);
    for (int &x : A) cin >> x;
    for (int &x : B) cin >> x;
    for (int &x : C) cin >> x;

    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    sort(C.begin(), C.end());

    long long count = 0;

    for (int i = 0; i < N; ++i) {
        int j = i + 1;
        int k = N - 1;

        while (j < N && k >= j) {
            if (B[i] > A[j] && B[i] < C[k]) {
                count += k - j + 1;
                ++j;
            } else if (B[i] <= A[j]) {
                ++j;
            } else {
                --k;
            }
        }
    }

    cout << count << '\n';

    return 0;
}
