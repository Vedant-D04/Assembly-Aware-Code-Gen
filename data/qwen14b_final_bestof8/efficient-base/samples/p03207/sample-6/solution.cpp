#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    scanf("%d", &N);
    
    vector<int> prices(N);
    for (int i = 0; i < N; ++i) {
        scanf("%d", &prices[i]);
    }
    
    // Find the maximum price
    int max_price = *max_element(prices.begin(), prices.end());
    
    // Calculate the total cost
    int total_cost = 0;
    for (int price : prices) {
        total_cost += price;
    }
    
    // Apply the discount to the maximum price
    total_cost -= max_price / 2;
    
    printf("%d\n", total_cost);
    
    return 0;
}
