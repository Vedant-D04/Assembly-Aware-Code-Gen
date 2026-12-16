#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int q;
    cin >> q;
    set<int> s;
    for(int i = 0;i < q;i++){
        int op,x;
        cin >> op;
        if(op == 0){
            cin >> x;
            s.insert(x);
            cout << s.size() << "\n";
        }
        else if(op == 1){
            cin >> x;
            cout << (s.count(x) ? 1 : 0) << "\n";
        }
        else if(op == 2){
            cin >> x;
            s.erase(x);
        }
        else{
            int l,r;
            cin >> l >> r;
            auto itl = s.lower_bound(l);
            auto itr = s.upper_bound(r);
            for(auto it = itl;it != itr;it++){
                cout << *it << "\n";
            }
        }
    }
}
