#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        int v, c;
        cin >> v >> c;
        if (v > c) {
            ans += v - c;
        }
    }
    
    cout << ans << '\n';
    return 0;
}
