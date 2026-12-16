#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    unordered_set<int> s;
    while (q--) {
        int op, x;
        cin >> op >> x;
        if (op == 0) {
            auto [it, inserted] = s.insert(x);
            cout << s.size() << '\n';
        } else {
            cout << (s.find(x) != s.end()) << '\n';
        }
    }

    return 0;
}
