#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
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

    long long count = 0;
    for (int i = 0; i < N; ++i) {
        int j = 0, k = 0;
        for (int l = 0; l < N; ++l) {
            if (B[l] > A[i]) {
                while (j < N && C[j] <= B[l]) {
                    ++j;
                }
                if (j < N) {
                    count += N - j;
                }
            } else {
                while (k < N && B[k] <= A[i]) {
                    ++k;
                }
                j = k;
            }
        }
    }

    cout << count << endl;
    return 0;
}
