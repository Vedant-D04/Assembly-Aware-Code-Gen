#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    while (true) {
        int n, m;
        cin >> n >> m;
        if (n == 0 && m == 0) break;

        vector<int> taro(n), hanako(m);
        for (int i = 0; i < n; ++i) cin >> taro[i];
        for (int i = 0; i < m; ++i) cin >> hanako[i];

        int total_taro = 0, total_hanako = 0;
        for (int score : taro) total_taro += score;
        for (int score : hanako) total_hanako += score;

        int diff = total_taro - total_hanako;
        if (diff % 2 != 0) {
            cout << "-1\n";
            continue;
        }

        diff /= 2;

        // Sort the vectors to use binary search
        sort(taro.begin(), taro.end());
        sort(hanako.begin(), hanako.end());

        bool found = false;
        for (int i = 0; i < n; ++i) {
            int target = taro[i] - diff;
            if (binary_search(hanako.begin(), hanako.end(), target)) {
                cout << taro[i] << " " << target << "\n";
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
