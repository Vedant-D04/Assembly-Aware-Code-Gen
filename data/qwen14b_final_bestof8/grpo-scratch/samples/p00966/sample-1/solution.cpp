#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1005;
char ans[MAXN];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    long long n, a, b, q;
    cin >> n >> a >> b >> q;
    
    vector<pair<int, char>> posHints(a);
    for(int i=0;i<a;i++){
        cin >> posHints[i].first >> posHints[i].second;
    }
    
    vector<pair<int, int>> dupHints(b);
    for(int i=0;i<b;i++){
        cin >> dupHints[i].first >> dupHints[i].second;
    }
    
    vector<int> queries(q);
    for(int i=0;i<q;i++){
        cin >> queries[i];
    }
    
    // Initialize answer array with '?'
    memset(ans, '?', sizeof(ans));
    
    // Apply position hints
    for(auto &hint : posHints){
        ans[hint.first] = hint.second;
    }
    
    // Apply duplicate substring hints
    for(auto &hint : dupHints){
        int start1 = hint.first;
        int start2 = hint.second;
        int len = start1 - start2;
        
        for(int j=0;j<len;j++){
            if(ans[start1 + j] == '?' && ans[start2 + j] != '?'){
                ans[start1 + j] = ans[start2 + j];
            } else if(ans[start2 + j] == '?' && ans[start1 + j] != '?'){
                ans[start2 + j] = ans[start1 + j];
            }
        }
    }
    
    // Output the results for the queries
    for(int query : queries){
        cout << ans[query];
    }
    cout << "\n";
    
    return 0;
}
