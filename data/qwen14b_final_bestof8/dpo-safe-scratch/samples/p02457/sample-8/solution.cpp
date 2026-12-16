#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int q;
    cin >> q;

    set<int> s;
    for(int i = 0; i < q; ++i){
        int op;
        cin >> op;
        if(op == 0){
            int x;
            cin >> x;
            s.insert(x);
            cout << s.size() << "\n";
        }
        else if(op == 1){
            int x;
            cin >> x;
            cout << (s.find(x) != s.end()) << "\n";
        }
        else if(op == 2){
            int x;
            cin >> x;
            s.erase(x);
        }
        else{
            int L, R;
            cin >> L >> R;
            auto it1 = s.lower_bound(L);
            auto it2 = s.upper_bound(R);
            for(auto it = it1; it != it2; ++it){
                cout << *it << "\n";
            }
        }
    }

    return 0;
}
