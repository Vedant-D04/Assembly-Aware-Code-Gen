#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> prices(N);
    for(int &price : prices) {
        std::cin >> price;
    }
    std::sort(prices.begin(), prices.end(), std::greater<int>());
    prices[0] /= 2;
    int total = 0;
    for(int price : prices) {
        total += price;
    }
    std::cout << total;
    return 0;
}
