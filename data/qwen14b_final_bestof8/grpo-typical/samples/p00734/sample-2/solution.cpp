#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n, m;
    while (cin >> n >> m && (n || m)) {
        vector<int> taro(n);
        vector<int> hana(m);
        
        int sum1 = 0;
        for (int i = 0; i < n; ++i) {
            cin >> taro[i];
            sum1 += taro[i];
        }
        
        int sum2 = 0;
        for (int i = 0; i < m; ++i) {
            cin >> hana[i];
            sum2 += hana[i];
        }
        
        int diff = sum2 - sum1;
        if (diff % 2 != 0 || diff == 0) {
            cout << "-1\n";
            continue;
        }
        diff /= 2;
        
        sort(taro.begin(), taro.end());
        sort(hana.begin(), hana.end());
        
        bool found = false;
        int card1 = 0, card2 = 0;
        int min_sum = 102; // Since scores are <= 100, max possible sum is 200
        
        for (int i = 0; i < n; ++i) {
            int target = taro[i] + diff;
            auto it = lower_bound(hana.begin(), hana.end(), target);
            if (it != hana.end() && *it == target) {
                int current_sum = taro[i] + *it;
                if (current_sum < min_sum) {
                    min_sum = current_sum;
                    card1 = taro[i];
                    card2 = *it;
                    found = true;
                }
            }
        }
        
        if (found) {
            cout << card1 << " " << card2 << "\n";
        } else {
            cout << "-1\n";
        }
    }
    return 0;
}
