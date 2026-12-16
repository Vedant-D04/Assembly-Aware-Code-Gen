#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    set<int> S;
    int q;
    cin >> q;

    while (q--) {
        int type;
        cin >> type;
        if (type == 0) {
            int x;
            cin >> x;
            S.insert(x);
            cout << S.size() << "\n";
        } else if (type == 1) {
            int x;
            cin >> x;
            if (S.find(x) != S.end()) {
                cout << "1\n";
            } else {
                cout << "0\n";
            }
        } else if (type == 2) {
            int x;
            cin >> x;
            S.erase(x);
        } else if (type == 3) {
            int L, R;
            cin >> L >> R;
            auto it1 = S.lower_bound(L);
            auto it2 = S.upper_bound(R);
            for (auto it = it1; it != it2; ++it) {
                cout << *it << "\n";
            }
        }
    }

    return 0;
}
