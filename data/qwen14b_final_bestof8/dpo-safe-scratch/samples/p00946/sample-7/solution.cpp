#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;

    vector<int> pos(n+1);
    for(int i = 1; i <= n; ++i){
        pos[i] = i-1;
    }

    vector<int> a(n);
    for(int i = 0; i < n; ++i){
        a[i] = i+1;
    }

    for(int i = 0; i < m; ++i){
        int e;
        cin >> e;
        int p = pos[e];
        if(p != 0){
            swap(a[p], a[p-1]);
            swap(pos[a[p]], pos[a[p-1]]);
        }
    }

    for(int i = 0; i < n; ++i){
        cout << a[i] << '\n';
    }

    return 0;
}
