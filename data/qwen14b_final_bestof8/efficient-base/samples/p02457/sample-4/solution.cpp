#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1e9 + 5;
bitset<MAXN> exists;
int size = 0;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int q;
    cin >> q;
    
    while(q--){
        int op;
        cin >> op;
        
        if(op == 0){
            int x;
            cin >> x;
            if(!exists[x]){
                exists[x] = true;
                size++;
            }
            cout << size << "\n";
        } else if(op == 1){
            int x;
            cin >> x;
            cout << exists[x] << "\n";
        } else if(op == 2){
            int x;
            cin >> x;
            if(exists[x]){
                exists[x] = false;
                size--;
            }
        } else {
            int L, R;
            cin >> L >> R;
            for(int i = max(0, L); i <= min(MAXN - 1, R); ++i){
                if(exists[i]){
                    cout << i << "\n";
                }
            }
        }
    }
    
    return 0;
}
