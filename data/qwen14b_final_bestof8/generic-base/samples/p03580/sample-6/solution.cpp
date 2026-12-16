#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    cin >> N;
    string s;
    cin >> s;
    
    int ans = 0;
    for (int i = 0; i < N - 2; ++i) {
        if (s[i] == '1' && s[i + 1] == '0' && s[i + 2] == '1') {
            ans++;
            s[i] = '0';
            s[i + 2] = '0';
            s[i + 1] = '1';
        }
    }
    
    cout << ans << '\n';
}
