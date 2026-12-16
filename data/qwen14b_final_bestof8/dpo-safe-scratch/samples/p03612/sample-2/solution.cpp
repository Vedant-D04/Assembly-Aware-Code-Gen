#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N;
    cin >> N;
    vector<int> p(N);
    for(int i=0;i<N;i++){
        cin >> p[i];
        p[i]--;
    }
    vector<bool> visited(N,false);
    int ans = 0;
    for(int i=0;i<N;i++){
        if(visited[i] || p[i] == i){
            continue;
        }
        int cycle_size = 0;
        int j = i;
        while(!visited[j]){
            visited[j] = true;
            j = p[j];
            cycle_size++;
        }
        if(cycle_size > 1){
            ans += (cycle_size - 1);
        }
    }
    cout << ans << "\n";
}
