#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    set<int> S;

    while (q--) {
        int op;
        cin >> op;
        if (op == 0) {
            int x;
            cin >> x;
            S.insert(x);
            cout << S.size() << '\n';
        } else if (op == 1) {
            int x;
            cin >> x;
            cout << (S.count(x) ? 1 : 0) << '\n';
        } else if (op == 2) {
            int x;
            cin >> x;
            S.erase(x);
        } else if (op == 3) {
            int L, R;
            cin >> L >> R;
            auto it1 = S.lower_bound(L);
            auto it2 = S.upper_bound(R);
            for (auto it = it1; it != it2; ++it) {
                cout << *it << '\n';
            }
        }
    }

    return 0;
}
