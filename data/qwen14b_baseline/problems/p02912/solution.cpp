#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<int> prices(N);
    for (int i = 0; i < N; ++i) {
        cin >> prices[i];
    }
    
    // Sort prices in descending order
    sort(prices.begin(), prices.end(), greater<int>());
    
    long long total_cost = 0;
    
    for (int i = 0; i < N; ++i) {
        int price = prices[i];
        int tickets_used = 0;
        
        // Use tickets to minimize the cost
        while (M > 0 && price / 2 > 0) {
            price /= 2;
            --M;
            ++tickets_used;
        }
        
        total_cost += price;
    }
    
    cout << total_cost << endl;
    
    return 0;
}
