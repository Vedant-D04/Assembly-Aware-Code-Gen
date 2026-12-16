#include <iostream>
#include <unordered_set>

using namespace std;

inline void insert(unordered_set<int>& S, int x, int& size) {
    if (S.find(x) == S.end()) {
        S.insert(x);
        size++;
    }
}

inline int find(const unordered_set<int>& S, int x) {
    return S.find(x) != S.end();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    unordered_set<int> S;
    int size = 0;

    for (int i = 0; i < q; i++) {
        int query, x;
        cin >> query >> x;

        if (query == 0) {
            insert(S, x, size);
            cout << size << '\n';
        } else {
            cout << find(S, x) << '\n';
        }
    }

    return 0;
}
