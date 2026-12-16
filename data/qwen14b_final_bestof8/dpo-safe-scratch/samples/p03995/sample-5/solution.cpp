#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int R,C;
    cin >> R >> C;
    int N;
    cin >> N;
    vector<int> r(N+1),c(N+1);
    vector<ll> a(N+1);
    for(int i=1;i<=N;++i){
        cin >> r[i] >> c[i] >> a[i];
    }
    // Check if we can make the grid satisfy the condition
    // We need to check if the parity of the sum of the diagonals
    // of all 2x2 subgrids is consistent.
    // If it is, then it's possible to fill the rest of the grid.
    // Otherwise, it's not possible.

    // We will use the following variables to keep track of the parity
    // of the sums of the diagonals:
    // tl: top-left diagonal
    // tr: top-right diagonal
    // bl: bottom-left diagonal
    // br: bottom-right diagonal
    ll tl = 0,tr = 0,bl = 0,br = 0;
    for(int i=1;i<=N;++i){
        if((r[i]+c[i])&1){ // tl
            tl ^= a[i];
        }
        else if(r[i]&1){ // tr
            tr ^= a[i];
        }
        else if(c[i]&1){ // bl
            bl ^= a[i];
        }
        else{ // br
            br ^= a[i];
        }
    }
    if(tl == tr && bl == br){
        cout << "Yes\n";
    }
    else{
        cout << "No\n";
    }
}
