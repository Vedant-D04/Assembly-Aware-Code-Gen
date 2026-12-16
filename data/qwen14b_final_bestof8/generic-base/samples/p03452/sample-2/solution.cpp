#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,m;
    cin >> n >> m;
    vector<int> rank(n+1,0), parent(n+1);
    iota(parent.begin(),parent.end(),0);
    auto find=[&](auto&& find,int v){
        return parent[v]==v? v: parent[v]=find(find,parent[v]);
    };
    for(int i=0;i<m;++i){
        int l,r,d;
        cin >> l >> r >> d;
        int pl=find(find,l),pr=find(find,r);
        if(pl==pr){
            if(d!=rank[r]-rank[l])cout << "No\n",exit(0);
        }else{
            parent[pl]=pr;
            rank[pr]=rank[l]+d;
        }
    }
    cout << "Yes\n";
}
