#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, a, b, q; cin >> n >> a >> b >> q;
    vector<pair<int, char>> fixed_positions(a);
    vector<pair<int, int>> duplicate_pairs(b);

    for(int i = 0; i < a; ++i) {
        cin >> fixed_positions[i].first >> fixed_positions[i].second;
    }
    for(int i = 0; i < b; ++i) {
        cin >> duplicate_pairs[i].first >> duplicate_pairs[i].second;
    }

    auto find_left_most_pos = [&] (int p) {
        for(int i = b - 1; i >= 0; --i) {
            if(duplicate_pairs[i].second != 0 && duplicate_pairs[i].first <= p) {
                p -= ((p - duplicate_pairs[i].first) / (duplicate_pairs[i].first - duplicate_pairs[i].second) + 1) * (duplicate_pairs[i].first - duplicate_pairs[i].second);
            }
        }
        return p;
    };

    unordered_map<int, char> ans;
    for(auto& [pos, ch] : fixed_positions) {
        ans[find_left_most_pos(pos)] = ch;
    }

    while(q--) {
        int z; cin >> z;
        z = find_left_most_pos(z);
        cout << (ans.count(z) ? ans[z] : '?');
    }
    cout << endl;
}
