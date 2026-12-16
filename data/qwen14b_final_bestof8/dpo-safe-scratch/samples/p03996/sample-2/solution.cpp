#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N,M;
    cin >> N >> M;
    int Q;
    cin >> Q;
    vector<int> ops(Q);
    for(int i=0;i<Q;i++){
        cin >> ops[i];
    }
    vector<int> freq(M+1,0);
    for(auto &x:ops){
        freq[x]++;
    }
    bool possible=true;
    for(int i=1;i<=M;i++){
        if(freq[i]%N!=0){
            possible=false;
            break;
        }
    }
    if(possible){
        cout << "Yes\n";
    }else{
        cout << "No\n";
    }
}
