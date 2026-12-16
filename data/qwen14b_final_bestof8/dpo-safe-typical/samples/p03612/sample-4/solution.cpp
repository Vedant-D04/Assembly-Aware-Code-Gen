#include<bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    vector<int> a(n);
    for(auto& x: a) cin >> x;
    int ans = 0;
    for(int i=0; i<n; ++i){
        if(a[i] == i + 1){
            if(i == n - 1) swap(a[i], a[i - 1]);
            else
                swap(a[i], a[i + 1]);
            ans++;
        }
    }
    cout << ans;
    return 0;
}
