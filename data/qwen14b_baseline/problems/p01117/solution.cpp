#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n, m;
    while (std::cin >> n >> m) {
        if (n == 0 && m == 0) break;
        
        std::vector<std::vector<int>> scores(m, std::vector<int>(n));
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                std::cin >> scores[i][j];
            }
        }
        
        std::vector<int> total_scores(n, 0);
        for (int j = 0; j < n; ++j) {
            for (int i = 0; i < m; ++i) {
                total_scores[j] += scores[i][j];
            }
        }
        
        int max_total_score = *std::max_element(total_scores.begin(), total_scores.end());
        std::cout << max_total_score << std::endl;
    }
    return 0;
}
