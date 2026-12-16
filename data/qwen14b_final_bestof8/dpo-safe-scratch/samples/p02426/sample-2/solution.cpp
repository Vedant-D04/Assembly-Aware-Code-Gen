#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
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
            mask |= (1ull << b);
        }
        masks[i] = mask;
    }
    
    int q;
    cin >> q;
    
    uint64_t state = 0;
    while(q--){
        int op, m;
        cin >> op >> m;
        if(op == 0){
            // test(i)
            if(state & (1ull << m)){
                cout << "1\n";
            } else {
                cout << "0\n";
            }
        } else if(op == 1){
            // set(m)
            state |= masks[m];
        } else if(op == 2){
            // clear(m)
            state &= ~masks[m];
        } else if(op == 3){
            // flip(m)
            state ^= masks[m];
        } else if(op == 4){
            // all(m)
            if((state & masks[m]) == masks[m]){
                cout << "1\n";
            } else {
                cout << "0\n";
            }
        } else if(op == 5){
            // any(m)
            if(state & masks[m]){
                cout << "1\n";
            } else {
                cout << "0\n";
            }
        } else if(op == 6){
            // none(m)
            if(!(state & masks[m])){
                cout << "1\n";
            } else {
                cout << "0\n";
            }
        } else if(op == 7){
            // count(m)
            int cnt = __builtin_popcountll(state & masks[m]);
            cout << cnt << "\n";
        } else if(op == 8){
            // val(m)
            uint64_t masked_state = state & masks[m];
            cout << masked_state << "\n";
        }
    }
    
    return 0;
}
