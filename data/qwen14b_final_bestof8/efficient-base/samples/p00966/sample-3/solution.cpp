#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1005;
char ans[MAXN];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n,a,b,q;
    cin >> n >> a >> b >> q;

    vector<int> pos(a+1), val(a+1);
    for(int i=1;i<=a;i++){
        cin >> pos[i] >> val[i];
    }

    vector<pair<int,int>> dup(b+1);
    for(int i=1;i<=b;i++){
        cin >> dup[i].first >> dup[i].second;
    }

    vector<int> queries(q);
    for(int &x:queries){
        cin >> x;
    }

    for(int i=1;i<=a;i++){
        ans[pos[i]] = val[i];
    }

    for(int i=1;i<=b;i++){
        int start = dup[i].first;
        int len = (i==b)?n+1-start : dup[i+1].first - start;
        int base = dup[i].second;
        for(int j=0;j<len;j++){
            if(ans[base+j]==0) ans[base+j] = ans[start+j];
        }
    }

    for(int x:queries){
        if(ans[x]==0) cout << '?';
        else cout << ans[x];
    }
    cout << '\n';

    return 0;
}
