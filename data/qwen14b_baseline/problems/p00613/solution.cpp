#include <iostream>
#include <vector>
#include <numeric>

int main() {
    int K;
    while (std::cin >> K) {
        if (K == 0) break;
        
        std::vector<int> sums(K * (K - 1) / 2);
        for (int i = 0; i < K * (K - 1) / 2; ++i) {
            std::cin >> sums[i];
        }
        
        // Calculate the total sales quantity
        int total_sales = 0;
        for (int i = 0; i < K; ++i) {
            int sum = 0;
            for (int j = 0; j < K - 1; ++j) {
                sum += sums[j];
            }
            total_sales += sum;
            // Remove the first element and shift the rest
            sums.erase(sums.begin());
        }
        
        std::cout << total_sales / 2 << std::endl;
    }
    return 0;
}
