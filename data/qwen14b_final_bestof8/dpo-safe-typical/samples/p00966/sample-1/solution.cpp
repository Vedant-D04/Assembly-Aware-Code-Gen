#include <bits/stdc++.h>
using namespace std;

inline int find_left_most_pos(const vector<int>& y, const vector<int>& h, int p) {
    while (true) {
        int i = upper_bound(y.begin(), y.end(), p) - y.begin() - 1;
        if (i < 0 || h[i] == 0) break;
        p -= ((p - y[i]) / (y[i] - h[i]) + 1) * (y[i] - h[i]);
    }
    return p;
}

int main() {
    int n, a, b, q; cin >> n >> a >> b >> q;
    vector<int> x(a);
    vector<char> c(a);
    for(int i = 0; i < a; ++i) {
        cin >> x[i] >> c[i];
    }
    vector<int> y(b), h(b);
    for(int i = 0; i < b; ++i) {
        cin >> y[i] >> h[i];
    }

    map<int, char> ans;
    for(int i = 0; i < a; ++i) {
        ans[find_left_most_pos(y, h, x[i])] = c[i];
    }

    while(q--) {
        int z; cin >> z;
        z = find_left_most_pos(y, h, z);
        cout << (ans.count(z) ? ans[z] : '?');
    }
    cout << endl;
}
