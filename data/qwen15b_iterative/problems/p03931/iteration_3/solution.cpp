#include <iostream>
#include <vector>
#include <algorithm>

const int MOD = 1000000007;
int dp[1 << 10];

void init() {
    memset(dp, -1, sizeof(dp)); // Initialize all elements to -1
}

// Helper function to find the maximum value in a vector
int max_value(const vector<int>& vec) {
    return *max_element(vec.begin(), vec.end());
}

// Helper function to find the minimum value in a vector
int min_value(const vector<int>& vec) {
    return *min_element(vec.begin(), vec.end());
}

// Helper function to generate all subsets of a vector
vector<vector<int>> generate_subsets(const vector<int>& vec) {
    vector<vector<int>> subsets;
    int n = vec.size();
    for (int i = 0; i < (1 << n); ++i) {
        vector<int> subset;
        for (int j = 0; j < n; ++j) {
            if ((i & (1 << j)) != 0) {
                subset.push_back(vec[j]);
            }
        }
        subsets.push_back(subset);
    }
    return subsets;
}

// Main function to solve the problem
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    init();

    // Generate all subsets of the array 'a'
    vector<vector<int>> subsets = generate_subsets(a);

    // Calculate the maximum and minimum values in each subset
    vector<pair<int, int>> subset_max_min(subsets.size());
    for (size_t i = 0; i < subsets.size(); ++i) {
        subset_max_min[i].first = max_value(subsets[i]);
        subset_max_min[i].second = min_value(subsets[i]);
    }

    // Sort the subsets based on their maximum and minimum values
    sort(subset_max_min.begin(), subset_max_min.end());

    // Count the number of valid subsets
    int ans = 0;
    for (size_t i = 0; i < subset_max_min.size(); ++i) {
        if (subset_max_min[i].first <= k && subset_max_min[i].second >= k) {
            ans = (ans + 1) % MOD;
        }
    }

    cout << ans << endl;

    return 0;
}
