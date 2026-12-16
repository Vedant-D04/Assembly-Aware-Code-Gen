#include <iostream>
#include <string>
using namespace std;

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    string s;
    cin >> s;
    int ans = 0;
    for (int i = 0; i <= n - 3; i += 3) {
        if (s.substr(i, 3) == "ABC") {
            ans++;
        }
    }
    cout << ans << '\n';
    return 0;
}
