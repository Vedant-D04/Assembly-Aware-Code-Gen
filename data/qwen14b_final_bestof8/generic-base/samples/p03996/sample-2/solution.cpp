#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N, M, Q;
    cin >> N >> M >> Q;
    vector<int> ops(Q);
    for(auto &op:ops) cin >> op;
    vector<int> freq(M+1,0);
    for(auto op:ops) freq[op]++;
    bool possible = true;
    for(int i=1;i<=M;++i){
        if(freq[i]%N!=0){
            possible = false;
            break;
        }
    }
    cout << (possible?"Yes":"No") << "\n";
}
