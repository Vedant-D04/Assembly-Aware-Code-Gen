#include <functional>
#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M;
    cin >> N >> M;
    
    vector<int> parent(N+1);
    for(int i = 1; i <= N; ++i){
        parent[i] = i;
    }
    
    std::function<int(int)> find = [&](int x) -> int {
        if(parent[x] != x){
            parent[x] = find(parent[x]);
        }
        return parent[x];
    };
    
    auto unite = [&](int x, int y) -> void {
        int px = find(x), py = find(y);
        if(px == py) return;
        parent[px] = py;
    };
    
    for(int i = 0; i < M; ++i){
        int a, b;
        cin >> a >> b;
        unite(a, b);
    }
    
    int set1 = 0, set2 = 0;
    for(int i = 1; i <= N; ++i){
        if(find(i) == find(1)){
            set1++;
        } else {
            set2++;
        }
    }
    
    long long ans = (long long)set1 * (set1 - 1) / 2 + (long long)set2 * (set2 - 1) / 2;
    cout << ans << "\n";
    
    return 0;
}
