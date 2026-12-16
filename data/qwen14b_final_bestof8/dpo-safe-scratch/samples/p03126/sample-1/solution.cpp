#include <bits/stdc++.h>
using namespace std;

int main(){
    int n,m;
    cin >> n >> m;
    vector<int> foods(m+1,0);
    for(int i=0;i<n;i++){
        int k;
        cin >> k;
        set<int> st;
        for(int j=0;j<k;j++){
            int x;
            cin >> x;
            st.insert(x);
        }
        for(auto &s:st){
            foods[s]++;
        }
    }
    int ans = 0;
    for(int i=1;i<=m;i++){
        if(foods[i] == n){
            ans++;
        }
    }
    cout << ans << "\n";
}
