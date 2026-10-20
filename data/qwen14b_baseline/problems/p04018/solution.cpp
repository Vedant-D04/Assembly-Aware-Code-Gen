#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

const int MOD = 1000000007;

// Function to check if a string is a good string
bool isGoodString(const string& s) {
    int n = s.size();
    for (int k = 2; k <= n; ++k) {
        bool found = true;
        for (int i = 0; i < n; ++i) {
            if (s[i] != s[i % (n / k)]) {
                found = false;
                break;
            }
        }
        if (found) return false;
    }
    return true;
}

// Function to find the best representation of the string w
pair<int, int> bestRepresentation(const string& w) {
    int n = w.size();
    vector<int> dp(n + 1, 0);
    vector<vector<int>> ways(n + 1, vector<int>(n + 1, 0));
    dp[0] = 1;
    ways[0][0] = 1;

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= i; ++j) {
            string suffix = w.substr(i - j, j);
            if (isGoodString(suffix)) {
                dp[i] = (dp[i] + dp[i - j]) % MOD;
                ways[i][j] = (ways[i][j] + ways[i - j][j]) % MOD;
            }
        }
    }

    int minElements = 0;
    for (int i = 1; i <= n; ++i) {
        if (dp[n] == dp[i]) {
            minElements = i;
            break;
        }
    }

    int numBestRepresentations = 0;
    for (int i = 1; i <= n; ++i) {
        if (dp[n] == dp[i]) {
            numBestRepresentations = (numBestRepresentations + ways[n][i]) % MOD;
        }
    }

    return {minElements, numBestRepresentations};
}

int main() {
    string w;
    cin >> w;
    auto result = bestRepresentation(w);
    cout << result.first << endl;
    cout << result.second << endl;
    return 0;
}
