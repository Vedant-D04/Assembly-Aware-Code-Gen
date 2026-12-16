#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> rates(n);
    for(int i = 0; i < n; ++i){
        cin >> rates[i];
    }

    long long min_rate = rates[0];
    long long max_profit = -1;

    for(int i = 1; i < n; ++i){
        if(rates[i] > min_rate){
            max_profit = max(max_profit, rates[i] - min_rate);
        }
        min_rate = min(min_rate, rates[i]);
    }

    cout << max_profit << endl;

    return 0;
}
