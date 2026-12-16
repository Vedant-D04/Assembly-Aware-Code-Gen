#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<long long> A(N), B(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    for (int i = 0; i < N; ++i) {
        cin >> B[i];
    }

    long long totalA = 0, totalB = 0;
    vector<long long> diff;

    for (int i = 0; i < N; ++i) {
        totalA += A[i];
        totalB += B[i];
        if (A[i] > B[i]) {
            diff.push_back(A[i] - B[i]);
        }
    }

    if (totalA < totalB) {
        cout << -1 << '\n';
        return 0;
    }

    long long needed = totalA - totalB;
    sort(diff.rbegin(), diff.rend());

    int changes = 0;
    for (long long d : diff) {
        if (needed <= 0) break;
        if (d <= needed) {
            needed -= d;
            ++changes;
        }
    }

    if (needed > 0) {
        cout << -1 << '\n';
    } else {
        cout << changes << '\n';
    }

    return 0;
}
