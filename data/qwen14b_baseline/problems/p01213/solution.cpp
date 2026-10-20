#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

string longestRepeatedSubsequence(const string& str) {
    int n = str.size();
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));

    // Fill dp table
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (str[i - 1] == str[j - 1] && i != j) {
                dp[i][j] = 1 + dp[i - 1][j - 1];
            } else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    // Reconstruct the longest repeated subsequence
    string lrs;
    int i = n, j = n;
    while (i > 0 && j > 0) {
        if (str[i - 1] == str[j - 1] && i != j) {
            lrs.push_back(str[i - 1]);
            --i;
            --j;
        } else if (dp[i - 1][j] > dp[i][j - 1]) {
            --i;
        } else {
            --j;
        }
    }

    reverse(lrs.begin(), lrs.end());
    return lrs;
}

int main() {
    string input;
    while (getline(cin, input)) {
        if (input == "#END") {
            break;
        }
        cout << longestRepeatedSubsequence(input) << endl;
    }
    return 0;
}
