#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    long long n,a,b,q;
    cin >> n >> a >> b >> q;
    vector<pair<int,char>> pos(a);
    vector<pair<int,int>> dup(b);
    vector<int> query(q);
    for(int i=0;i<a;++i) cin >> pos[i].first >> pos[i].second;
    for(int i=0;i<b;++i) cin >> dup[i].first >> dup[i].second;
    for(int i=0;i<q;++i) cin >> query[i];
    vector<char> ans(n+1,'?');
    for(auto& p:pos) ans[p.first] = p.second;
    for(int i=b-1;i>=0;--i){
        int y = dup[i].first, h = dup[i].second;
        int len = (i==b-1)?n+1-y:y-dup[i+1].first;
        if(h){
            for(int j=0;j<len;++j){
                if(ans[y+j]=='?' && ans[h+j]!='?') ans[y+j] = ans[h+j];
                else if(ans[h+j]=='?' && ans[y+j]!='?') ans[h+j] = ans[y+j];
            }
        }
    }
    for(int i=0;i<q;++i) cout << ans[query[i]];
    cout << '\n';
}
