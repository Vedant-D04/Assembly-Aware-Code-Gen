#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    cin >> n;
    
    vector<int> a(n), b(n), c(n);
    for(auto &x : a) cin >> x;
    for(auto &x : b) cin >> x;
    for(auto &x : c) cin >> x;
    
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    sort(c.begin(), c.end());
    
    long long ans = 0;
    int j = 0, k = 0;
    
    for(int i = 0; i < n; ++i) {
        while(j < n && b[j] <= a[i]) ++j;
        while(k < n && c[k] <= b[j]) ++k;
        
        if(j >= n || k >= n) break;
        
        ans += n - k;
    }
    
    cout << ans;
    
    return 0;
}
