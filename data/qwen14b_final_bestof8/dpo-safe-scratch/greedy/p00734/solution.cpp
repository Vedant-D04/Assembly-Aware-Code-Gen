#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

int main() {
    int n, m;
    while (cin >> n >> m && n != 0 && m != 0) {
        vector<int> taro(n);
        vector<int> hanako(m);
        
        for (int i = 0; i < n; ++i) {
            cin >> taro[i];
        }
        for (int i = 0; i < m; ++i) {
            cin >> hanako[i];
        }
        
        int sum_taro = accumulate(taro.begin(), taro.end(), 0);
        int sum_hanako = accumulate(hanako.begin(), hanako.end(), 0);
        
        int diff = sum_taro - sum_hanako;
        
        if (diff % 2 != 0) {
            cout << "-1\n";
            continue;
        }
        
        diff /= 2;
        
        sort(taro.begin(), taro.end());
        sort(hanako.begin(), hanako.end());
        
        bool found = false;
        int min_sum = INT_MAX;
        int card_taro = -1, card_hanako = -1;
        
        for (int i = 0; i < n; ++i) {
            int target = taro[i] - diff;
            auto it = lower_bound(hanako.begin(), hanako.end(), target);
            if (it != hanako.end() && *it == target) {
                int current_sum = taro[i] + *it;
                if (current_sum < min_sum) {
                    min_sum = current_sum;
                    card_taro = taro[i];
                    card_hanako = *it;
                    found = true;
                }
            }
        }
        
        if (found) {
            cout << card_taro << " " << card_hanako << "\n";
        } else {
            cout << "-1\n";
        }
    }
    
    return 0;
}
