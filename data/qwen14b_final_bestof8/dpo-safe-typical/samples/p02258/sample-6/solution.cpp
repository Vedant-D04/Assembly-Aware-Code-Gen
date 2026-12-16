#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    int n;
    cin >> n;
    
    long long max_profit = INT_MIN;
    long long min_rate = INT_MAX;
    
    for(int i = 0; i < n; ++i) {
        long long rate;
        cin >> rate;
        
        if(rate < min_rate) {
            min_rate = rate;
        }
        
        long long current_profit = rate - min_rate;
        if(current_profit > max_profit) {
            max_profit = current_profit;
        }
    }

    cout << max_profit << '\n';
    return 0;
}
