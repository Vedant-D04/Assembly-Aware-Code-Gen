#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n, m;
    while (std::cin >> n >> m && n != 0 && m != 0) {
        std::vector<int> taro(n), hanako(m);
        int sum_taro = 0, sum_hanako = 0;
        
        for (int i = 0; i < n; ++i) {
            std::cin >> taro[i];
            sum_taro += taro[i];
        }
        for (int i = 0; i < m; ++i) {
            std::cin >> hanako[i];
            sum_hanako += hanako[i];
        }
        
        int diff = sum_taro - sum_hanako;
        if (diff % 2 != 0) {
            std::cout << "-1\n";
            continue;
        }
        diff /= 2;
        
        bool found = false;
        int min_sum = 201;
        int taro_card = -1, hanako_card = -1;
        
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                int new_diff = taro[i] - hanako[j];
                if (new_diff == diff) {
                    if (taro[i] + hanako[j] < min_sum) {
                        min_sum = taro[i] + hanako[j];
                        taro_card = taro[i];
                        hanako_card = hanako[j];
                    }
                    found = true;
                }
            }
        }
        
        if (found) {
            std::cout << taro_card << " " << hanako_card << "\n";
        } else {
            std::cout << "-1\n";
        }
    }
    return 0;
}
