#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1001;
char ans[MAXN];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    long long n, a, b, q;
    cin >> n >> a >> b >> q;

    vector<pair<int,char>> pos_hints(a);
    for(int i=0;i<a;i++){
        cin >> pos_hints[i].first >> pos_hints[i].second;
    }

    vector<pair<int,int>> sub_hints(b);
    for(int i=0;i<b;i++){
        cin >> sub_hints[i].first >> sub_hints[i].second;
    }

    vector<int> queries(q);
    for(int i=0;i<q;i++){
        cin >> queries[i];
    }

    // Initialize answer array with '?'
    fill(ans, ans + MAXN, '?');

    // Apply position hints
    for(auto &p : pos_hints){
        ans[p.first] = p.second;
    }

    // Apply substring hints
    for(auto &s : sub_hints){
        int start1 = s.first;
        int start2 = s.second;
        int len = (s == sub_hints.back() ? n + 1 - start1 : sub_hints[s+1].first - start1);
        for(int i=0;i<len;i++){
            if(ans[start1+i] != '?' && ans[start2+i] == '?'){
                ans[start2+i] = ans[start1+i];
            } else if(ans[start2+i] != '?' && ans[start1+i] == '?'){
                ans[start1+i] = ans[start2+i];
            }
        }
    }

    // Output the result for each query
    for(int i=0;i<q;i++){
        cout << ans[queries[i]];
    }
    cout << '\n';

    return 0;
}
