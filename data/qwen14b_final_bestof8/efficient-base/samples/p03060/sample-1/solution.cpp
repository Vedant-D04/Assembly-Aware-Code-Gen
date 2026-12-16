#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<int> V(N), C(N);
    for(int &v : V) cin >> v;
    for(int &c : C) cin >> c;

    const int MAX_VAL = 1000; // A sufficiently large value to cover all possible sums
    vector<int> dp(MAX_VAL + 1, -50 * N); // Initialize with a very low value
    dp[0] = 0; // Base case: 0 value with 0 cost

    for(int i = 0; i < N; ++i) {
        for(int j = MAX_VAL; j >= V[i]; --j) {
            dp[j] = max(dp[j], dp[j - V[i]] + V[i] - C[i]);
        }
    }

    int result = *max_element(dp.begin(), dp.end());
    cout << result << '\n';

    return 0;
}
