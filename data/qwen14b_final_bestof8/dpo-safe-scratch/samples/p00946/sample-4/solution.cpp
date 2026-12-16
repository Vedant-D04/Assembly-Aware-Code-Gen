#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin>>n>>m;
    vector<int> v(n);
    for(int i=0;i<n;i++){
        v[i]=i+1;
    }
    while(m--){
        int x;
        cin>>x;
        auto it = find(v.begin(),v.end(),x);
        if(it!=v.end()){
            v.erase(it);
            v.insert(v.begin(),x);
        }
    }
    for(int i=0;i<n;i++){
        cout<<v[i]<<"\n";
    }
}
