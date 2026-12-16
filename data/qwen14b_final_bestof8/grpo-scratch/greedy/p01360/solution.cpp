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
        }
        
        for (int i = 2; i < n; ++i) {
            dp[i] = dp[i - 1];
            if (input[i] == input[i - 1]) {
                dp[i]++;
            } else if (input[i] == input[i - 2]) {
                dp[i]--;
            }
        }
        
        cout << dp[n - 1] << endl;
    }
    return 0;
}
