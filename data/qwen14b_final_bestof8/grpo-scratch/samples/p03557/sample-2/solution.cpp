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
                j = l;
                break;
            }
        }
        if (j == 0) continue;

        for (int l = 0; l < N; ++l) {
            if (C[l] > B[j - 1]) {
                k = l;
                break;
            }
        }
        if (k == 0) continue;

        count += k + 1;
    }

    cout << count << endl;

    return 0;
}
