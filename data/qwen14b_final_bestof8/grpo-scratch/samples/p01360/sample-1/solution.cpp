#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string input;
    while (cin >> input && input != "#") {
        int n = input.size();
        vector<int> dp(n, 1e9); // Initialize dp array with a large value
        dp[0] = 0; // No violation needed for the first step

        for (int i = 1; i < n; ++i) {
            if (i % 2 == 1) { // Odd index means we are considering the left foot
                if (input[i] != input[i - 1]) {
                    dp[i] = min(dp[i], dp[i - 1]);
                }
                if (i >= 2 && input[i] != input[i - 2]) {
                    dp[i] = min(dp[i], dp[i - 2] + 1);
                }
            } else { // Even index means we are considering the right foot
                if (input[i] != input[i - 1]) {
                    dp[i] = min(dp[i], dp[i - 1]);
                }
                if (i >= 2 && input[i] != input[i - 2]) {
                    dp[i] = min(dp[i], dp[i - 2] + 1);
                }
            }
        }

        cout << dp[n - 1] << endl;
    }
    return 0;
}
