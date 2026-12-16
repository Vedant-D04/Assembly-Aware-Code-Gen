#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long L, N;
    cin >> L >> N;

    vector<long long> X(N);
    for (long long &x : X) {
        cin >> x;
    }

    // Add the boundaries to simplify calculation
    X.push_back(0);
    X.push_back(L);
    sort(X.begin(), X.end());

    long long max_distance = 0;
    for (size_t i = 1; i <= N; ++i) {
        // Calculate counter-clockwise distance
        long long ccw = X[i] - X[i - 1];
        // Calculate clockwise distance
        long long cw = L + X[i - 1] - X[i];
        // Add the maximum of both distances
        max_distance += max(ccw, cw);
    }

    cout << max_distance << '\n';

    return 0;
}
