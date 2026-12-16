#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    set<int> s;

    for (int i = 0; i < q; ++i) {
        int type;
        cin >> type;

        if (type == 0) {
            int x;
            cin >> x;
            s.insert(x);
            cout << s.size() << '\n';
        } else if (type == 1) {
            int x;
            cin >> x;
            cout << (s.count(x) ? 1 : 0) << '\n';
        } else if (type == 2) {
            int x;
            cin >> x;
            s.erase(x);
        } else {
            int L, R;
            cin >> L >> R;
            auto lb = s.lower_bound(L);
            auto ub = s.upper_bound(R);
            for (auto it = lb; it != ub; ++it) {
                cout << *it << '\n';
            }
        }
    }

    return 0;
}
