#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, a, b, q;
    cin >> n >> a >> b >> q;
    
    vector<int> x(a);
    vector<char> c(a);
    for(int i = 0; i < a; ++i) {
        cin >> x[i] >> c[i];
    }
    
    vector<int> y(b);
    vector<int> h(b);
    for(int i = 0; i < b; ++i) {
        cin >> y[i] >> h[i];
    }

    auto find_left_most_pos = [&] (int p) {
        int i = upper_bound(begin(y), end(y), p) - begin(y) - 1;
        while(i >= 0 && h[i] != 0) {
            p -= ((p - y[i]) / (y[i] - h[i]) + 1) * (y[i] - h[i]);
            i = upper_bound(begin(y), end(y), p) - begin(y) - 1;
        }
        return p;
    };

    map<int, char> ans;
    for(int i = 0; i < a; ++i) {
        ans[find_left_most_pos(x[i])] = c[i];
    }

    vector<int> query(q);
    for(int i = 0; i < q; ++i) {
        cin >> query[i];
        query[i] = find_left_most_pos(query[i]);
    }

    for(int z : query) {
        cout << (ans.count(z) ? ans[z] : '?');
    }
    cout << endl;
}
