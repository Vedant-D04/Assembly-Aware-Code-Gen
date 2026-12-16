#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> p(N + 1);
    for(int i = 1; i <= N; ++i){
        cin >> p[i];
    }

    vector<bool> visited(N + 1, false);
    int ans = 0;

    for(int i = 1; i <= N; ++i){
        if(!visited[i]){
            int cycle_size = 0;
            int x = i;
            while(!visited[x]){
                visited[x] = true;
                x = p[x];
                ++cycle_size;
            }
            if(cycle_size > 1){
                ans += (cycle_size - 1);
            }
        }
    }

    cout << ans << '\n';
    return 0;
}
