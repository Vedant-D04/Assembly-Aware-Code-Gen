#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    int n, m;
    while (cin >> n >> m && (n || m)) {
        vector<int> taro(n), hanako(m);
        for (int i = 0; i < n; ++i) {
            cin >> taro[i];
        }
        for (int i = 0; i < m; ++i) {
            cin >> hanako[i];
        }

        int total_taro = accumulate(taro.begin(), taro.end(), 0);
        int total_hanako = accumulate(hanako.begin(), hanako.end(), 0);

        int diff = abs(total_taro - total_hanako);
        int result = INT_MAX;
        int card_taro = -1, card_hanako = -1;

        sort(taro.begin(), taro.end());
        sort(hanako.begin(), hanako.end());

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                int new_diff = abs((total_taro - taro[i] + hanako[j]) - (total_hanako - hanako[j] + taro[i]));
                if (new_diff == 0 && taro[i] + hanako[j] < result) {
                    result = taro[i] + hanako[j];
                    card_taro = taro[i];
                    card_hanako = hanako[j];
                } else if (new_diff < diff) {
                    diff = new_diff;
                    card_taro = taro[i];
                    card_hanako = hanako[j];
                }
            }
        }

        if (card_taro == -1) {
            cout << "-1\n";
        } else {
            cout << card_taro << " " << card_hanako << "\n";
        }
    }
    return 0;
}
