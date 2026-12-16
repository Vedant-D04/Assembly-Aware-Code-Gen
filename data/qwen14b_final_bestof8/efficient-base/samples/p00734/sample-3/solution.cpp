#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    while (cin >> n >> m && (n != 0 || m != 0)) {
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
        if (diff % 2 != 0) {
            cout << "-1\n";
            continue;
        }
        diff /= 2;

        bool found = false;
        int min_pair_sum = 201; // Max possible score + 1
        int taro_card = -1;
        int hanako_card = -1;

        for (int t : taro) {
            for (int h : hanako) {
                if (t - h == diff) {
                    if (t + h < min_pair_sum) {
                        min_pair_sum = t + h;
                        taro_card = t;
                        hanako_card = h;
                        found = true;
                    }
                }
            }
        }

        if (found) {
            cout << taro_card << " " << hanako_card << "\n";
        } else {
            cout << "-1\n";
        }
    }

    return 0;
}
