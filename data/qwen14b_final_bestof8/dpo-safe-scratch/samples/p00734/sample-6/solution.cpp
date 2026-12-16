#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n, m;
    while (cin >> n >> m) {
        if (n == 0 && m == 0) break;
        
        vector<int> taro(n), hanako(m);
        for (int i = 0; i < n; ++i) cin >> taro[i];
        for (int i = 0; i < m; ++i) cin >> hanako[i];
        
        int total_taro = accumulate(taro.begin(), taro.end(), 0);
        int total_hanako = accumulate(hanako.begin(), hanako.end(), 0);
        
        if (total_taro == total_hanako) {
            cout << "-1" << endl;
            continue;
        }
        
        int diff = abs(total_taro - total_hanako);
        sort(taro.begin(), taro.end());
        sort(hanako.begin(), hanako.end());
        
        int min_sum = INT_MAX;
        int card_taro = -1, card_hanako = -1;
        
        for (int i = 0; i < n; ++i) {
            int target = taro[i] - diff;
            auto it = lower_bound(hanako.begin(), hanako.end(), target);
            
            if (it != hanako.end() && *it == target) {
                int sum = taro[i] + *it;
                if (sum < min_sum) {
                    min_sum = sum;
                    card_taro = taro[i];
                    card_hanako = *it;
                }
            }
            
            target = taro[i] + diff;
            it = lower_bound(hanako.begin(), hanako.end(), target);
            
            if (it != hanako.end() && *it == target) {
                int sum = taro[i] + *it;
                if (sum < min_sum) {
                    min_sum = sum;
                    card_taro = taro[i];
                    card_hanako = *it;
                }
            }
        }
        
        if (card_taro == -1 || card_hanako == -1) {
            cout << "-1" << endl;
        } else {
            cout << card_taro << " " << card_hanako << endl;
        }
    }
    return 0;
}
