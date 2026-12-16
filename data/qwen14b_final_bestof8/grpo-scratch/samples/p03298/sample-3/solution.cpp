#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

typedef unsigned long long ull;

// Function to count the number of valid ways to paint the string
ull countWays(int N, const string& S) {
    int len = 2 * N;
    vector<unordered_map<string, ull>> dp(N + 1, unordered_map<string, ull>());

    // Base case: empty prefix and suffix
    dp[0][""] = 1;

    for (int i = 0; i < len; ++i) {
        char c = S[i];
        for (const auto& [suffix, count] : dp[i % N]) {
            if (suffix.size() == N) {
                continue;
            }
            string newSuffix = suffix + c;
            dp[(i + 1) % N][newSuffix] += count;
        }
    }

    ull result = 0;
    for (const auto& [suffix, count] : dp[N % N]) {
        string reversedSuffix = string(suffix.rbegin(), suffix.rend());
        result += count * dp[N % N][reversedSuffix];
    }

    return result;
}

int main() {
    int N;
    cin >> N;
    string S;
    cin >> S;
    cout << countWays(N, S) << endl;
    return 0;
}
