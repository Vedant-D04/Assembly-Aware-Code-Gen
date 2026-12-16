#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    while (true) {
        int n, m;
        cin >> n >> m;
        if (n == 0 && m == 0) break;

        vector<int> taro(n);
        vector<int> hanako(m);

        for (int i = 0; i < n; ++i) cin >> taro[i];
        for (int i = 0; i < m; ++i) cin >> hanako[i];

        sort(taro.begin(), taro.end());
        sort(hanako.rbegin(), hanako.rend());

        int min_diff = INT_MAX;
        pair<int, int> result(-1, -1);

        for (int i = 0; i < n; ++i) {
            int diff = abs(taro[i] - hanako[n - i - 1]);
            if (diff < min_diff) {
                min_diff = diff;
                result.first = taro[i];
                result.second = hanako[n - i - 1];
            }
        }

        cout << result.first << " " << result.second << endl;
    }

    return 0;
}
