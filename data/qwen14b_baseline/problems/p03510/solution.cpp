#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<pair<long long, long long>> beasts(N);
    for(int i = 0; i < N; ++i) {
        cin >> beasts[i].first >> beasts[i].second;
    }
    
    // Sort beasts by their positions
    sort(beasts.begin(), beasts.end());
    
    // Calculate prefix sums of scores
    vector<long long> prefix_sum(N + 1, 0);
    for(int i = 0; i < N; ++i) {
        prefix_sum[i + 1] = prefix_sum[i] + beasts[i].second;
    }
    
    long long max_profit = 0;
    
    // Iterate over all possible ranges [L, R]
    for(int i = 0; i < N; ++i) {
        for(int j = i; j < N; ++j) {
            long long L = beasts[i].first;
            long long R = beasts[j].first;
            long long profit = prefix_sum[j + 1] - prefix_sum[i] - (R - L);
            max_profit = max(max_profit, profit);
        }
    }
    
    cout << max_profit << endl;
    
    return 0;
}
