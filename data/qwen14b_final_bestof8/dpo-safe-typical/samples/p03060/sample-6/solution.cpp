#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> v(n), c(n);
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        cin >> v[i] >> c[i];
        if (v[i] > c[i]) {
            ans += v[i] - c[i];
        }
    }
    cout << ans << '\n';
    return 0;
}
