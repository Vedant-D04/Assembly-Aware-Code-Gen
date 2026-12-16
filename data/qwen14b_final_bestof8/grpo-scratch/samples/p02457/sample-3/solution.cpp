#include <iostream>
#include <set>
#include <vector>

using namespace std;

int main() {
    int q;
    cin >> q;

    set<int> S;

    for (int i = 0; i < q; ++i) {
        int operation;
        cin >> operation;

        if (operation == 0) {
            int x;
            cin >> x;
            S.insert(x);
            cout << S.size() << endl;
        } else if (operation == 1) {
            int x;
            cin >> x;
            cout << S.count(x) << endl;
        } else if (operation == 2) {
            int x;
            cin >> x;
            S.erase(x);
        } else if (operation == 3) {
            int L, R;
            cin >> L >> R;
            auto start = S.lower_bound(L);
            auto end = S.upper_bound(R);
            for (auto it = start; it != end; ++it) {
                cout << *it << endl;
            }
        }
    }

    return 0;
}
