#include <iostream>
#include <unordered_set>
#include <set>
#include <vector>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    unordered_set<int> s;
    set<int> sorted_s;

    while(q--){
        int op;
        cin >> op;

        if(op == 0){ // insert
            int x;
            cin >> x;
            if(s.find(x) == s.end()){
                s.insert(x);
                sorted_s.insert(x);
                cout << s.size() << "\n";
            }
        } else if(op == 1){ // find
            int x;
            cin >> x;
            cout << (s.find(x) == s.end() ? 0 : 1) << "\n";
        } else if(op == 2){ // delete
            int x;
            cin >> x;
            if(s.find(x) != s.end()){
                s.erase(x);
                sorted_s.erase(x);
            }
        } else { // dump
            int L, R;
            cin >> L >> R;
            auto it = sorted_s.lower_bound(L);
            while(it != sorted_s.end() && *it <= R){
                cout << *it << "\n";
                ++it;
            }
        }
    }

    return 0;
}
