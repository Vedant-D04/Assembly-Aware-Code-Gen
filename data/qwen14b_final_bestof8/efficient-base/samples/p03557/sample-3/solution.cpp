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

    long long count = 0;
    for (int i = 0; i < N; ++i) {
        int a = A[i];
        auto itB = upper_bound(B.begin(), B.end(), a);
        if (itB == B.end()) continue;
        int bCount = B.end() - itB;

        auto itC = upper_bound(C.begin(), C.end(), *itB);
        if (itC == C.end()) continue;
        int cCount = C.end() - itC;

        count += static_cast<long long>(bCount) * cCount;
    }

    cout << count << '\n';

    return 0;
}
