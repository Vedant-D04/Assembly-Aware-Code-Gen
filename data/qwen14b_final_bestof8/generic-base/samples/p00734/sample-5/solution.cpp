#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    int n, m;
    while (cin >> n >> m && (n || m)) {
        vector<int> taro(n), hanako(m);
        for (int i = 0; i < n; ++i) cin >> taro[i];
        for (int i = 0; i < m; ++i) cin >> hanako[i];

        int sum_taro = 0, sum_hanako = 0;
        for (int score : taro) sum_taro += score;
        for (int score : hanako) sum_hanako += score;

        int diff = sum_taro - sum_hanako;
        if (diff % 2 != 0) {
            cout << "-1\n";
            continue;
        }
        diff /= 2;

        sort(taro.begin(), taro.end());
        sort(hanako.begin(), hanako.end());

        bool found = false;
        int min_pair_sum = INT_MAX;
        int t_card = -1, h_card = -1;

        for (int t = 0; t < n; ++t) {
            int target = taro[t] - diff;
            auto it = lower_bound(hanako.begin(), hanako.end(), target);
            if (it != hanako.end() && *it == target) {
                if (taro[t] + *it < min_pair_sum) {
                    min_pair_sum = taro[t] + *it;
                    t_card = taro[t];
                    h_card = *it;
                    found = true;
                }
            }
        }

        if (found) cout << t_card << " " << h_card << "\n";
        else cout << "-1\n";
    }
    return 0;
}
