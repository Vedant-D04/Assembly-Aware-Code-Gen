#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    int q;
    cin >> q;
    vector<int> a(q);
    for(auto &x:a) cin >> x;
    vector<int> freq(m+1,0);
    for(auto &x:a) freq[x]++;
    for(int i=1;i<=m;i++){
        if(freq[i]%n!=0){
            cout << "No\n";
            return 0;
        }
    }
    cout << "Yes\n";
}
