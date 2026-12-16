#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    while (cin >> s && s != "#") {
        int n = s.size();
        int ans = 0;
        char prev = '0';
        for (int i = 0; i < n; ++i) {
            if (s[i] == prev) continue;
            if (i > 0 && s[i] == s[i-2]) {
                ++ans;
                prev = '0';
            } else {
                prev = s[i];
            }
        }
        cout << ans << endl;
    }
    return 0;
}
