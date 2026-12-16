#include <iostream>
#include <vector>
#include <algorithm>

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

    long long result = 0;
    for (int i = 0; i < N; ++i) {
        int j = 0, k = 0;
        for (int a = 0; a < N && A[a] < B[i]; ++a) {
            while (j < N && B[j] <= A[a]) {
                ++j;
            }
            while (k < N && C[k] <= B[i]) {
                ++k;
            }
            result += (long long)(i - j + 1) * (k - i - 1);
        }
    }

    cout << result << '\n';

    return 0;
}
