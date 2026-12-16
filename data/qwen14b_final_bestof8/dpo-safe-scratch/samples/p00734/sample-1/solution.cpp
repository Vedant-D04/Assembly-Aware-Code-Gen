#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    while(true){
        int n,m;
        cin >> n >> m;
        if(n==0 && m==0)break;
        vector<int> t(n),h(m);
        for(auto &x:t)cin >> x;
        for(auto &x:h)cin >> x;
        int st = accumulate(t.begin(),t.end(),0);
        int sh = accumulate(h.begin(),h.end(),0);
        sort(t.begin(),t.end());
        sort(h.begin(),h.end());
        int ans = 1e9;
        for(int i=0;i<n;++i){
            int diff = (sh-st + t[i]-h[0])/2;
            auto it = lower_bound(h.begin(),h.end(),t[i]-diff);
            if(it!=h.end() && *it-t[i]==diff){
                ans = min(ans,t[i]+*it);
            }
        }
        for(int i=0;i<m;++i){
            int diff = (st-sh+h[i]-t[0])/2;
            auto it = lower_bound(t.begin(),t.end(),h[i]-diff);
            if(it!=t.end() && *it-h[i]==diff){
                ans = min(ans,*it+h[i]);
            }
        }
        if(ans==1e9)cout << "-1\n";
        else{
            for(int i=0;i<n;++i){
                for(int j=0;j<m;++j){
                    if(t[i]+h[j]==ans){
                        cout << t[i] << " " << h[j] << "\n";
                        goto nxt;
                    }
                }
            }
            nxt:;
        }
    }
}
