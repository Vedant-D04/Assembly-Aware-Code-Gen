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
    for(auto &x : X) cin >> x;

    // Add boundary conditions
    X.push_back(0);
    X.push_back(L);

    sort(X.begin(), X.end());

    long long max_distance = 0;
    for(long long i = 0; i < N + 2; ++i) {
        // Calculate distance clockwise
        long long clockwise_distance = X[(i + 1) % (N + 2)] - X[i];
        if(clockwise_distance > 0) {
            max_distance = max(max_distance, clockwise_distance);
        }

        // Calculate distance counter-clockwise
        long long counter_clockwise_distance = L - (X[(i + 1) % (N + 2)] - X[i]);
        if(counter_clockwise_distance > 0) {
            max_distance = max(max_distance, counter_clockwise_distance);
        }
    }

    cout << max_distance * N << '\n';

    return 0;
}
