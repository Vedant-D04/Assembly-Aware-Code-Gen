#include <bits/stdc++.h>
using namespace std;

int main(){
    int n;
    cin >> n;
    vector<uint64_t> masks(n);
    for(int i=0;i<n;i++){
        int k;
        cin >> k;
        uint64_t mask = 0;
        for(int j=0;j<k;j++){
            int b;
            cin >> b;
            mask |= (1ULL << b);
        }
        masks[i] = mask;
    }
    int q;
    cin >> q;
    uint64_t state = 0;
    for(int i=0;i<q;i++){
        int op,m;
        cin >> op >> m;
        if(op==0){
            // test(i)
            if(state & (1ULL << m)) cout << 1 << endl;
            else cout << 0 << endl;
        }else if(op==1){
            // set(m)
            state |= masks[m];
        }else if(op==2){
            // clear(m)
            state &= ~masks[m];
        }else if(op==3){
            // flip(m)
            state ^= masks[m];
        }else if(op==4){
            // all(m)
            if((state & masks[m]) == masks[m]) cout << 1 << endl;
            else cout << 0 << endl;
        }else if(op==5){
            // any(m)
            if((state & masks[m]) > 0) cout << 1 << endl;
            else cout << 0 << endl;
        }else if(op==6){
            // none(m)
            if((state & masks[m]) == 0) cout << 1 << endl;
            else cout << 0 << endl;
        }else if(op==7){
            // count(m)
            cout << __builtin_popcountll(state & masks[m]) << endl;
        }else if(op==8){
            // val(m)
            cout << (state & masks[m]) << endl;
        }
    }
}
