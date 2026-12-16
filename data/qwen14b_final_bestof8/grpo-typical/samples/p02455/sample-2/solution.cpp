#include <iostream>
#include <unordered_set>

using namespace std;

int main() {
    int q;
    cin >> q;

    unordered_set<int> S;

    for (int i = 0; i < q; i++) {
        int query, x;
        cin >> query >> x;
        if (query == 0) {
            auto result = S.insert(x);
            cout << S.size() << '\n';
        } else {
            cout << (S.count(x) ? 1 : 0) << '\n';
        }
    }

    return 0;
}
