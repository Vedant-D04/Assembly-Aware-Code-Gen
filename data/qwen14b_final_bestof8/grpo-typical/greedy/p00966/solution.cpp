#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, a, b, q; cin >> n >> a >> b >> q;
    vector<pair<int, char>> fixed_positions(a);
    vector<pair<int, int>> duplicate_substrings(b);

    for(int i = 0; i < a; ++i) {
        cin >> fixed_positions[i].first >> fixed_positions[i].second;
    }
    for(int i = 0; i < b; ++i) {
        cin >> duplicate_substrings[i].first >> duplicate_substrings[i].second;
    }

    auto find_left_most_pos = [&] (int p) {
        while(true) {
            const int i = upper_bound(duplicate_substrings.begin(), duplicate_substrings.end(), p, 
                [](int val, const pair<int, int>& p) { return val < p.first; }) - duplicate_substrings.begin() - 1;
            if(i < 0 || duplicate_substrings[i].second == 0) break;
            p -= ((p - duplicate_substrings[i].first) / (duplicate_substrings[i].first - duplicate_substrings[i].second) + 1) * (duplicate_substrings[i].first - duplicate_substrings[i].second);
        }
        return p;
    };

    map<int, char> ans;
    for(const auto& [pos, ch] : fixed_positions) {
        ans[find_left_most_pos(pos)] = ch;
    }

    while(q--) {
        int z; cin >> z;
        z = find_left_most_pos(z);
        cout << (ans.count(z) ? ans[z] : '?');
    }
    cout << endl;
}
