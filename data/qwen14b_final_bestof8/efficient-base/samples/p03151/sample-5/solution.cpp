#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<long long> A(N);
    vector<long long> B(N);

    long long total_A = 0;
    long long total_B = 0;

    for (int i = 0; i < N; ++i) {
        cin >> A[i];
        total_A += A[i];
    }

    for (int i = 0; i < N; ++i) {
        cin >> B[i];
        total_B += B[i];
    }

    if (total_A < total_B) {
        cout << -1 << '\n';
        return 0;
    }

    sort(A.begin(), A.end());
    sort(B.begin(), B.end());

    int changes = 0;
    for (int i = 0; i < N; ++i) {
        if (A[i] < B[i]) {
            changes++;
        }
    }

    cout << changes << '\n';

    return 0;
}
