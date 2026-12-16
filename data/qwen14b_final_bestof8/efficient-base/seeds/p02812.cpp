//                             In The Name Of Allah
#include <bits/stdc++.h>
#define	ss second
#define ff first
#define use_fast ios::sync_with_stdio(false), cin.tie(0), cout.tie(0)
#define ret(n) return cout << n, 0
#define se(n) cout << setprecision(n) << fixed
#define pb push_back
#define ll long long
#define ld long double
using namespace std; 
 
const int N = 2e5 + 1000, OO = 1e9 + 100, M = 1e9 + 7, P = 6151, SQ = 120, lg = 100;
typedef pair <int, int> pii;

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
/*
be carefull :
1- if not solve after 20 min, read again twice
2- after submit read the code again
3- fun with contest
4- ... 
*/	