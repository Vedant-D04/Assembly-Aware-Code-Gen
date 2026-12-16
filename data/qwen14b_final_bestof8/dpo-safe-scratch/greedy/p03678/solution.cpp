#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    string s;
    cin >> s;
    ll l,r;
    cin >> l >> r;
    int n = s.size();
    if(n == 2){
        vector<int> ans(26,0);
        ans[s[0]-'a'] = r-l+1;
        for(auto &c:ans) cout << c << " ";
        return 0;
    }
    ll k = (r-l+1)/n;
    ll rem = (r-l+1)%n;
    vector<int> cnt(26,0);
    for(int i=0;i<n;i++){
        cnt[s[i]-'a']++;
    }
    for(int i=0;i<26;i++){
        cnt[i] *= k;
    }
    for(int i=0;i<rem;i++){
        cnt[s[i]-'a']++;
    }
    for(int i=0;i<26;i++){
        cout << cnt[i] << " ";
    }
    return 0;
}
