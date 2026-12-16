#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    unordered_set<int> S;

    while (q--) {
        int op, x;
        cin >> op >> x;

        if (op == 0) {
            // Insert operation
            auto result = S.insert(x);
            cout << S.size() << '\n';
        } else {
            // Find operation
            cout << (S.find(x) != S.end()) << '\n';
        }
    }

    return 0;
}
