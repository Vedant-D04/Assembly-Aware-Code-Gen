#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> deg(n + 1, 0);
    for(int i = 0; i < n - 1; ++i){
        int u, v;
        cin >> u >> v;
        ++deg[u];
        ++deg[v];
    }
    bool alice_wins = false;
    for(int i = 2; i <= n; ++i){
        if(deg[i] > 1){
            alice_wins = true;
            break;
        }
    }
    cout << (alice_wins ? "Alice" : "Bob") << '\n';
}
