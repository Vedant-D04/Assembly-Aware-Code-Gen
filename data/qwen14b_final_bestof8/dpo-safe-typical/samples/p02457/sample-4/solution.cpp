#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    unordered_set<int> S;
    int q;
    cin >> q;
    while (q--) {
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
            vector<int> temp;
            for (const auto& x : S) {
                if (x >= L && x <= R) {
                    temp.push_back(x);
                }
            }
            sort(temp.begin(), temp.end());
            for (const auto& x : temp) {
                cout << x << '\n';
            }
        }
    }
    return 0;
}
