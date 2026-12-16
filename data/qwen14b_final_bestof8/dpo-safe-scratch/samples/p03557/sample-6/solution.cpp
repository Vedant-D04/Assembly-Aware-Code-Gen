#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;

    vector<int> A(N), B(N), C(N);
    for(int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    for(int i = 0; i < N; ++i) {
        cin >> B[i];
    }
    for(int i = 0; i < N; ++i) {
        cin >> C[i];
    }

    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    sort(C.begin(), C.end());

    long long ans = 0;
    for(int i = 0; i < N; ++i) {
        int a = A[i];
        auto it1 = upper_bound(B.begin(), B.end(), a);
        int b_count = distance(it1, B.end());

        auto it2 = upper_bound(C.begin(), C.end(), a);
        int c_count = distance(it2, C.end());

        ans += (long long)b_count * c_count;
    }

    cout << ans << endl;
    return 0;
}
