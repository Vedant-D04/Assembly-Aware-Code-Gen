#include <iostream>
#include <set>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    set<int> s;
    while (q--) {
        int op;
        cin >> op;
        if (op == 0) { // insert
            int x;
            cin >> x;
            s.insert(x);
            cout << s.size() << '\n';
        } else if (op == 1) { // find
            int x;
            cin >> x;
            cout << (s.count(x) ? 1 : 0) << '\n';
        } else if (op == 2) { // delete
            int x;
            cin >> x;
            s.erase(x);
        } else { // dump
            int L, R;
            cin >> L >> R;
            auto it1 = s.lower_bound(L);
            auto it2 = s.upper_bound(R);
            for (; it1 != it2; ++it1) {
                cout << *it1 << '\n';
            }
        }
    }

    return 0;
}
