#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    string input;
    while (cin >> input && input != "#") {
        int n = input.size();
        vector<int> dp(n, 0);
        int result = 0;

        for (int i = 1; i < n; ++i) {
            int diff = abs((input[i] - '1') - (input[i - 1] - '1'));
            if (diff == 1 || diff == 7 || diff == 3 || diff == 5) {
                dp[i] = min(dp[i], dp[i - 1] + 1);
            } else {
                dp[i] = dp[i - 1];
            }
            result = max(result, dp[i]);
        }

        cout << result << endl;
    }
    return 0;
}
