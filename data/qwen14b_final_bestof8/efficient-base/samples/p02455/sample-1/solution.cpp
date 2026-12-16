#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int q;
    cin >> q;
    
    unordered_set<long long> s;
    while(q--){
        int type;
        long long x;
        cin >> type >> x;
        
        if(type == 0){
            s.insert(x);
            cout << s.size() << '\n';
        }
        else if(type == 1){
            cout << (s.find(x) != s.end()) << '\n';
        }
    }
    
    return 0;
}
