#include <iostream>
#include <set>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    set<int> S;
    vector<int> dump_buffer;

    while (q--) {
        int op;
        cin >> op;

        if (op == 0) { // insert
            int x;
            cin >> x;
            S.insert(x);
            cout << S.size() << '\n';
        } else if (op == 1) { // find
            int x;
            cin >> x;
            cout << (S.find(x) != S.end()) << '\n';
        } else if (op == 2) { // delete
            int x;
            cin >> x;
            S.erase(x);
        } else if (op == 3) { // dump
            int L, R;
            cin >> L >> R;
            auto it_L = S.lower_bound(L);
            auto it_R = S.upper_bound(R);
            dump_buffer.clear();
            for (auto it = it_L; it != it_R; ++it) {
                dump_buffer.push_back(*it);
            }
            for (int x : dump_buffer) {
                cout << x << '\n';
            }
        }
    }

    return 0;
}
