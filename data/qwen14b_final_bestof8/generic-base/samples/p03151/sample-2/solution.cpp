#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    cin >> n;
    
    vector<long long> a(n), b(n);
    long long total_a = 0, total_b = 0;
    
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        total_a += a[i];
    }
    
    for (int i = 0; i < n; ++i) {
        cin >> b[i];
        total_b += b[i];
    }
    
    if (total_a < total_b) {
        cout << -1 << '\n';
        return 0;
    }
    
    sort(a.begin(), a.end(), greater<long long>());
    sort(b.begin(), b.end());
    
    int changes = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i] < b[i]) {
            changes++;
        }
    }
    
    cout << changes << '\n';
    
    return 0;
}
