#include <bits/stdc++.h>
using namespace std;

int main(){
    int n;
    cin >> n;
    vector<int> p(n);
    for(int i=0;i<n;i++){
        cin >> p[i];
        p[i]--;
    }
    vector<int> pos(n);
    for(int i=0;i<n;i++){
        pos[p[i]] = i;
    }
    int ans = 0;
    for(int i=0;i<n;i++){
        if(p[i] == i){
            int j = i+1;
            while(j<n && p[j] == j) j++;
            if(j==n) break;
            ans++;
            swap(p[i], p[j]);
            swap(pos[i], pos[j]);
        }
    }
    cout << ans;
}
