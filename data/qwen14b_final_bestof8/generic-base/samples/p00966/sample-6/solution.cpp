#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, a, b, q;
    cin >> n >> a >> b >> q;
    
    vector<char> fixed(n + 1, '?');
    for(int i = 0; i < a; ++i){
        int pos;
        char ch;
        cin >> pos >> ch;
        fixed[pos] = ch;
    }
    
    vector<pair<int,int>> dup_hints(b);
    for(int i = 0; i < b; ++i){
        cin >> dup_hints[i].first >> dup_hints[i].second;
    }
    
    vector<char> result(q);
    for(int i = 0; i < q; ++i){
        cin >> result[i];
    }
    
    for(auto& [y, h] : dup_hints){
        if(h == 0) continue;
        int len = (y == b ? n + 1 - y : dup_hints[y].first - y);
        for(int i = 0; i < len; ++i){
            if(fixed[h + i] != '?' && fixed[y + i] == '?'){
                fixed[y + i] = fixed[h + i];
            } else if(fixed[h + i] == '?' && fixed[y + i] != '?'){
                fixed[h + i] = fixed[y + i];
            }
        }
    }
    
    for(int i = 0; i < q; ++i){
        cout << (fixed[result[i]] == '?' ? '?' : fixed[result[i]]);
    }
    cout << '\n';
}
