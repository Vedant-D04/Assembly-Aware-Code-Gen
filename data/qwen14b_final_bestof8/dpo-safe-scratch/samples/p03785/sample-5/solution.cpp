#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, c, k;
    cin >> n >> c >> k;
    
    vector<int> t(n);
    for(auto &x : t) cin >> x;
    
    sort(t.begin(), t.end());
    
    double ans = 0;
    for(int i = 0; i < n;){
        int j = i + 1;
        while(j < n && t[j] <= t[i] + k)
            ++j;
        
        int cnt = (j - i + c - 1) / c;
        ans += cnt;
        i = j;
    }
    
    cout << (int)ans;
}
