#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, a, b, q; cin >> n >> a >> b >> q;
    vector<pair<int, char>> x(a);
    vector<pair<int, int>> y(b);
    
    for(int i = 0; i < a; ++i) {
        cin >> x[i].first >> x[i].second;
    }
    for(int i = 0; i < b; ++i) {
        cin >> y[i].first >> y[i].second;
    }

    auto find_left_most_pos = [&] (int p) {
        int i = upper_bound(begin(y), end(y), p) - begin(y) - 1;
        while(i >= 0 && y[i].second != 0) {
            p -= ((p - y[i].first) / (y[i].first - y[i].second) + 1) * (y[i].first - y[i].second);
            i = upper_bound(begin(y), end(y), p) - begin(y) - 1;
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

    return 0;
}
