#include <iostream>
#include <unordered_set>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    unordered_set<int> S;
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
            vector<int> dumpElements;
            for (const auto& elem : S) {
                if (elem >= L && elem <= R) {
                    dumpElements.push_back(elem);
                }
            }
            sort(dumpElements.begin(), dumpElements.end());
            for (const auto& elem : dumpElements) {
                cout << elem << '\n';
            }
        }
    }
}
