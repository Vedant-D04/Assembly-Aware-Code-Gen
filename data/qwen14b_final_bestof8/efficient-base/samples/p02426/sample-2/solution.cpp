#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    cin >> n;
    vector<ull> masks(n);
    for(int i = 0; i < n; ++i){
        int k;
        cin >> k;
        masks[i] = 0;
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
            cout << ((state & (1ULL << i)) ? 1 : 0) << '\n';
        } else {
            int m;
            cin >> m;
            ull mask = masks[m];
            switch(op){
                case 1: // set
                    state |= mask;
                    break;
                case 2: // clear
                    state &= ~mask;
                    break;
                case 3: // flip
                    state ^= mask;
                    break;
                case 4: // all
                    cout << ((state & mask) == mask ? 1 : 0) << '\n';
                    break;
                case 5: // any
                    cout << ((state & mask) > 0 ? 1 : 0) << '\n';
                    break;
                case 6: // none
                    cout << ((state & mask) == 0 ? 1 : 0) << '\n';
                    break;
                case 7: // count
                    cout << __builtin_popcountll(state & mask) << '\n';
                    break;
                case 8: // val
                    cout << (state & mask) << '\n';
                    break;
            }
        }
    }
}
