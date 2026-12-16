#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    long long n,a,b,q;
    cin >> n >> a >> b >> q;
    
    vector<char> fixed(n+1,'?');
    for(int i=0;i<a;++i){
        int pos;
        char c;
        cin >> pos >> c;
        fixed[pos] = c;
    }
    
    vector<pair<int,int>> dup(b);
    for(int i=0;i<b;++i){
        cin >> dup[i].first >> dup[i].second;
    }
    
    vector<char> result(q);
    for(int i=0;i<q;++i){
        cin >> result[i];
    }
    
    for(int i=0;i<b;++i){
        int start1 = dup[i].first;
        int start2 = dup[i].second;
        int len = (i+1 == b) ? n+1-start1 : dup[i+1].first - start1;
        for(int j=0;j<len;++j){
            if(fixed[start1+j] != '?' && fixed[start2+j] == '?'){
                fixed[start2+j] = fixed[start1+j];
            } else if(fixed[start2+j] != '?' && fixed[start1+j] == '?'){
                fixed[start1+j] = fixed[start2+j];
            }
        }
    }
    
    for(int i=0;i<q;++i){
        cout << fixed[result[i]];
    }
    cout << '\n';
}
