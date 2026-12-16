#include <bits/stdc++.h>
using namespace std;

int main() {
    int q;
    cin >> q;
    set<int> S;
    for(int i = 0; i < q; ++i) {
        int type;
        cin >> type;
        if(type == 0) {
            int x;
            cin >> x;
            S.insert(x);
            cout << S.size() << endl;
        } else if(type == 1) {
            int x;
            cin >> x;
            cout << (S.find(x) != S.end()) << endl;
        } else if(type == 2) {
            int x;
            cin >> x;
            S.erase(x);
        } else {
            int L, R;
            cin >> L >> R;
            auto itL = S.lower_bound(L);
            auto itR = S.upper_bound(R);
            for(auto it = itL; it != itR; ++it) {
                cout << *it << endl;
            }
        }
    }
    return 0;
}
