#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    cin >> n;
    
    vector<long long> masks(n, 0);
    for(int i = 0; i < n; ++i){
        int k;
        cin >> k;
        for(int j = 0; j < k; ++j){
            int b;
            cin >> b;
            masks[i] |= (1LL << b);
        }
    }
    
    long long state = 0;
    int q;
    cin >> q;
    
    while(q--){
        int op;
        int m;
        cin >> op >> m;
        
        if(op == 0){ // test(i)
            cout << ((state & (1LL << m)) > 0 ? "1" : "0") << endl;
        } else if(op == 1){ // set(m)
            state |= masks[m];
        } else if(op == 2){ // clear(m)
            state &= ~masks[m];
        } else if(op == 3){ // flip(m)
            state ^= masks[m];
        } else if(op == 4){ // all(m)
            cout << ((state & masks[m]) == masks[m] ? "1" : "0") << endl;
        } else if(op == 5){ // any(m)
            cout << ((state & masks[m]) > 0 ? "1" : "0") << endl;
        } else if(op == 6){ // none(m)
            cout << ((state & masks[m]) == 0 ? "1" : "0") << endl;
        } else if(op == 7){ // count(m)
            long long masked_state = state & masks[m];
            int cnt = 0;
            while(masked_state > 0){
                cnt += masked_state & 1;
                masked_state >>= 1;
            }
            cout << cnt << endl;
        } else if(op == 8){ // val(m)
            long long masked_state = state & masks[m];
            cout << masked_state << endl;
        }
    }
    
    return 0;
}
