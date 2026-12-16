#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000000001;
bitset<MAXN> presence;
set<int> elements;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    while(q--){
        int type;
        cin >> type;

        if(type == 0){
            int x;
            cin >> x;
            if(!presence[x]){
                presence[x] = true;
                elements.insert(x);
                cout << elements.size() << "\n";
            }
        }
        else if(type == 1){
            int x;
            cin >> x;
            cout << presence[x] << "\n";
        }
        else if(type == 2){
            int x;
            cin >> x;
            if(presence[x]){
                presence[x] = false;
                elements.erase(x);
            }
        }
        else if(type == 3){
            int L, R;
            cin >> L >> R;
            auto it_L = elements.lower_bound(L);
            auto it_R = elements.upper_bound(R);
            while(it_L != it_R){
                cout << *it_L << "\n";
                ++it_L;
            }
        }
    }

    return 0;
}
