#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    while (cin >> n >> m && n != 0 && m != 0) {
        vector<int> taro(n), hanako(m);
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

        sort(taro.begin(), taro.end());
        sort(hanako.begin(), hanako.end());

        bool found = false;
        for (int i = 0; i < n; ++i) {
            int target = taro[i] - diff;
            auto it = lower_bound(hanako.begin(), hanako.end(), target);
            if (it != hanako.end() && *it == target) {
                cout << taro[i] << ' ' << *it << '\n';
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "-1\n";
        }
    }

    return 0;
}
