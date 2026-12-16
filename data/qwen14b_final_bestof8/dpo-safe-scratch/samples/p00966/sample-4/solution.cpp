#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,a,b,q;
    cin >> n >> a >> b >> q;
    vector<pair<int,char>> fixed;
    vector<pair<int,int>> dup;
    vector<int> queries(q);
    for(int i=0;i<a;++i){
        int pos;
        char ch;
        cin >> pos >> ch;
        fixed.emplace_back(pos,ch);
    }
    for(int i=0;i<b;++i){
        int pos,hint;
        cin >> pos >> hint;
        dup.emplace_back(pos,hint);
    }
    for(int i=0;i<q;++i){
        cin >> queries[i];
    }
    // Solve the problem
    vector<char> ans(n,'?');
    for(auto& [pos,ch] : fixed){
        ans[pos-1] = ch;
    }
    // Process duplicate substring hints
    for(auto& [pos,hint] : dup){
        if(hint == 0) continue;
        int len = (pos == dup.back().first) ? n-pos+1 : dup.back().first-pos;
        for(int i=0;i<len;++i){
            if(ans[pos+i-1] == '?') ans[pos+i-1] = ans[hint+i-1];
        }
    }
    // Output the results for the queried positions
    for(int i=0;i<q;++i){
        cout << ans[queries[i]-1];
    }
    cout << '\n';
}
