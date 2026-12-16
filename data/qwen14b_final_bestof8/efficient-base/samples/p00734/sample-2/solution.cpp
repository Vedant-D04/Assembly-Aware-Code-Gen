#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    while (cin >> n >> m && n > 0 && m > 0) {
        vector<int> taro(n);
        vector<int> hanako(m);
        for (int i = 0; i < n; ++i) {
            cin >> taro[i];
        }
        for (int i = 0; i < m; ++i) {
            cin >> hanako[i];
        }

        int sum_taro = 0, sum_hanako = 0;
        for (int i = 0; i < n; ++i) {
            sum_taro += taro[i];
        }
        for (int i = 0; i < m; ++i) {
            sum_hanako += hanako[i];
        }

        int diff = sum_taro - sum_hanako;
        bool found = false;
        int min_sum = 201; // max possible sum of two cards is 200

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                int new_diff = (taro[i] - hanako[j]) - (hanako[j] - taro[i]);
                if (new_diff == -diff) {
                    found = true;
                    int current_sum = taro[i] + hanako[j];
                    if (current_sum < min_sum) {
                        min_sum = current_sum;
                        cout << taro[i] << ' ' << hanako[j] << '\n';
                    }
                }
            }
        }

        if (!found) {
            cout << "-1\n";
        }
    }

    return 0;
}
