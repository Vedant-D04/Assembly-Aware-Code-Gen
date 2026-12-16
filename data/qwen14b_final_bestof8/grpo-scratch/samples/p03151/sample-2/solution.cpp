#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    cin >> N;

    vector<long long> A(N), B(N);
    long long sumA = 0, sumB = 0;
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
        sumA += A[i];
    }
    for (int i = 0; i < N; ++i) {
        cin >> B[i];
        sumB += B[i];
    }

    if (sumA < sumB) {
        cout << "-1\n";
        return 0;
    }

    vector<long long> diff(N);
    for (int i = 0; i < N; ++i) {
        diff[i] = A[i] - B[i];
    }

    sort(diff.begin(), diff.end(), greater<long long>());

    long long currentSum = sumA - sumB;
    int changes = 0;

    for (int i = 0; i < N; ++i) {
        if (currentSum <= 0) break;
        if (diff[i] <= 0) {
            cout << "-1\n";
            return 0;
        }
        currentSum -= diff[i];
        ++changes;
    }

    if (currentSum > 0) {
        cout << "-1\n";
    } else {
        cout << changes << "\n";
    }

    return 0;
}
