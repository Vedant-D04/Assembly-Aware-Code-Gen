#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int longestArithSeqLength(vector<int>& nums) {
    int n = nums.size();
    vector<unordered_map<int, int>> dp(n);
    int maxLength = 0;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < i; ++j) {
            int diff = nums[i] - nums[j];
            dp[i][diff] = dp[j].find(diff) != dp[j].end() ? dp[j][diff] + 1 : 2;
            maxLength = max(maxLength, dp[i][diff]);
        }
    }

    return maxLength;
}

int main() {
    int n;
    cin >> n;
    vector<int> nums(n);
    for (int i = 0; i < n; ++i) {
        cin >> nums[i];
    }

    cout << longestArithSeqLength(nums) << endl;

    return 0;
}
