#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int q;
    cin >> q;
    unordered_set<int> s;
    while(q--){
        int type, x;
        cin >> type >> x;
        if(type == 0){
            s.insert(x);
            cout << s.size() << "\n";
        }
        else{
            cout << s.count(x) << "\n";
        }
    }
}
