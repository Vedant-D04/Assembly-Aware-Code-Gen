#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int q;
    cin >> q;

    set<int> S;
    for(int i=0; i<q; ++i){
        int op,x;
        cin >> op >> x;
        if(op == 0){
            S.insert(x);
            cout << S.size() << "\n";
        }
        else if(op == 1){
            cout << (S.count(x) ? 1 : 0) << "\n";
        }
    }

    return 0;
}
