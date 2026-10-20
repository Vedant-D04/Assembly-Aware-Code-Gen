#include <iostream>
#include <vector>
#include <bitset>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<bitset<64>> masks(n);
    for(int i = 0; i < n; ++i){
        int k;
        cin >> k;
        while(k--){
            int b;
            cin >> b;
            masks[i][b] = true;
        }
    }

    int q;
    cin >> q;
    for(int i = 0; i < q; ++i){
        int op;
        cin >> op;
        if(op == 0){
            int idx;
            cin >> idx;
            cout << masks[0][idx] << endl;
        }else{
            int m;
            cin >> m;
            switch(op){
                case 1: masks[0] |= masks[m]; break;
                case 2: masks[0] &= ~masks[m]; break;
                case 3: masks[0] ^= masks[m]; break;
                case 4: cout << (masks[0] & masks[m]) == masks[m] << endl; break;
                case 5: cout << (masks[0] & masks[m]) != 0 << endl; break;
                case 6: cout << (masks[0] & masks[m]) == 0 << endl; break;
                case 7: cout << (masks[0] & masks[m]).count() << endl; break;
                case 8: cout << (masks[0] & masks[m]).to_ulong() << endl; break;
            }
        }
    }
}
