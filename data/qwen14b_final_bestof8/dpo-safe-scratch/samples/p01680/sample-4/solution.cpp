#include <bits/stdc++.h>
using namespace std;

#define ll long long
const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    while(1){
        int n, m;
        cin >> n >> m;
        if(n == 0 && m == 0) break;
        vector<int> p[n+1];
        for(int i=1;i<=n;i++) p[i].push_back(i);
        for(int i=0;i<m;i++){
            int a, b;
            cin >> a >> b;
            for(auto &x : p[a]) p[b].push_back(x);
            for(auto &x : p[b]) p[a].push_back(x);
        }
        unordered_set<int> s;
        for(int i=1;i<=n;i++){
            for(auto &x : p[i]){
                s.insert(x);
            }
        }
        cout << (1LL << s.size()) % MOD << "\n";
    }
}
