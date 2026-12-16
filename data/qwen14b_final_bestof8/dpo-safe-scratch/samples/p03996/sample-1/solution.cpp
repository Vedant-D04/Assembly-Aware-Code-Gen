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
    for(int &x:ops)cin >> x;
    map<int,int> freq;
    for(int x:ops){
        freq[x]++;
    }
    bool possible = true;
    for(auto &[key,val]:freq){
        if(val%N!=0){
            possible = false;
            break;
        }
    }
    if(possible)cout << "Yes\n";
    else cout << "No\n";
}
