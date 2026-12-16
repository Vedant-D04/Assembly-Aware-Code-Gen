#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin >> n >> m;
    vector<int> p(n+1,0);
    vector<bool> vis(n+1,false);
    for(int i=0;i<m;i++){
        int l,r,d;
        cin >> l >> r >> d;
        if(vis[l] && vis[r]){
            if(p[r]-p[l]!=d){
                cout << "No\n";
                return 0;
            }
        }else if(vis[l]){
            p[r]=p[l]+d;
            vis[r]=true;
        }else if(vis[r]){
            p[l]=p[r]-d;
            vis[l]=true;
        }else{
            p[r]=p[l]+d;
            vis[l]=true;
            vis[r]=true;
        }
    }
    cout << "Yes\n";
}
