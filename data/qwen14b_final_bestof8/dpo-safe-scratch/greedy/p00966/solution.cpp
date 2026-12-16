#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    long long n,a,b,q;
    cin >> n >> a >> b >> q;
    vector<char> ans(n+1,'?');
    vector<pair<long long,char>> pos_hints(a);
    for(int i=0;i<a;++i){
        cin >> pos_hints[i].first >> pos_hints[i].second;
    }
    sort(pos_hints.begin(),pos_hints.end());
    for(auto &p:pos_hints){
        ans[p.first] = p.second;
    }
    vector<pair<long long,long long>> sub_hints(b);
    for(int i=0;i<b;++i){
        cin >> sub_hints[i].first >> sub_hints[i].second;
    }
    for(int i=0;i<b;++i){
        long long start1 = sub_hints[i].first;
        long long start2 = sub_hints[i].second;
        long long len = (i==b-1)?(n-start1+1):(sub_hints[i+1].first-start1);
        for(long long j=0;j<len;++j){
            if(ans[start1+j]=='?' && ans[start2+j]!='?'){
                ans[start1+j] = ans[start2+j];
            }else if(ans[start1+j]!='?' && ans[start2+j]=='?'){
                ans[start2+j] = ans[start1+j];
            }
        }
    }
    vector<long long> queries(q);
    for(int i=0;i<q;++i){
        cin >> queries[i];
    }
    for(auto &query:queries){
        cout << ans[query];
    }
    cout << "\n";
}
