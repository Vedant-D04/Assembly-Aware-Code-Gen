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
        int upper = A[i];
        auto it_middle = upper_bound(B.begin(), B.end(), upper);
        auto it_lower = upper_bound(C.begin(), C.end(), *it_middle);
        if (it_middle != B.end() && it_lower != C.end()) {
            count += distance(it_middle, B.end()) * distance(it_lower, C.end());
        }
    }

    cout << count << endl;

    return 0;
}
