//                             In The Name Of Allah
#include <bits/stdc++.h>
#define use_fast ios::sync_with_stdio(false), cin.tie(0), cout.tie(0)
#define ll long long
using namespace std;

const int N = 2e5 + 1000, M = 1e9 + 7, P = 6151, SQ = 120, lg = 100;

int32_t main() {
    use_fast;
    int n, ans = 0;
    cin >> n;
    string s;
    cin >> s;
    for(int i = 0; i < n - 2; i++) 
        if(s[i] == 'A' && s[i + 1] == 'B' && s[i + 2] == 'C')
            ans++;
    cout << ans << '\n';
    return 0; 
}
