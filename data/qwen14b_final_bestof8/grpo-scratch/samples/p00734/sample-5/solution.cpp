#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    int n, m;
    while (cin >> n >> m && (n != 0 || m != 0)) {
        vector<int> taro(n);
        vector<int> hanako(m);
        for (int i = 0; i < n; ++i) {
            cin >> taro[i];
        }
        for (int i = 0; i < m; ++i) {
            cin >> hanako[i];
        }

        int sum_taro = accumulate(taro.begin(), taro.end(), 0);
        int sum_hanako = accumulate(hanako.begin(), hanako.end(), 0);

        int diff = sum_taro - sum_hanako;

        // If the difference is odd, it's impossible to make the sums equal
        if (diff % 2 != 0) {
            cout << "-1\n";
            continue;
        }

        int target_diff = diff / 2;
        int min_pair_sum = INT_MAX;
        pair<int, int> result;

        // Sort both arrays to use two-pointer technique
        sort(taro.begin(), taro.end());
        sort(hanako.begin(), hanako.end());

        // Use two-pointer technique to find the pair with the smallest sum
        int i = 0, j = m - 1;
        while (i < n && j >= 0) {
            int current_diff = taro[i] - hanako[j];
            if (current_diff == target_diff) {
                if (taro[i] + hanako[j] < min_pair_sum) {
                    min_pair_sum = taro[i] + hanako[j];
                    result = {taro[i], hanako[j]};
                }
                ++i;
                --j;
            } else if (current_diff < target_diff) {
                ++i;
            } else {
                --j;
            }
        }

        if (min_pair_sum == INT_MAX) {
            cout << "-1\n";
        } else {
            cout << result.first << " " << result.second << "\n";
        }
    }
    return 0;
}
