#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    
    vector<int> a(n), b(n);
    for(int i = 0; i < n; ++i){
        cin >> a[i] >> b[i];
    }
    
    vector<pii> p(n);
    for(int i = 0; i < n; ++i){
        p[i] = {a[i] + b[i], i};
    }
    
    sort(p.begin(), p.end());
    
    vector<int> dp(n + 1, 1e9);
    dp[0] = 0;
    
    for(int i = 0; i < n; ++i){
        int ai = a[p[i].second];
        int bi = b[p[i].second];
        for(int j = n; j >= 1; --j){
            if(dp[j - 1] <= ai){
                dp[j] = min(dp[j], dp[j - 1] + bi);
            }
            else{
                dp[j] = min(dp[j], dp[j]);
            }
        }
    }
    
    int res = 0;
    for(int i = n; i >= 0; --i){
        if(dp[i] != 1e9){
            res = i;
            break;
        }
    }
    
    cout << res << '\n';
    
    return 0;
}
