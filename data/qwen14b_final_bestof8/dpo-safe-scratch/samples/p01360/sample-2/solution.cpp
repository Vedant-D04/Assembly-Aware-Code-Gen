#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    while(cin >> s) {
        if(s == "#") break;
        int n = s.size();
        int ans = 0;
        char last = '0';
        for(int i = 0; i < n; ++i) {
            if(last == '0') {
                last = s[i];
                continue;
            }
            if(s[i] == last) {
                ans++;
                last = (s[i]-'0'+4)%8+'1'; // Change foot and direction
            } else {
                last = s[i];
            }
        }
        cout << ans << endl;
    }
}
