#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<ull> masks(n, 0ULL);
    for(int i = 0; i < n; ++i){
        int k;
        cin >> k;
        while(k--){
            int b;
            cin >> b;
            masks[i] |= (1ULL << b);
        }
    }

    int q;
    cin >> q;
    ull state = 0ULL;
    while(q--){
        int type;
        cin >> type;
        if(type == 0){
            // test(i)
            int i;
            cin >> i;
            cout << ((state & (1ULL << i)) ? 1 : 0) << "\n";
        } else {
            int m;
            cin >> m;
            ull mask = masks[m];
            if(type == 1){
                // set(m)
                state |= mask;
            } else if(type == 2){
                // clear(m)
                state &= ~mask;
            } else if(type == 3){
                // flip(m)
                state ^= mask;
            } else if(type == 4){
                // all(m)
                cout << (((state & mask) == mask) ? 1 : 0) << "\n";
            } else if(type == 5){
                // any(m)
                cout << ((state & mask) ? 1 : 0) << "\n";
            } else if(type == 6){
                // none(m)
                cout << (((state & mask) == 0ULL) ? 1 : 0) << "\n";
            } else if(type == 7){
                // count(m)
                cout << __builtin_popcountll(state & mask) << "\n";
            } else if(type == 8){
                // val(m)
                cout << (state & mask) << "\n";
            }
        }
    }
}
