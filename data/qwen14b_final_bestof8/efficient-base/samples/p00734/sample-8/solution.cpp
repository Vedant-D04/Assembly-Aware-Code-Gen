#include <cstdio>
#include <vector>
#include <algorithm>
#include <unordered_map>

int main() {
    int n, m;
    while (scanf("%d %d", &n, &m) == 2 && n + m > 0) {
        std::vector<int> taro(n), hanako(m);
        for (int i = 0; i < n; ++i) scanf("%d", &taro[i]);
        for (int i = 0; i < m; ++i) scanf("%d", &hanako[i]);

        int sum_taro = 0, sum_hanako = 0;
        for (int i = 0; i < n; ++i) sum_taro += taro[i];
        for (int i = 0; i < m; ++i) sum_hanako += hanako[i];

        if ((sum_taro + sum_hanako) % 2 != 0) {
            printf("-1\n");
            continue;
        }

        int target = (sum_taro + sum_hanako) / 2;
        int diff = target - sum_taro;

        std::unordered_map<int, int> diff_map;
        for (int i = 0; i < m; ++i) {
            if (diff_map.find(diff - hanako[i]) != diff_map.end()) {
                printf("%d %d\n", taro[diff_map[diff - hanako[i]]], hanako[i]);
                goto next_dataset;
            }
            diff_map[hanako[i]] = i;
        }

        for (int i = 0; i < n; ++i) {
            if (diff_map.find(taro[i] - diff) != diff_map.end()) {
                printf("%d %d\n", taro[i], hanako[diff_map[taro[i] - diff]]);
                goto next_dataset;
            }
        }

        printf("-1\n");
next_dataset:;
    }
    return 0;
}
