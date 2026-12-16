#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for(int i = 0; i < n; ++i){
        cin >> a[i];
        a[i]--;
    }

    vector<bool> visited(n, false);
    int ans = 0;

    for(int i = 0; i < n; ++i){
        if(!visited[i]){
            int cycle_size = 0;
            int j = i;
            while(!visited[j]){
                visited[j] = true;
                j = a[j];
                cycle_size++;
            }
            if(cycle_size > 1){
                ans += (cycle_size - 1);
            }
        }
    }

    cout << ans;
    return 0;
}
