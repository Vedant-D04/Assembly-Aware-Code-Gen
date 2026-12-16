#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    while (true) {
        int n, m;
        cin >> n >> m;
        if (n == 0 && m == 0) break;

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

        // If the difference is odd, it's impossible to make them equal by swapping
        if (diff % 2 != 0) {
            cout << "-1\n";
            continue;
        }

        diff /= 2; // We need to adjust this much by swapping

        // Sort both arrays to use two-pointer technique
        sort(taro.begin(), taro.end());
        sort(hanako.begin(), hanako.end());

        int i = 0, j = 0;
        bool found = false;
        int min_sum = INT_MAX;
        int card_taro = -1, card_hanako = -1;

        while (i < n && j < m) {
            int current_diff = taro[i] - hanako[j];
            if (current_diff == diff) {
                found = true;
                if (taro[i] + hanako[j] < min_sum) {
                    min_sum = taro[i] + hanako[j];
                    card_taro = taro[i];
                    card_hanako = hanako[j];
                }
                ++i;
                ++j;
            } else if (current_diff < diff) {
                ++i;
            } else {
                ++j;
            }
        }

        if (found) {
            cout << card_taro << " " << card_hanako << "\n";
        } else {
            cout << "-1\n";
        }
    }

    return 0;
}
