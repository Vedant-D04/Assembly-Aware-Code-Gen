#include<bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    
    // Use arrays instead of vectors to avoid dynamic memory allocation
    int v[20], c[20];
    
    for(int i = 0; i < n; ++i) {
        cin >> v[i];
    }
    for(int i = 0; i < n; ++i) {
        cin >> c[i];
    }
    
    int ans = 0;
    for(int i = 0; i < n; ++i) {
        // Directly compute the difference and add to ans if positive
        int diff = v[i] - c[i];
        if(diff > 0) {
            ans += diff;
        }
    }
    
    cout << ans << '\n';
    
    return 0;
}
