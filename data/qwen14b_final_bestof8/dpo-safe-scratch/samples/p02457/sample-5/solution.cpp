#include <iostream>
#include <set>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int q;
    cin >> q;
    set<int> s;
    for(int i=0;i<q;i++){
        int op,x,y;
        cin >> op;
        if(op==0){
            cin >> x;
            s.insert(x);
            cout << s.size() << "\n";
        }
        else if(op==1){
            cin >> x;
            cout << (s.find(x)!=s.end()) << "\n";
        }
        else if(op==2){
            cin >> x;
            s.erase(x);
        }
        else{
            cin >> x >> y;
            auto itl = s.lower_bound(x);
            auto itr = s.upper_bound(y);
            for(auto it=itl;it!=itr;it++){
                cout << *it << "\n";
            }
        }
    }
}
