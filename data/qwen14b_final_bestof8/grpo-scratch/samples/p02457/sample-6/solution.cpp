#include <iostream>
#include <set>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int q;
    cin >> q;
    set<int> S;
    
    while (q--) {
        int type;
        cin >> type;
        
        if (type == 0) { // insert
            int x;
            cin >> x;
            S.insert(x);
            cout << S.size() << endl;
        } else if (type == 1) { // find
            int x;
            cin >> x;
            cout << (S.find(x) != S.end()) << endl;
        } else if (type == 2) { // delete
            int x;
            cin >> x;
            S.erase(x);
        } else if (type == 3) { // dump
            int L, R;
            cin >> L >> R;
            auto it1 = S.lower_bound(L);
            auto it2 = S.upper_bound(R);
            for (auto it = it1; it != it2; ++it) {
                cout << *it << endl;
            }
        }
    }
    
    return 0;
}
