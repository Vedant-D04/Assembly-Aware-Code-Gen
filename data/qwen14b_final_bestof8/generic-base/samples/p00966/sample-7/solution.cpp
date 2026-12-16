#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,a,b,q;
    cin>>n>>a>>b>>q;
    vector<pair<int,char>> pos_hints(a);
    vector<pair<int,int>> sub_hints(b);
    vector<int> queries(q);
    for(int i=0;i<a;++i){
        cin>>pos_hints[i].first>>pos_hints[i].second;
    }
    for(int i=0;i<b;++i){
        cin>>sub_hints[i].first>>sub_hints[i].second;
    }
    for(int i=0;i<q;++i){
        cin>>queries[i];
    }
    vector<char> ans(n+1,'?');
    for(auto& p:pos_hints){
        ans[p.first]=p.second;
    }
    vector<int> lcp(n+1,0);
    for(auto& s:sub_hints){
        int start=s.first;
        int match=s.second;
        if(match==0){
            continue;
        }
        int len=start-match;
        for(int i=0;i<len;++i){
            if(ans[start+i]=='?'&&ans[match+i]!='?'){
                ans[start+i]=ans[match+i];
            }else if(ans[start+i]!='?'&&ans[match+i]=='?'){
                ans[match+i]=ans[start+i];
            }else if(ans[start+i]!=ans[match+i]){
                ans[start+i]='?';
                ans[match+i]='?';
            }
        }
    }
    string res="";
    for(int i:queries){
        res+=ans[i];
    }
    cout<<res;
}
