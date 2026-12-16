#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n, m;
    while (cin >> n >> m && n != 0) {
        vector<int> taro(n), hanako(m);
        for (int i = 0; i < n; ++i) cin >> taro[i];
        for (int i = 0; i < m; ++i) cin >> hanako[i];

        // Sort both vectors to easily find the closest pairs
        sort(taro.begin(), taro.end());
        sort(hanako.begin(), hanako.end());

        int min_diff = INT_MAX;
        pair<int, int> result(-1, -1);

        // Try to find the closest pair
        for (int i = 0, j = 0; i < n && j < m; ++i) {
            int diff = abs(taro[i] - hanako[j]);
            if (diff < min_diff) {
                min_diff = diff;
                result = {taro[i], hanako[j]};
            }
        }

        cout << result.first << " " << result.second << endl;
    }

    return 0;
}
