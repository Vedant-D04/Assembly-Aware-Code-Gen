#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string number;
    while (cin >> number && number != "0") {
        int n = number.size();
        vector<int> dp(n + 1, 0);
        dp[0] = 1; // Base case: empty prefix has one way to be a multiple of 11 (0)

        for (int i = 1; i <= n; ++i) {
            int current_digit = number[i - 1] - '0';
            for (int j = 0; j < i; ++j) {
                int subsequence_value = (dp[j] * 10 + current_digit) % 11;
                if (subsequence_value == 0) {
                    dp[i]++;
                }
            }
        }

        cout << dp[n] - 1 << endl; // Subtract 1 to exclude the empty prefix
    }
    return 0;
}
