#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int q;
    cin >> q;
    
    unordered_set<int> S;
    while(q--){
        int op, x;
        cin >> op >> x;
        
        if(op == 0){
            // insert operation
            S.insert(x);
            cout << S.size() << "\n";
        }
        else{
            // find operation
            cout << (S.count(x) > 0 ? 1 : 0) << "\n";
        }
    }
    
    return 0;
}
