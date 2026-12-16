#include <bits/stdc++.h>
using namespace std;

struct dsu {
    vector<int> e;
    dsu(int N) { e = vector<int>(N, -1); }
    bool same_set(int a, int b) { return find(a) == find(b); }
    int size(int x) { return -e[find(x)]; }
    int find(int x) { return e[x] < 0 ? x : e[x] = find(e[x]); }
    bool join(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return false;
        if (e[a] > e[b]) swap(a, b);
        e[a] += e[b]; e[b] = a;
        return true;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m,k;
    cin>>n>>m>>k;
    vector<int> c(n);
    for(auto &x:c)cin>>x;
    vector<array<int,3>> edges(m);
    for(auto &[a,b,w]:edges){
        cin>>a>>b>>w;
        a--;b--;
    }
    sort(edges.begin(),edges.end(),[](auto &x,auto &y){
        return x[2]<y[2];
    });
    dsu ds(k+1);
    vector<int> paint(n,-1);
    long long ans=0;
    for(auto &[a,b,w]:edges){
        int ca=c[a],cb=c[b];
        if(ca==0&&cb==0){
            if(paint[a]==-1){
                paint[a]=ds.find(k+1);
                ds.join(paint[a],k+1);
            }
            if(paint[b]==-1){
                paint[b]=ds.find(k+1);
                ds.join(paint[b],k+1);
            }
        }else if(ca==0){
            if(paint[a]==-1){
                paint[a]=ds.find(cb);
                ds.join(paint[a],cb);
            }
        }else if(cb==0){
            if(paint[b]==-1){
                paint[b]=ds.find(ca);
                ds.join(paint[b],ca);
            }
        }
        if(ds.same_set(ca,cb)){
            ans+=w;
        }else{
            ds.join(ca,cb);
        }
    }
    if(ds.size(k+1)!=n){
        cout<<-1;
        return 0;
    }
    cout<<ans;
}
