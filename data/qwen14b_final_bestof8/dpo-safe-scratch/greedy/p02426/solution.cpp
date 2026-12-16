#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    vector<ull> masks(n, 0);
    for(int i = 0; i < n; ++i){
        int k;
        cin >> k;
        for(int j = 0; j < k; ++j){
            int b;
            cin >> b;
            masks[i] |= (1ULL << b);
        }
    }
    
    int q;
    cin >> q;
    ull state = 0;
    while(q--){
        int op;
        cin >> op;
        if(op == 0){
            int i;
            cin >> i;
            cout << ((state & (1ULL << i)) ? 1 : 0) << "\n";
        }else{
            int m;
            cin >> m;
            ull mask = masks[m];
            if(op == 1){
                state |= mask;
            }else if(op == 2){
                state &= ~mask;
            }else if(op == 3){
                state ^= mask;
            }else if(op == 4){
                cout << ((state & mask) == mask ? 1 : 0) << "\n";
            }else if(op == 5){
                cout << ((state & mask) != 0 ? 1 : 0) << "\n";
            }else if(op == 6){
                cout << ((state & mask) == 0 ? 1 : 0) << "\n";
            }else if(op == 7){
                cout << __builtin_popcountll(state & mask) << "\n";
            }else if(op == 8){
                cout << (state & mask) << "\n";
            }
        }
    }
}
