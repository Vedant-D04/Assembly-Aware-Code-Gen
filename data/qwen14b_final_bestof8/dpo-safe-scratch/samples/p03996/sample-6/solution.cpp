#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n,m;
    cin >> n >> m;
    int q;
    cin >> q;
    vector<int> ops(q);
    for(int &x:ops) cin >> x;
    
    // All operations must be the same to make all arrays identical
    bool possible = true;
    for(int i=1;i<q;i++){
        if(ops[i] != ops[0]){
            possible = false;
            break;
        }
    }
    
    if(possible){
        cout << "Yes";
    }
    else{
        cout << "No";
    }
}
