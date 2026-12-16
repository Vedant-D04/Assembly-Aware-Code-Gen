#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n, m;
    while (cin >> n >> m) {
        if (n == 0 && m == 0) break;
        
        vector<int> taro(n);
        vector<int> hanako(m);
        
        for (int i = 0; i < n; ++i) cin >> taro[i];
        for (int i = 0; i < m; ++i) cin >> hanako[i];
        
        int sum_taro = 0;
        int sum_hanako = 0;
        for (int i = 0; i < n; ++i) sum_taro += taro[i];
        for (int i = 0; i < m; ++i) sum_hanako += hanako[i];
        
        if ((sum_taro + sum_hanako) % 2 != 0) {
            cout << "-1\n";
            continue;
        }
        
        int target = (sum_taro + sum_hanako) / 2;
        
        bool found = false;
        int min_diff = 1e9;
        int card_taro = -1;
        int card_hanako = -1;
        
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                int diff = abs((sum_taro - taro[i] + hanako[j]) - (sum_hanako - hanako[j] + taro[i]));
                if (diff < min_diff || (diff == min_diff && (taro[i] + hanako[j] < card_taro + card_hanako))) {
                    min_diff = diff;
                    card_taro = taro[i];
                    card_hanako = hanako[j];
                }
            }
        }
        
        if (card_taro == -1) {
            cout << "-1\n";
        } else {
            cout << card_taro << " " << card_hanako << "\n";
        }
    }
    return 0;
}
