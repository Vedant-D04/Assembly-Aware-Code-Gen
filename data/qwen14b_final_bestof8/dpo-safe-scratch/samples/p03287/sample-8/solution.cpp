#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;
    vector<long long> A(N);
    for (auto &a : A) cin >> a;

    // Calculate prefix sums
    vector<long long> P(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        P[i] = P[i - 1] + A[i - 1];
    }

    // Calculate modular prefix sums
    vector<int> mod_P(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        mod_P[i] = P[i] % M;
    }

    // Count occurrences of each modular prefix sum
    unordered_map<int, int> count;
    long long result = 0;
    for (int i = 1; i <= N; ++i) {
        if (count.find(mod_P[i]) != count.end()) {
            result += count[mod_P[i]];
        }
        // Edge case: if mod_P[i] is 0, it means the subarray from start to i is valid
        if (mod_P[i] == 0) {
            result++;
        }
        count[mod_P[i]]++;
    }

    cout << result << '\n';

    return 0;
}
