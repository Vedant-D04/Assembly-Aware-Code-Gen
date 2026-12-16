#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    string s;
    ll l,r;
    cin >> s >> l >> r;
    int n = s.size();
    // check if s is even
    assert(n >= 2 && s.substr(0,n/2) == s.substr(n/2));
    string t = s + s;
    int cnt[26];
    memset(cnt,0,sizeof(cnt));
    for(int i=0;i<n;i++) cnt[s[i]-'a']++;
    // now we need to compute f^10^100(s)
    // notice that f(s) = s + s if s is even
    // so f^k(s) = s + s + ... + s (k+1 times)
    // let m = 10^100
    // then f^m(s) = s + s + ... + s (m+1 times)
    // so we just need to count the occurrences of each character in s
    // and multiply it by (m+1)
    // then we need to count the occurrences of each character in the range [l,r]
    // this is equivalent to counting the occurrences of each character in the range [(l-1)%n,(r-1)%n]
    // and multiplying it by (m+1)
    // then we need to handle the case where (r-1)%n < (l-1)%n
    // this means that the range wraps around the end of the string
    // so we need to count the occurrences of each character in the range [(l-1)%n,n-1]
    // and the range [0,(r-1)%n]
    // and add them together
    // and multiply by (m+1)
    int ans[26];
    memset(ans,0,sizeof(ans));
    ll m = 1e18;
    ll L = (l-1)%n;
    ll R = (r-1)%n;
    if(R < L){
        for(int i=0;i<L;i++) ans[t[i]-'a'] += cnt[t[i]-'a']*(m+1);
        for(int i=R;i<n;i++) ans[t[i]-'a'] += cnt[t[i]-'a']*(m+1);
    }
    else{
        for(int i=L;i<=R;i++) ans[t[i]-'a'] += cnt[t[i]-'a']*(m+1);
    }
    for(int i=0;i<26;i++){
        cout << ans[i] << " ";
    }
    cout << "\n";
}
