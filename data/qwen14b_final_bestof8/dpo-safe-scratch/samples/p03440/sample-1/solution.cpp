#include <bits/stdc++.h>
using namespace std;

int main(){
    int n,m;
    cin >> n >> m;
    vector<int> a(n);
    for(auto &x: a) cin >> x;
    vector<vector<int>> g(n);
    for(int i=0;i<m;i++){
        int x,y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    vector<bool> vis(n,false);
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;
    int comp=0;
    long long ans=0;
    for(int i=0;i<n;i++){
        if(!vis[i]){
            comp++;
            pq.push({a[i],i});
            while(!pq.empty()){
                auto [val,node] = pq.top();
                pq.pop();
                if(vis[node]) continue;
                vis[node]=true;
                ans += val;
                for(auto &child: g[node]){
                    if(!vis[child]){
                        pq.push({a[child],child});
                    }
                }
            }
        }
    }
    if(comp==1) cout << 0 << endl;
    else if(comp>1) cout << "Impossible" << endl;
    else{
        sort(a.begin(),a.end());
        cout << a[0] + a[1] << endl;
    }
}
