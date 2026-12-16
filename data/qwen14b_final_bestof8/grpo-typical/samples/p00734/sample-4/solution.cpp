#include <iostream>
#include <vector>
#include <algorithm>

#define MAX 100

int main() {
    int n, m;
    std::vector<int> taro(MAX);
    std::vector<int> hana(MAX);

    while (std::cin >> n >> m && (n || m)) {
        int sum1 = 0;
        int sum2 = 0;

        for (int i = 0; i < n; ++i) {
            std::cin >> taro[i];
            sum1 += taro[i];
        }
        for (int i = 0; i < m; ++i) {
            std::cin >> hana[i];
            sum2 += hana[i];
        }

        int d = (sum2 - sum1 == 1) ? 1 : (sum2 - sum1) / 2;
        if ((sum2 - sum1) % 2 != 0 || d < 0) {
            std::cout << "-1\n";
            continue;
        }

        int min_sum = 201;
        int card1 = -1, card2 = -1;

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                int diff = taro[i] - hana[j];
                if (diff == d) {
                    int current_sum = taro[i] + hana[j];
                    if (current_sum < min_sum) {
                        min_sum = current_sum;
                        card1 = i;
                        card2 = j;
                    }
                }
            }
        }

        if (card1 == -1 || card2 == -1) {
            std::cout << "-1\n";
        } else {
            std::cout << taro[card1] << " " << hana[card2] << "\n";
        }
    }

    return 0;
}
