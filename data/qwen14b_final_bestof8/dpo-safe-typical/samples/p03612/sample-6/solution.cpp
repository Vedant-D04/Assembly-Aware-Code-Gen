#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n;
    cin >> n;
    vector<int> p(n);
    for (int i = 0; i < n; ++i) {
        cin >> p[i];
        p[i]--;  // Convert to 0-based index
    }
    
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        if (p[i] == i) {
            // Find the next position j such that p[j] != j
            int j = i + 1;
            while (j < n && p[j] == j) {
                ++j;
            }
            if (j < n) {
                swap(p[i], p[j]);
                ++ans;
            }
        }
    }
    
    cout << ans;
    return 0;
}
