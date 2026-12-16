#include <iostream>
#include <unordered_set>

using namespace std;

int main() {
    int q;
    cin >> q;

    unordered_set<int> S;

    int query, x;

    for (int i = 0; i < q; i++) {
        cin >> query >> x;
        if (query == 0) {
            S.insert(x);
            cout << S.size() << '\n';
        }
        else {
            if (S.find(x) != S.end())
                cout << 1 << '\n';
            else
                cout << 0 << '\n';        
        }
    }

    return 0;
}
