#include <iostream>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

int main() {
    int n, a, b, q;
    cin >> n >> a >> b >> q;

    vector<int> x(a);
    vector<char> c(a);
    for(int i = 0; i < a; ++i) {
        cin >> x[i] >> c[i];
    }

    vector<int> y(b), h(b);
    for(int i = 0; i < b; ++i) {
        cin >> y[i] >> h[i];
    }

    auto find_left_most_pos = [&] (int p) {
        for(int i = b - 1; i >= 0; --i) {
            if(p >= y[i]) {
                if(h[i] != 0) {
                    p -= ((p - y[i]) / (y[i] - h[i]) + 1) * (y[i] - h[i]);
                }
                break;
            }
        }
        return p;
    };

    map<int, char> ans;
    for(int i = 0; i < a; ++i) {
        ans[find_left_most_pos(x[i])] = c[i];
    }

    while(q--) {
        int z;
        cin >> z;
        z = find_left_most_pos(z);
        cout << (ans.count(z) ? ans[z] : '?');
    }
    cout << endl;

    return 0;
}
