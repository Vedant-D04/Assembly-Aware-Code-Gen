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
    for(auto &x: A) cin >> x;
    for(auto &x: B) cin >> x;

    long long sumA = 0, sumB = 0;
    vector<long long> diff(N);

    for(int i = 0; i < N; ++i) {
        sumA += A[i];
        sumB += B[i];
        diff[i] = B[i] - A[i];
    }

    if(sumA < sumB) {
        cout << -1;
        return 0;
    }

    sort(diff.begin(), diff.end(), greater<>());

    long long extra = sumA - sumB;
    int changes = 0;

    for(int i = 0; i < N && extra > 0; ++i) {
        if(diff[i] <= 0) break;
        long long toUse = min(extra, diff[i]);
        extra -= toUse;
        ++changes;
    }

    if(extra > 0) {
        cout << -1;
    } else {
        cout << changes;
    }

    return 0;
}
