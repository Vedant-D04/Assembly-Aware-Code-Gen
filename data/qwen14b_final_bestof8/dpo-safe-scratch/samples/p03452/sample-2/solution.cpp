#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    vector<int> root(n+1),rank(n+1,1);
    for(int i=1;i<=n;i++) root[i] = i;
    auto find = [&](int x){
        return root[x]==x?x:(root[x]=find(root[x]));
    };
    for(int i=1;i<=m;i++){
        int l,r,d;
        cin >> l >> r >> d;
        int rootl = find(l),rootr = find(r);
        if(rank[rootl]>rank[rootr]){
            root[rootr] = rootl;
            root[r] = rootl;
        }else{
            root[rootl] = rootr;
            root[l] = rootr;
        }
        if(rootl==rootr){
            if(d!=abs(find(l)-find(r))){
                cout << "No";
                return 0;
            }
        }
    }
    cout << "Yes";
}
