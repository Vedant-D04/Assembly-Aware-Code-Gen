#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;
    
    unordered_set<int> s;
    while(q--){
        int op, x;
        cin >> op >> x;
        
        if(op == 0){
            s.insert(x);
            cout << s.size() << '\n';
        }
        else if(op == 1){
            cout << (s.find(x) != s.end()) << '\n';
        }
    }

    return 0;
}
