#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(0);

    while (true) {
        int n, m;
        std::cin >> n >> m;
        if (n == 0 && m == 0) break;

        std::vector<int> taro(n);
        std::vector<int> hanako(m);
        for (int i = 0; i < n; ++i) std::cin >> taro[i];
        for (int i = 0; i < m; ++i) std::cin >> hanako[i];

        int total_taro = std::accumulate(taro.begin(), taro.end(), 0);
        int total_hanako = std::accumulate(hanako.begin(), hanako.end(), 0);

        int min_sum = 201; // Since each score is at most 100, the max possible sum of two scores is 200
        int best_taro_card = -1;
        int best_hanako_card = -1;

        for (int t : taro) {
            for (int h : hanako) {
                int new_total_taro = total_taro - t + h;
                int new_total_hanako = total_hanako - h + t;

                if (new_total_taro == new_total_hanako) {
                    int current_sum = t + h;
                    if (current_sum < min_sum) {
                        min_sum = current_sum;
                        best_taro_card = t;
                        best_hanako_card = h;
                    }
                }
            }
        }

        if (best_taro_card == -1 || best_hanako_card == -1) {
            std::cout << "-1\n";
        } else {
            std::cout << best_taro_card << " " << best_hanako_card << "\n";
        }
    }

    return 0;
}
