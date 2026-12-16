#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    while (cin >> n >> m) {
        if (n == 0 && m == 0) break;

        vector<int> taro(n);
        vector<int> hanako(m);
        for (int i = 0; i < n; ++i) {
            cin >> taro[i];
        }
        for (int i = 0; i < m; ++i) {
            cin >> hanako[i];
        }

        int total_taro = accumulate(taro.begin(), taro.end(), 0);
        int total_hanako = accumulate(hanako.begin(), hanako.end(), 0);

        int diff = total_taro - total_hanako;

        // If the difference is already zero, no need to exchange
        if (diff == 0) {
            cout << "-1\n";
            continue;
        }

        // Sort both arrays to use two-pointer technique
        sort(taro.begin(), taro.end());
        sort(hanako.begin(), hanako.end());

        int min_sum = INT_MAX;
        int result_taro = -1, result_hanako = -1;

        // Two-pointer technique to find the smallest sum pair
        int i = 0, j = 0;
        while (i < n && j < m) {
            int current_diff = taro[i] - hanako[j];
            if (current_diff == diff / 2) {
                int current_sum = taro[i] + hanako[j];
                if (current_sum < min_sum) {
                    min_sum = current_sum;
                    result_taro = taro[i];
                    result_hanako = hanako[j];
                }
                ++i;
            } else if (current_diff < diff / 2) {
                ++i;
            } else {
                ++j;
            }
        }

        if (result_taro == -1 || result_hanako == -1) {
            cout << "-1\n";
        } else {
            cout << result_taro << " " << result_hanako << "\n";
        }
    }

    return 0;
}
