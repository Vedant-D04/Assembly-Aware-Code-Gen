#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N;
    cin >> N;
    vector<int> h(N);
    for (int &x : h) cin >> x;

    // Calculate the minimum height between consecutive columns
    vector<int> min_heights(N - 1);
    for (int i = 0; i < N - 1; ++i) {
        min_heights[i] = min(h[i], h[i + 1]) - 1;
    }

    // Calculate the number of ways to paint each segment
    vector<long long> ways(N, 1);
    for (int i = 1; i < N; ++i) {
        ways[i] = (ways[i] * (h[i] + h[i - 1])) % MOD;
    }

    // Multiply the ways considering the constraints
    for (int i = 1; i < N; ++i) {
        for (int j = 0; j < min_heights[i - 1]; ++j) {
            ways[i] = (ways[i] * 2) % MOD;
        }
    }

    // The answer is the product of all ways
    long long result = 1;
    for (int i = 1; i < N; ++i) {
        result = (result * ways[i]) % MOD;
    }

    cout << result << endl;
    return 0;
}
