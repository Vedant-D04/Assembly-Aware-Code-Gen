#include <bits/stdc++.h>
using namespace std;

int main(){
    set<int> S;
    int q;
    cin >> q;
    for (int i = 0; i < q; ++i){
        int t;
        cin >> t;
        if (t == 0){
            int x;
            cin >> x;
            S.insert(x);
            cout << S.size() << '\n';
        }
        else if (t == 1){
            int x;
            cin >> x;
            cout << (S.find(x) != S.end()) << '\n';
        }
        else if (t == 2){
            int x;
            cin >> x;
            S.erase(x);
        }
        else if (t == 3){
            int L, R;
            cin >> L >> R;
            auto it = S.lower_bound(L);
            while (it != S.end() && *it <= R){
                cout << *it << '\n';
                ++it;
            }
        }
    }
}
