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
        if (diff % 2 != 0) {
            cout << "-1\n";
            continue;
        }
        diff /= 2;

        bool found = false;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (taro[i] - hanako[j] == diff) {
                    cout << taro[i] << " " << hanako[j] << "\n";
                    found = true;
                    break;
                }
            }
            if (found) break;
        }

        if (!found) {
            cout << "-1\n";
        }
    }
    return 0;
}
