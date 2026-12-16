#include <bits/stdc++.h>
using namespace std;

int main() {
    set<int> S;
    int q;
    cin >> q;
    for (int i = 0; i < q; ++i) {
        int t;
        cin >> t;
        if (t == 0) { // insert
            int x;
            cin >> x;
            S.insert(x);
            cout << S.size() << '\n';
        } else if (t == 1) { // find
            int x;
            cin >> x;
            cout << (S.count(x) ? 1 : 0) << '\n';
        } else if (t == 2) { // delete
            int x;
            cin >> x;
            S.erase(x);
        } else if (t == 3) { // dump
            int L, R;
            cin >> L >> R;
            for (auto it = S.lower_bound(L); it != S.end() && *it <= R; ++it) {
                cout << *it << '\n';
            }
        }
    }
    return 0;
}
