#include <iostream>
#include <set>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    set<int> S;
    int q;
    cin >> q;
    for (int i = 0; i < q; ++i) {
        int t;
        cin >> t;
        if (t == 0) {
            int x;
            cin >> x;
            S.insert(x);
            cout << S.size() << '\n';
        } else if (t == 1) {
            int x;
            cin >> x;
            cout << (S.count(x) ? 1 : 0) << '\n';
        } else if (t == 2) {
            int x;
            cin >> x;
            S.erase(x);
        } else if (t == 3) {
            int L, R;
            cin >> L >> R;
            auto itr = S.lower_bound(L);
            while (itr != S.end() && *itr <= R) {
                cout << *itr << '\n';
                ++itr;
            }
        }
    }
    return 0;
}
