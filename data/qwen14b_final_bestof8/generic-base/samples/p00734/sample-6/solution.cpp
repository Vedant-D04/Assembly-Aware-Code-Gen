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
        
        sort(taro.begin(), taro.end());
        sort(hanako.begin(), hanako.end());
        
        int sum_taro = accumulate(taro.begin(), taro.end(), 0);
        int sum_hanako = accumulate(hanako.begin(), hanako.end(), 0);
        
        int diff = sum_taro - sum_hanako;
        bool found = false;
        int card_taro = -1, card_hanako = -1;
        
        for (int i = 0; i < n; ++i) {
            int need = taro[i] + diff / 2;
            auto it = lower_bound(hanako.begin(), hanako.end(), need);
            if (it != hanako.end() && *it == need) {
                if (!found || taro[i] + *it < card_taro + card_hanako) {
                    card_taro = taro[i];
                    card_hanako = *it;
                    found = true;
                }
            }
        }
        
        if (found) cout << card_taro << " " << card_hanako << "\n";
        else cout << "-1\n";
    }
    return 0;
}
