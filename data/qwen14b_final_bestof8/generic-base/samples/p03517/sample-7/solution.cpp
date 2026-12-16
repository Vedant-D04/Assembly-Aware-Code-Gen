#include <bits/stdc++.h>
using namespace std;

struct UF {
    vector<int> e;
    UF(int N) : e(N, -1) {}
    bool same_set(int a, int b) { return find(a) == find(b); }
    int size(int x) { return -e[find(x)]; }
    int find(int x) { return e[x] < 0 ? x : e[x] = find(e[x]); }
    bool join(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return false;
        if (e[a] > e[b]) swap(a, b);
        e[a] += e[b];
        e[b] = a;
        return true;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N, M, K;
    cin >> N >> M >> K;
    vector<int> c(N);
    for(auto &x : c) cin >> x;
    vector<tuple<int,int,int>> edges(M);
    for(auto &[a,b,w] : edges){
        cin >> a >> b >> w;
        --a; --b;
    }
    sort(begin(edges), end(edges), [&](const auto &x, const auto &y){
        return get<2>(x) < get<2>(y);
    });
    UF uf(K+1);
    vector<bool> used(K+1);
    long long ans = 0;
    for(const auto &[a,b,w] : edges){
        int ca = c[a], cb = c[b];
        if(ca == 0){
            if(cb == 0){
                if(!uf.join(ca = ++used.size(), cb = ++used.size())){
                    continue;
                }
            }else{
                if(!uf.join(ca = ++used.size(), cb)){
                    continue;
                }
            }
        }else{
            if(cb == 0){
                if(!uf.join(ca, cb = ++used.size())){
                    continue;
                }
            }else{
                if(!uf.join(ca, cb)){
                    continue;
                }
            }
        }
        ans += w;
        if(uf.size(0) == K){
            break;
        }
    }
    if(uf.size(0) != K){
        cout << "-1\n";
    }else{
        cout << ans << "\n";
    }
}
