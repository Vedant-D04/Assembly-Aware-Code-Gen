#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int q;
    cin >> q;
    set<int> S;
    
    while(q--){
        int type;
        cin >> type;
        if(type == 0){
            int x;
            cin >> x;
            S.insert(x);
            cout << S.size() << '\n';
        }
        else if(type == 1){
            int x;
            cin >> x;
            cout << (S.count(x) ? 1 : 0) << '\n';
        }
        else if(type == 2){
            int x;
            cin >> x;
            S.erase(x);
        }
        else{
            int L,R;
            cin >> L >> R;
            auto it = S.lower_bound(L);
            while(it != S.end() && *it <= R){
                cout << *it << '\n';
                it++;
            }
        }
    }
}
