#include <bits/stdc++.h>
using namespace std;

const int MAX_N = 20;
const int MAX_VALUE = 50;

int main() {
    int n;
    cin >> n;
    
    int v[MAX_N], c[MAX_N];
    for (int i = 0; i < n; ++i) {
        cin >> v[i];
    }
    for (int i = 0; i < n; ++i) {
        cin >> c[i];
    }
    
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        if (v[i] > c[i]) {
            ans += v[i] - c[i];
        }
    }
    
    cout << ans << '\n';
    return 0;
}
