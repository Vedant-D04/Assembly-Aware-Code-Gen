#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, a, b, q; cin >> n >> a >> b >> q;
    vector<pair<int, char>> x(a);
    for(int i = 0; i < a; ++i) {
        cin >> x[i].first >> x[i].second;
    }
    vector<pair<int, int>> y(b);
    for(int i = 0; i < b; ++i) {
        cin >> y[i].first >> y[i].second;
    }

    auto find_left_most_pos = [&] (int p) {
        for(int i = b - 1; i >= 0; --i) {
            if(p >= y[i].first && p < y[i].first + (y[i].second ? y[i].first - y[i].second : n + 1 - y[i].first)) {
                p = y[i].second + p - y[i].first;
            }
        }
        return p;
    };

    map<int, char> ans;
    for(auto& [pos, ch] : x) {
        ans[find_left_most_pos(pos)] = ch;
    }

    while(q--) {
        int z; cin >> z;
        z = find_left_most_pos(z);
        cout << (ans.count(z) ? ans[z] : '?');
    }
    cout << endl;
}
