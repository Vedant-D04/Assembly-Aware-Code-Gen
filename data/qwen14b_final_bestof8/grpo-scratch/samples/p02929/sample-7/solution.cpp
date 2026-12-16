#include <iostream>
#include <vector>
#include <string>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N;
    cin >> N;
    string S;
    cin >> S;

    // Count the number of 'B's in the string
    int B_count = 0;
    for (char c : S) {
        if (c == 'B') B_count++;
    }

    // If the number of 'B's is odd, it's impossible to make all squares white
    if (B_count % 2 != 0) {
        cout << 0 << endl;
        return 0;
    }

    // Number of segments of 'B's
    int segments = 0;
    for (int i = 0; i < S.size(); ++i) {
        if (S[i] == 'B') {
            int j = i;
            while (j < S.size() && S[j] == 'B') j++;
            segments++;
            i = j - 1;
        }
    }

    // If the number of segments is not equal to N, it's impossible
    if (segments != N) {
        cout << 0 << endl;
        return 0;
    }

    // Dynamic programming to count the number of ways
    vector<vector<int>> dp(N + 1, vector<int>(N + 1, 0));
    dp[0][0] = 1;

    for (int i = 0; i < segments; ++i) {
        for (int j = 0; j <= N; ++j) {
            if (dp[i][j] == 0) continue;
            // Do not invert the current segment
            dp[i + 1][j] = (dp[i + 1][j] + dp[i][j]) % MOD;
            // Invert the current segment (which takes one operation)
            if (j + 1 <= N) {
                dp[i + 1][j + 1] = (dp[i + 1][j + 1] + dp[i][j]) % MOD;
            }
        }
    }

    // The result is the number of ways to use exactly N operations
    cout << dp[segments][N] << endl;

    return 0;
}
