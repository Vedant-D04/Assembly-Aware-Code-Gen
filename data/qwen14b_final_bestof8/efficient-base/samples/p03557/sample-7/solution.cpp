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
    for (int &x : A) cin >> x;
    for (int &x : B) cin >> x;
    for (int &x : C) cin >> x;

    sort(A.begin(), A.end());
    sort(B.begin(), B.end());
    sort(C.begin(), C.end());

    long long count = 0;

    for (int i = 0; i < N; ++i) {
        int upper = A[i];
        auto it_middle = upper_bound(B.begin(), B.end(), upper);
        int middle_count = it_middle - B.begin();

        for (int j = 0; j < middle_count; ++j) {
            int middle = B[j];
            auto it_lower = upper_bound(C.begin(), C.end(), middle);
            int lower_count = it_lower - C.begin();

            count += lower_count;
        }
    }

    cout << count << '\n';

    return 0;
}
