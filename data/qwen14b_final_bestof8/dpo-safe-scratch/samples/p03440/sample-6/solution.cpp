#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n,m;
    cin >> n >> m;
    vector<int> a(n);
    for(int i=0;i<n;++i){
        cin >> a[i];
    }
    vector<vector<int>> g(n);
    for(int i=0;i<m;++i){
        int x,y;
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }

    vector<bool> visited(n,false);
    auto dfs = [&](auto &&self, int v) -> void {
        if(visited[v]) return;
        visited[v] = true;
        for(auto &to: g[v]){
            self(self,to);
        }
    };

    int cc = 0;
    vector<int> components;
    for(int i=0;i<n;++i){
        if(!visited[i]){
            ++cc;
            components.push_back(i);
            dfs(dfs,i);
        }
    }

    if(cc == 1){
        cout << "0\n";
        return 0;
    }

    vector<int> min_a(cc,INT_MAX);
    vector<int> max_a(cc,0);
    for(int i=0;i<cc;++i){
        dfs(dfs,components[i]);
        for(int j=0;j<n;++j){
            if(visited[j]){
                min_a[i] = min(min_a[i],a[j]);
                max_a[i] = max(max_a[i],a[j]);
            }
        }
    }

    long long ans = 0;
    sort(min_a.begin(),min_a.end());
    sort(max_a.rbegin(),max_a.rend());

    for(int i=0;i<cc-1;++i){
        ans += min_a[i];
        if(ans > 1LL * min_a[i] * (cc-i-1)){
            cout << "Impossible\n";
            return 0;
        }
    }
    cout << ans << "\n";
}
