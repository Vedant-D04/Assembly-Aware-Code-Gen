#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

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
            cout << S.size() << "\n";
        } else if(type == 1) {
            int x;
            cin >> x;
            cout << (S.find(x) != S.end()) << "\n";
        } else if(type == 2) {
            int x;
            cin >> x;
            S.erase(x);
        } else {
            int L, R;
            cin >> L >> R;
            auto start = S.lower_bound(L);
            auto end = S.upper_bound(R);
            for(auto it = start; it != end; ++it) {
                cout << *it << "\n";
            }
        }
    }
    
    return 0;
}
