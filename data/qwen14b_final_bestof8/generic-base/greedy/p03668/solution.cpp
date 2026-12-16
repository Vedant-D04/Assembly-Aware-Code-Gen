#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> deg(n+1, 0);
    for(int i=0;i<n-1;++i){
        int x, y;
        cin >> x >> y;
        deg[x]++;
        deg[y]++;
    }
    int sum = accumulate(deg.begin()+1, deg.end(), 0);
    if(sum % 2 == 0){
        cout << "Bob\n";
    }else{
        cout << "Alice\n";
    }
}
