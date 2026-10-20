#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    int N;
    cin >> N;
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    // Calculate prefix sums
    vector<long long> prefix_sum(N + 1, 0);
    for (int i = 0; i < N; ++i) {
        prefix_sum[i + 1] = prefix_sum[i] + A[i];
    }

    long long min_diff = LLONG_MAX;

    // Try all possible positions for the first cut
    for (int i = 1; i <= N - 3; ++i) {
        long long P = prefix_sum[i];
        // Try all possible positions for the second cut
        for (int j = i + 1; j <= N - 2; ++j) {
            long long Q = prefix_sum[j] - prefix_sum[i];
            // Try all possible positions for the third cut
            for (int k = j + 1; k <= N - 1; ++k) {
                long long R = prefix_sum[k] - prefix_sum[j];
                long long S = prefix_sum[N] - prefix_sum[k];
                long long max_val = max({P, Q, R, S});
                long long min_val = min({P, Q, R, S});
                min_diff = min(min_diff, max_val - min_val);
            }
        }
    }

    cout << min_diff << endl;
    return 0;
}
