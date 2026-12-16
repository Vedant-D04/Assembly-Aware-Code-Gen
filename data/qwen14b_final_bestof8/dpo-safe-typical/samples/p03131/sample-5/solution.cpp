#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    long long k, a, b;
    cin >> k >> a >> b;
    
    long long ans = k + 1;
    if (a < b && k >= a) {
        k -= a - 1;
        ans = max(ans, a + (k / 2) * (b - a) + (k % 2));
    }
    
    cout << ans << '\n';
    return 0;
}
