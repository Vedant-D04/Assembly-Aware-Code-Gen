#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m;
    cin >> n >> m;

    vector<int> v(n);
    for(int i = 0; i < n; ++i)
        v[i] = i + 1;

    unordered_map<int, int> pos;
    for(int i = 0; i < n; ++i)
        pos[v[i]] = i;

    while(m--){
        int e;
        cin >> e;
        int current_pos = pos[e];
        if(current_pos == 0)
            continue;
        
        int prev_pos = current_pos - 1;
        swap(v[current_pos], v[prev_pos]);
        
        pos[v[current_pos]] = current_pos;
        pos[v[prev_pos]] = prev_pos;
    }

    for(int i = 0; i < n; ++i)
        cout << v[i] << "\n";
}
