#include <cstdio>
#include <vector>
#include <algorithm>

int main() {
    int n, m;
    while (scanf("%d %d", &n, &m) == 2 && n + m > 0) {
        std::vector<int> taro(n), hanako(m);
        for (int i = 0; i < n; ++i) {
            scanf("%d", &taro[i]);
        }
        for (int i = 0; i < m; ++i) {
            scanf("%d", &hanako[i]);
        }

        int sum_taro = 0, sum_hanako = 0;
        for (int i = 0; i < n; ++i) {
            sum_taro += taro[i];
        }
        for (int i = 0; i < m; ++i) {
            sum_hanako += hanako[i];
        }

        int diff = sum_taro - sum_hanako;
        std::sort(taro.begin(), taro.end());
        std::sort(hanako.begin(), hanako.end());

        bool found = false;
        int min_sum = 201;
        int card_taro = -1, card_hanako = -1;

        for (int i = 0; i < n; ++i) {
            int target = diff + taro[i];
            auto it = std::lower_bound(hanako.begin(), hanako.end(), target);
            if (it != hanako.end() && *it == target) {
                int sum = taro[i] + *it;
                if (!found || sum < min_sum) {
                    found = true;
                    min_sum = sum;
                    card_taro = taro[i];
                    card_hanako = *it;
                }
            }
        }

        if (found) {
            printf("%d %d\n", card_taro, card_hanako);
        } else {
            printf("-1\n");
        }
    }
    return 0;
}
