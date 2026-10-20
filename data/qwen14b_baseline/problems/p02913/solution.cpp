#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

int main() {
    int N;
    cin >> N;
    string S;
    cin >> S;

    vector<vector<int>> dp(N + 1, vector<int>(N + 1, 0));
    unordered_map<string, vector<int>> substring_positions;

    // Fill the DP table and record positions of each substring
    for (int i = 1; i <= N; ++i) {
        for (int j = 1; j <= N; ++j) {
            if (S[i - 1] == S[j - 1] && i != j) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
                string substring = S.substr(i - dp[i][j], dp[i][j]);
                substring_positions[substring].push_back(i - dp[i][j]);
            }
        }
    }

    int max_len = 0;
    // Check for the maximum length of non-overlapping repeated substrings
    for (const auto& entry : substring_positions) {
        const string& substring = entry.first;
        const vector<int>& positions = entry.second;
        if (positions.size() >= 2) {
            for (size_t i = 0; i < positions.size(); ++i) {
                for (size_t j = i + 1; j < positions.size(); ++j) {
                    if (positions[j] >= positions[i] + substring.length()) {
                        max_len = max(max_len, static_cast<int>(substring.length()));
                        break;
                    }
                }
            }
        }
    }

    cout << max_len << endl;
    return 0;
}
