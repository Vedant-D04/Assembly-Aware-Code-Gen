#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, m;
    cin >> n >> m;
    
    vector<int> deg(n + 1, 0);
    for(int i = 0; i < m; ++i){
        int a, b;
        cin >> a >> b;
        deg[a]++;
        deg[b]++;
    }
    
    int odd_degrees = 0;
    for(int i = 1; i <= n; ++i){
        if(deg[i] % 2 == 1){
            odd_degrees++;
        }
    }
    
    if(odd_degrees == 0 || odd_degrees == 2){
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
    
    return 0;
}
