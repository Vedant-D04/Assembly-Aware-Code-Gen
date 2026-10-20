#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string input;
    while (cin >> input && input != "#") {
        int n = input.size();
        vector<int> dp(n, 0);
        
        if (n > 1) {
            dp[1] = (input[0] == input[1]);
            for (int i = 2; i < n; ++i) {
                dp[i] = dp[i - 1] + (input[i] == input[i - 1]) - (input[i] == input[i - 2]);
                if (dp[i] < 0) dp[i] = 0;
            }
        }
        
        cout << dp[n - 1] << endl;
    }
    return 0;
}
