#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int q;
    cin >> q;
    
    unordered_set<int> S;
    
    for(int i = 0; i < q; ++i){
        int op, x;
        cin >> op >> x;
        
        if(op == 0){
            // insert operation
            S.insert(x);
            cout << S.size() << "\n";
        } else if(op == 1){
            // find operation
            cout << (S.find(x) != S.end()) << "\n";
        }
    }
    
    return 0;
}
