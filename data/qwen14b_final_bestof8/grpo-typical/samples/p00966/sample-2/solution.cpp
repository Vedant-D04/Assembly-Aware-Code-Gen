#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, a, b, q; cin >> n >> a >> b >> q;
    vector<pair<int, char>> fixed_positions(a);
    for(int i = 0; i < a; ++i) {
        cin >> fixed_positions[i].first >> fixed_positions[i].second;
    }
    vector<pair<int, int>> substring_pairs(b);
    for(int i = 0; i < b; ++i) {
        cin >> substring_pairs[i].first >> substring_pairs[i].second;
    }

    vector<char> result(n + 1, '?');
    for(const auto& [pos, ch] : fixed_positions) {
        result[pos] = ch;
    }

    for(const auto& [y, h] : substring_pairs) {
        if(h == 0) continue;
        int len = y - h;
        for(int i = 0; i < len; ++i) {
            result[y + i] = result[h + i];
        }
    }

    while(q--) {
        int z; cin >> z;
        cout << result[z];
    }
    cout << endl;
}
