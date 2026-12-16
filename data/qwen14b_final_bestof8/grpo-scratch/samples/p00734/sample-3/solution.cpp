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

        vector<int> taro(n), hanako(m);
        int sum_taro = 0, sum_hanako = 0;

        for (int i = 0; i < n; ++i) {
            cin >> taro[i];
            sum_taro += taro[i];
        }
        for (int i = 0; i < m; ++i) {
            cin >> hanako[i];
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
        for (int t : taro) {
            auto it = lower_bound(hanako.begin(), hanako.end(), t - diff);
            if (it != hanako.end() && *it == t - diff) {
                cout << t << " " << *it << "\n";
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
